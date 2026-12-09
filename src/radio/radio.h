#ifndef RADIO_H
#define RADIO_H

#include <stdint.h>
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include "../protocole/protocole.h"   // pour le type Message

// Adresse MAC de l'ESP de la manette (à remplacer par la vraie)
const uint8_t MAC_MANETTE[] = {0x28, 0x05, 0xA5, 0xE3, 0x07, 0x2C};  //28:05:A5:E3:07:2C


// Adresse MAC de l'ESP du Robot (à remplacer par la vraie)
const uint8_t MAC_ROBOT[] = {0xCC, 0xDB, 0xA7, 0x99, 0x68, 0x8C}; //CC:DB:A7:99:68:8C

// Nombre de messages que la file peut garder en attente
const uint8_t TAILLE_FILE_RADIO = 8;


const uint8_t TYPE_ARRET_URGENCE = 100; //a vérifier -----------------------------------

void radioInit();
bool radioLireMessage(Message &sortie);
bool radioEnvoyerMessage(const Message &message);

#endif
