#include <Arduino.h>
#include <ecran-lcd/ecran-lcd.h>
#include <boutons/boutons.h>
#include <WiFi.h>
#include <radio/radio.h>






listeLecture liste_chanson_artiste[NB_CHANSON_MAX+1] = {
    {"Ca m'enerve", "Helmut Fritz"},
    {"The bad touch", "Bloodhound Gang"},
    {"Lush Life", "Zara Larsson"},
    {"Turn Down for What", "DJ Snake & Lil Jon"},
    {"I Was Made for Lovin' You", "Kiss "},
    {"Mélanine", "Heuss l'Enfoiré"},
    {"Get Lucky", "Daft Punk"},
    {"California Gurls", "Katy Perry"},
    {"Light Years (feat. Inez)", "John Summit"},
    {"Into the Groove", "Madonna"},
    {"Easy Lover", "Philip Bailey & Phil Collins"},
    {"Mentir", "Marie-Mai"},
    {"Under the Bridge", "Red Hot Chili Peppers"},
    {"Shut Up and Drive", "Rihanna"},
    {"Whenever, Wherever", "Shakira"},
    {"I Gotta Feeling", "Black Eyed Peas"},
    {"No Batidão", "ZXKAI & slxughter"},
    {"One More Time", "Daft Punk"},
    {"Passo Bem Solto (Slowed)", "ATLXS"},
    {"Free Bird", "Lynyrd Skynyrd"},
    {"I Will Survive", "Gloria Gaynor"},
    {"Immortals", "Fall Out Boy"},
    {"It's the Most Wonderful Time of the Year", "jschlatt"},
    {"Let's Do It Again", "AngryBaby"},
    {"Alors on danse", "Stromae"},
    {"Crazy in Love (feat. Jay-Z)", "Beyonce"},
    {"Watermelon Sugar", "Harry Styles"},
    {"Deux frères", "PNL"},
    {"Zipette", "Ninho"},
    {"Les champs-elysees", "Joe Dassin"},
    {"Cette annee-la", "Claude François"},
    {"test", "Mathieu Guenette"}
};


int IndexMusique, MusiqueActuelle;
int* ptrIndexMusique = &IndexMusique;
int* ptrMusiqueActuelle = &MusiqueActuelle;



void setup()
{
    Serial.begin(115200);
    EcranInit();
    BoutonsInit();
    radioInit();

    Serial.print("Telecommande prete. Ma MAC : ");
}

void loop()
{
  //ControleLCD(liste_chanson_artiste, ptrIndexMusique, ptrMusiqueActuelle);

    Serial.println(WiFi.macAddress());
  // Affiche chaque message radio recu (ESP-NOW)
  Message m;
  while (radioLireMessage(m)) {
    Serial.printf("Recu : type=%u seq=%u contenu=%02X %02X %02X %02X %02X %02X\n",
                  m.type, m.sequence,
                  m.contenu[0], m.contenu[1], m.contenu[2],
                  m.contenu[3], m.contenu[4], m.contenu[5]);
  }
}
