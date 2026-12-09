#include <radio/radio.h>




// La file des messages reçus par radio
QueueHandle_t fileRadio = nullptr;

// Appelée automatiquement à chaque message reçu (dans la tâche Wi-Fi, pas dans loop)
void quandMessageRecu(const uint8_t *mac, const uint8_t *donnees, int taille)
{
    if (taille != sizeof(Message)) return;      // pas un message de notre protocole

    Message message;
    memcpy(&message, donnees, sizeof(Message)); // on recopie les octets reçus dans une struct

    if (!messageValide(message)) return;        // abîmé ou mauvaise version : on jette

    if (message.type == TYPE_ARRET_URGENCE) {
        xQueueSendToFront(fileRadio, &message, 0);   // passe avant tous les autres
    } else {
         xQueueSend(fileRadio, &message, 0);          // à la fin de la file
    }
}


void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Envoi reussi" : "Echec de l'envoi");
}

esp_now_peer_info_t InfoRobot;

void radioInit()
{
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
        Serial.println("Erreur : ESP-NOW n'a pas démarré");
        return;
    }

    esp_now_register_send_cb(OnDataSent);


    memcpy(InfoRobot.peer_addr, MAC_ROBOT, 6);
    InfoRobot.channel = 0;
    InfoRobot.encrypt = false;

    if (esp_now_add_peer(&InfoRobot) != ESP_OK){
        Serial.println("Impossible d'ajouter le destinataire");
    return;
  }else {
    Serial.println("destinataire Ajouter");
}

    fileRadio = xQueueCreate(TAILLE_FILE_RADIO, sizeof(Message));
    //esp_now_register_recv_cb(quandMessageRecu);
}



bool radioLireMessage(Message &sortie)
{
    if (fileRadio == nullptr) return false;                  // radioInit n'a pas fonctionné
    return xQueueReceive(fileRadio, &sortie, 0) == pdTRUE;   // 0 = ne pas attendre
}

// Envoie un message à la manette.
// Renvoie true si ESP-NOW a accepté de l'envoyer.
bool radioEnvoyerMessage(const Message &message)
{
    esp_err_t resultat = esp_now_send(MAC_MANETTE, (const uint8_t *)&message, sizeof(Message));
    return resultat == ESP_OK;
}



