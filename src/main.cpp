#include <Arduino.h>
#include <boutons/boutons.h>
#include <ecran-lcd/ecran-lcd.h>
#include <protocole/protocole.h>
#include <radio/radio.h>

/*
listeLecture liste_chanson_artiste[32] = {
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
};*/
listeLecture liste_chanson_artiste[32] = {
  {"Ca m'enerve", "Helmut Fritz"},
    {"Turn Down for What", "DJ Snake & Lil Jon"},
    {"I Was Made for Lovin' You", "Kiss "},
    {"Melanine", "Heuss l'Enfoire"},
    {"Get Lucky", "Daft Punk"},
    {"California Gurls", "Katy Perry"},
    {"Light Years (feat. Inez)", "John Summit"},
    {"Into the Groove", "Madonna"},
    {"Mentir", "Marie-Mai"},
    {"Under the Bridge", "Red Hot Chili Peppers"},
    {"Shut Up and Drive", "Rihanna"},
    {"Whenever, Wherever", "Shakira"},
    {"No Batidao", "ZXKAI & slxughter"},
    {"One More Time", "Daft Punk"},
    {"Passo Bem Solto (Slowed)", "ATLXS"},
    {"Free Bird", "Lynyrd Skynyrd"},
    {"Immortals", "Fall Out Boy"},
    {"It's the Most Wonderful Time of the Year", "jschlatt"},
    {"Let's Do It Again", "AngryBaby"},
    {"Alors on danse", "Stromae"},
    {"Deux frères", "PNL"},
    {"Zipette", "Ninho"},
    {"Les champs-elysees", "Joe Dassin"},
    {"Cette annee-la", "Claude François"},
    {"The bad touch", "Bloodhound Gang"},
    {"Lush Life", "Zara Larsson"},
    {"Womanizer", "Britney Spears"},
    {"Easy Lover", "Philip Bailey & Phil Collins"},
    {"I Gotta Feeling", "Black Eyed Peas"},
    {"I Will Survive", "Gloria Gaynor"},
    {"Crazy in Love (feat. Jay-Z)", "Beyonce"},
    {"Watermelon Sugar", "Harry Styles"}
};




int IndexMusique, MusiqueActuelle;
int *ptrIndexMusique = &IndexMusique;
int *ptrMusiqueActuelle = &MusiqueActuelle;

void setup() {
delay(1000);
Serial.begin(115200);

  EcranInit();
  BoutonsInit();

  radioInit();

  
  IndexMusique = 0;
  MusiqueActuelle = 0;
  

  Serial.print("Adresse MAC : ");
  Serial.println(WiFi.macAddress());

}

void loop() {
  //delay(500);
//Serial.println(ModeManuel());
// Serial.println(analogRead(BROCHE_VOLUME));
// Serial.println(100.0/4095.0 * (analogRead(BROCHE_VOLUME)));
//Serial.println(digitalRead(BROCHE_JOYSTICK_SW));
ControleLCD(liste_chanson_artiste, ptrIndexMusique, ptrMusiqueActuelle);



  if (ModeManuel()){
   // Serial.println(LirePositionJoystick());
    ControlManuelle();
    //Serial.println(analogRead(BROCHE_JOYSTICK_VRX));
    //Serial.println(analogRead(BROCHE_JOYSTICK_VRY));
  }
  
}

/*
Message m = creerMessage(TYPE_VOLUME, nullptr, 0);
esp_now_send(MAC_RBOT, (const uint8_t *)&m, sizeof(Message));
*/