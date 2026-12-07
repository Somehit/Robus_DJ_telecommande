#include <Arduino.h>
#include <ecran-lcd/ecran-lcd.h>
#include <boutons/boutons.h>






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
    EcranInit();
    BoutonsInit();
}

void loop()
{
  ControleLCD(liste_chanson_artiste, ptrIndexMusique, ptrMusiqueActuelle);
}
