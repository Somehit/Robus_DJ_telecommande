/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    ecran-lcd.cpp
 *  @brief   Affichage sur l'écran LCD et boutons de navigation de musique.
 *
 *  @details Code des fonctions déclarées dans ecran-lcd.h.
 *           Chaque fonction du .h doit être écrite ici, avec exactement la même
 *           signature. Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Mathieu Guenette
 *  @date    2026-11-19
 * ============================================================================
 */

#include <ecran-lcd/ecran-lcd.h>

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

byte CharMusicNoteUp[] = {0b00000, 0b01111, 0b01001, 0b01001,
                          0b11011, 0b11011, 0b00000, 0b00000};

byte CharMusicNotDw[] = {0b00000, 0b00000, 0b01111, 0b01001,
                         0b01001, 0b11011, 0b11011, 0b00000};

byte CharVolumeFull[] = {0b11111, 0b11111, 0b11111, 0b11111,
                         0b11111, 0b11111, 0b11111, 0b11111};

byte CharVolumeHalf[] = {0b00000, 0b00000, 0b00000, 0b00000,
                         0b11111, 0b11111, 0b11111, 0b11111};

byte CharPause[] = {0b00000, 0b00000, 0b01010, 0b01010,
                    0b01010, 0b01010, 0b01010, 0b00000};

byte CharPlay[] = {0b00000, 0b00000, 0b01000, 0b01100,
                   0b01110, 0b01100, 0b01000, 0b00000};

unsigned long precedentMillis = 0; // Pour gérer le temps sans bloquer
int etatDefilement =
    0; // 0 = Pause initiale, 1 = En train de défiler, 2 = Pause de fin
int indexDefilement = 0; // Position actuelle du défilement

int volume;

unsigned long MillisVolumePrecedent = 0;
unsigned long MillisPlayPrecedent = 0;
unsigned long MillisSelectPrecedent = 0;
int ModeLCD; // 0 = MODE_SELECTION, 1 = MODE_AFFICHAGE, 2 = MODE_VOLUME, 3 =
             // MODE_PAUSE, 4 = MODE_PLAY

void EcranInit() {

  ModeLCD = MODE_SELECTION;

  lcd.begin(16, 2);

  lcd.clear();

  lcd.createChar(0, CharMusicNoteUp);
  lcd.createChar(1, CharMusicNotDw);
  lcd.createChar(2, CharVolumeFull);
  lcd.createChar(3, CharVolumeHalf);
  lcd.createChar(4, CharPause);
  lcd.createChar(5, CharPlay);

  etatDefilement = 0;
  indexDefilement = 0;

  precedentMillis =
      millis(); // Relance le chrono à zéro pour la nouvelle chanson
  MillisVolumePrecedent =
      millis(); // Relance le chrono à zéro pour la nouvelle chanson
  MillisPlayPrecedent = millis();
  MillisSelectPrecedent = millis();
}

void EffacerEcran() {

  lcd.clear();
  etatDefilement = 0;
  indexDefilement = 0;
  lcd.setCursor(0, 0);
}

uint8_t Musique_Out[1];

/* void ControleLCD(listeLecture listeChansonArtiste[], int* IndexMusique, int*
MusiqueActuelle) {

  static int RawVolumeTotal = 0;

  for (int i = 0;i<50;i++){
  RawVolumeTotal = RawVolumeTotal + analogRead(BROCHE_VOLUME);
  }

  int RawVolume = RawVolumeTotal/50;
  int VolumeActuelle = 100.0/4095.0 * RawVolume;
  RawVolumeTotal = 0;
  static int VolumePrecedent = VolumeActuelle;
  bool VolumeChange = (VolumeActuelle > (VolumePrecedent + 1)) ||
                      (VolumeActuelle < (VolumePrecedent - 1));
  unsigned long MillisSelectActuel = millis();




  static int ModePrecedent = 0;
  static bool BoutonONS = false;
  static bool SelectionTempo;

  // Verif si le volume a changer
  if (VolumeChange) {
    if (ModeLCD != MODE_VOLUME) {
      ModePrecedent = ModeLCD;
    }
    MillisVolumePrecedent = millis();
    ModeLCD = MODE_VOLUME;
  }

  if (ModeLCD == MODE_SELECTION) {

    if (LireBoutonNavigation() == AUCUN_BOUTON) {
      BoutonONS = false;
      AfficherSelection(listeChansonArtiste, *IndexMusique);
    }

    if (LireBoutonNavigation() == BOUTON_PRECEDENT && BoutonONS == false ) {
      BoutonONS = true;
      MillisSelectPrecedent = MillisSelectActuel;
      EffacerEcran();
      *IndexMusique = *IndexMusique - 1;
      if (*IndexMusique < 0){
         *IndexMusique = NB_CHANSON_MAX;
      }

    }

    if (LireBoutonNavigation() == BOUTON_SUIVANT && BoutonONS == false) {
      BoutonONS = true;
      MillisSelectPrecedent = MillisSelectActuel;
      EffacerEcran();
      *IndexMusique = *IndexMusique + 1;
      if (*IndexMusique > NB_CHANSON_MAX){
         *IndexMusique = 0;
      }
    }

    if (LireBoutonNavigation() == BOUTON_SELECTION && BoutonONS == false) {
      BoutonONS = true;
      *MusiqueActuelle = *IndexMusique;

      Musique_Out[0] = (*MusiqueActuelle)+1;
      Message MessageMusique = creerMessage(TYPE_SELECT_SONG, Musique_Out, 1);
      //Envoyer le message---------------------------
          esp_now_send(MAC_ROBOT, (uint8_t *) &MessageMusique,
sizeof(MessageMusique));

      ModeLCD = MODE_AFFICHAGE;
      EffacerEcran();
    }

    if ((MillisSelectActuel - MillisSelectPrecedent > DUREE_AFFICHAGE_SELECTION)
&& SelectionTempo) { SelectionTempo = false; ModeLCD = MODE_AFFICHAGE;
      EffacerEcran();
    }
  }

  if (ModeLCD == MODE_AFFICHAGE) {

    if (LireBoutonNavigation() == AUCUN_BOUTON) {
      BoutonONS = false;
      AfficherMusique(listeChansonArtiste, *MusiqueActuelle, ETAT_PLAYING);
    }

    if ((LireBoutonNavigation() == BOUTON_PRECEDENT || LireBoutonNavigation() ==
BOUTON_SUIVANT) && BoutonONS == false) { BoutonONS = true; MillisSelectPrecedent
= millis(); SelectionTempo = true; ModeLCD = MODE_SELECTION; EffacerEcran();
    }

    if (LireBoutonNavigation() == BOUTON_SELECTION && BoutonONS == false) {
      BoutonONS = true;
      ModeLCD = MODE_SELECTION;
      EffacerEcran();
    }
    if (LireBoutonNavigation() == BOUTON_PAUSE && BoutonONS == false) {
      BoutonONS = true;


      uint8_t Pause_Out[1] = {1};
      Message MessagePause = creerMessage(TYPE_PAUSE_PLAY, Pause_Out, 1);
      esp_now_send(MAC_ROBOT, (uint8_t *) &MessagePause, sizeof(MessagePause));


      ModeLCD = MODE_PAUSE;
      EffacerEcran();
    }
  }

  if (ModeLCD == MODE_PAUSE) {

    if (LireBoutonNavigation() == AUCUN_BOUTON) {
      BoutonONS = false;
      AfficherMusique(listeChansonArtiste, *IndexMusique, ETAT_PAUSE);
    }

    if (LireBoutonNavigation() == BOUTON_PLAY
     && BoutonONS == false) {
      BoutonONS = true;

      uint8_t Play_Out[1] = {0};
      Message MessagePlay = creerMessage(TYPE_PAUSE_PLAY, Play_Out, 1);
      esp_now_send(MAC_ROBOT, (uint8_t *) &MessagePlay, sizeof(MessagePlay));

      MillisPlayPrecedent = millis();
      ModeLCD = MODE_PLAY;
      EffacerEcran();
    }

    if (LireBoutonNavigation() == BOUTON_SELECTION && BoutonONS == false) {
      BoutonONS = true;
      ModeLCD = MODE_SELECTION;
      EffacerEcran();
    }
  }

  if (ModeLCD == MODE_PLAY) {

    unsigned long MillisPlayActuel = millis();

    if (MillisPlayActuel - MillisPlayPrecedent < DUREE_AFFICHAGE_PLAY) {

      AfficherMusique(listeChansonArtiste, *IndexMusique, ETAT_PLAY);

    } else {
      ModeLCD = MODE_AFFICHAGE;
      EffacerEcran();
    }
  }

  if (ModeLCD == MODE_VOLUME) {

    unsigned long MillisVolumeActuel = millis();

    if (MillisVolumeActuel - MillisVolumePrecedent < DUREE_AFFICHAGE_VOLUME) {

      if (VolumeChange) {
        AfficherVolume(VolumeActuelle);
      }

    } else {

      uint8_t Volume_Out[1] = {VolumeActuelle};
      Message MessageVolume = creerMessage(TYPE_VOLUME, Volume_Out, 1);
      esp_now_send(MAC_ROBOT, (uint8_t *) &MessageVolume,
sizeof(MessageVolume));
      //Envoyer le
message-------------------------------------------------------

      ModeLCD = ModePrecedent;

      EffacerEcran();
    }
  }

  if (VolumeChange) {
    VolumePrecedent = VolumeActuelle;
  }
  return;
} */

void ControleLCD(listeLecture listeChansonArtiste[], int *IndexMusique,
                 int *MusiqueActuelle) {

  static int RawVolumeTotal = 0;

  BoutonsNavigation BoutonActuel = LireBoutonNavigation();
  Serial.println(BoutonActuel);

  for (int i = 0; i < 50; i++) {
    RawVolumeTotal = RawVolumeTotal + analogRead(BROCHE_VOLUME);
  }

  int RawVolume = RawVolumeTotal / 50;
  int VolumeActuelle = 100.0 / 4095.0 * RawVolume;
  RawVolumeTotal = 0;
  static int VolumePrecedent = VolumeActuelle;
  bool VolumeChange = (VolumeActuelle > (VolumePrecedent + 1)) ||
                      (VolumeActuelle < (VolumePrecedent - 1));
  unsigned long MillisSelectActuel = millis();

  static int ModePrecedent = 0;
  static bool BoutonONS = false;
  static bool SelectionTempo = false;

  // Verif si le volume a changer
  if (VolumeChange) {
    if (ModeLCD != MODE_VOLUME) {
      ModePrecedent = ModeLCD;
    }
    MillisVolumePrecedent = millis();
    ModeLCD = MODE_VOLUME;
  }

  if (ModeLCD == MODE_SELECTION) {

    AfficherSelection(listeChansonArtiste, *IndexMusique);

    if ((MillisSelectActuel - MillisSelectPrecedent >
         DUREE_AFFICHAGE_SELECTION) &&
        SelectionTempo == true) {
      SelectionTempo = false;
      ModeLCD = ModePrecedent;
      EffacerEcran();
    }
  }

  if (ModeLCD == MODE_AFFICHAGE) {

    AfficherMusique(listeChansonArtiste, *MusiqueActuelle, ETAT_PLAYING);
  }

  if (ModeLCD == MODE_PAUSE) {

    AfficherMusique(listeChansonArtiste, *MusiqueActuelle, ETAT_PAUSE);
  }

  if (ModeLCD == MODE_PLAY) {

    unsigned long MillisPlayActuel = millis();

    if (MillisPlayActuel - MillisPlayPrecedent < DUREE_AFFICHAGE_PLAY) {

      AfficherMusique(listeChansonArtiste, *MusiqueActuelle, ETAT_PLAY);

    } else {
      ModeLCD = MODE_AFFICHAGE;
      EffacerEcran();
    }
  }

  if (ModeLCD == MODE_VOLUME) {

    unsigned long MillisVolumeActuel = millis();

    if (MillisVolumeActuel - MillisVolumePrecedent < DUREE_AFFICHAGE_VOLUME) {

      if (VolumeChange) {
        AfficherVolume(VolumeActuelle);
      }

    } else {

      uint8_t Volume_Out[1] = {VolumeActuelle};
      Message MessageVolume = creerMessage(TYPE_VOLUME, Volume_Out, 1);
      esp_now_send(MAC_ROBOT, (uint8_t *)&MessageVolume, sizeof(MessageVolume));
      // Envoyer le
      // message-------------------------------------------------------

      ModeLCD = ModePrecedent;

      EffacerEcran();
    }
  }

  if (BoutonActuel == BOUTON_PRECEDENT &&
      (ModeLCD == MODE_SELECTION || ModeLCD == MODE_AFFICHAGE || ModeLCD == MODE_PAUSE) &&
      BoutonONS == false) {
    BoutonONS = true;

    EffacerEcran();
    *IndexMusique = *IndexMusique - 1;
    if (*IndexMusique < 0) {
      *IndexMusique = NB_CHANSON_MAX;
    }
    if (ModeLCD == MODE_AFFICHAGE || ModeLCD == MODE_PAUSE) {
      SelectionTempo = true;
      ModePrecedent = ModeLCD;
      ModeLCD = MODE_SELECTION;
    }
    if (SelectionTempo == true) {
      MillisSelectPrecedent = MillisSelectActuel;
    }
  }

  if (BoutonActuel == BOUTON_SUIVANT &&
      (ModeLCD == MODE_SELECTION || ModeLCD == MODE_AFFICHAGE || ModeLCD == MODE_PAUSE) &&
      BoutonONS == false) {
    BoutonONS = true;
    EffacerEcran();
    *IndexMusique = *IndexMusique + 1;
    if (*IndexMusique > NB_CHANSON_MAX) {
      *IndexMusique = 0;
    }
    if (ModeLCD == MODE_AFFICHAGE || ModeLCD == MODE_PAUSE) {
      SelectionTempo = true;
      ModePrecedent = ModeLCD;
      ModeLCD = MODE_SELECTION;
    }
    if (SelectionTempo == true) {
      MillisSelectPrecedent = MillisSelectActuel;
    }
  }

  if (BoutonActuel == BOUTON_SELECTION &&
      (ModeLCD == MODE_SELECTION || ModeLCD == MODE_AFFICHAGE ) &&
      BoutonONS == false) {
    BoutonONS = true;
    if (ModeLCD == MODE_SELECTION) {
      *MusiqueActuelle = *IndexMusique;

      Musique_Out[0] = (*MusiqueActuelle) + 1;
      Message MessageMusique = creerMessage(TYPE_SELECT_SONG, Musique_Out, 1);
      // Envoyer le message---------------------------
      esp_now_send(MAC_ROBOT, (uint8_t *)&MessageMusique,
                   sizeof(MessageMusique));

      ModeLCD = MODE_AFFICHAGE;

    } else

        if (ModeLCD == MODE_AFFICHAGE) {
      ModeLCD = MODE_SELECTION;
    }
    EffacerEcran();
  }

  if (BoutonActuel == BOUTON_PAUSE_PLAY && ModeLCD == MODE_AFFICHAGE &&
      BoutonONS == false) {
    BoutonONS = true;

    uint8_t Pause_Out[1] = {1};
    Message MessagePause = creerMessage(TYPE_PAUSE_PLAY, Pause_Out, 1);
    esp_now_send(MAC_ROBOT, (uint8_t *)&MessagePause, sizeof(MessagePause));

    ModeLCD = MODE_PAUSE;
    EffacerEcran();
  }

  if (BoutonActuel == BOUTON_PAUSE_PLAY && ModeLCD == MODE_PAUSE &&
      BoutonONS == false) {
    BoutonONS = true;

    uint8_t Play_Out[1] = {0};
    Message MessagePlay = creerMessage(TYPE_PAUSE_PLAY, Play_Out, 1);
    esp_now_send(MAC_ROBOT, (uint8_t *)&MessagePlay, sizeof(MessagePlay));

    MillisPlayPrecedent = millis();
    ModeLCD = MODE_PLAY;
    EffacerEcran();
  }

    if (BoutonActuel == BOUTON_67 &&
      BoutonONS == false) {
    BoutonONS = true;
    uint8_t SixSeven_Out [1] = {0};
    Message Message67 = creerMessage(TYPE_START_67, SixSeven_Out, 1);
    esp_now_send(MAC_ROBOT, (uint8_t *)&Message67, sizeof(Message67));
  }

  if (BoutonActuel == AUCUN_BOUTON) {
    BoutonONS = false;
  }

  if (VolumeChange) {
    VolumePrecedent = VolumeActuelle;
  }
  return;
}

void AfficherSelection(listeLecture listeChansonArtiste[], int num) {

  String l1point = "." + listeChansonArtiste[num].chanson;
  String l1 = (num + 1) + l1point;
  String l2 = " -" + listeChansonArtiste[num].ariste;
  int len1 = l1.length();
  int len2 = l2.length();
  int lenMax = max(len1, len2);

  unsigned long actuelMillis = millis();

  // --- ÉTAT 0 : PAUSE INITIALE DE 2 SECONDES ---
  if (etatDefilement == 0) {
    lcd.setCursor(0, 0);
    lcd.print(l1.substring(0, 16));
    lcd.setCursor(0, 1);
    lcd.print(l2.substring(0, 16));

    if (actuelMillis - precedentMillis >= DUREE_AFFICHAGE_DEBUT) {
      precedentMillis = actuelMillis;
      if (lenMax > 16) {
        etatDefilement = 1; // On passe au défilement si le texte est long
        indexDefilement = 1;
      } else {
        etatDefilement = 2; // Sinon, on saute directement à la pause de fin
      }
    }
  }

  // --- ÉTAT 1 : DÉFILEMENT (Toutes les 700ms) ---
  else if (etatDefilement == 1) {
    if (actuelMillis - precedentMillis >= DUREE_AFFICHAGE_DEFILEMENT) {
      precedentMillis = actuelMillis;

      String l1Extended = l1 + "                ";
      String l2Extended = l2 + "                ";

      // Rafraîchissement Ligne 1
      lcd.setCursor(0, 0);
      if (len1 > 16) {
        lcd.print(l1Extended.substring(indexDefilement, indexDefilement + 16));
      } else {
        lcd.print(l1.substring(0, 16));
      }

      // Rafraîchissement Ligne 2
      lcd.setCursor(0, 1);
      if (len2 > 16) {
        lcd.print(l2Extended.substring(indexDefilement, indexDefilement + 16));
      } else {
        lcd.print(l2.substring(0, 16));
      }

      indexDefilement++;

      // Si on a atteint la fin du texte le plus long
      if (indexDefilement > (lenMax - 16)) {
        etatDefilement = 2; // On passe à la pause de fin
      }
    }
  }

  // --- ÉTAT 2 : PAUSE DE FIN DE 2 SECONDES ---
  else if (etatDefilement == 2) {
    if (actuelMillis - precedentMillis >= DUREE_AFFICHAGE_FIN) {
      // La pause est finie, on réinitialise pour recommencer au début du texte
      EffacerEcran();
    }
  }
}

void AfficherMusique(listeLecture listeChansonArtiste[], int num, int etat) {

  String l2 = " " + listeChansonArtiste[num].chanson;
  int len2 = l2.length();

  unsigned long actuelMillis = millis();

  // --- ÉTAT 0 : PAUSE INITIALE DE 2 SECONDES ---
  if (etatDefilement == 0) {

    lcd.setCursor(0, 0);
    if (etat == ETAT_PLAYING) {
      lcd.print("Now playing ");
      lcd.write(byte(0));
      lcd.write(byte(1));
      lcd.write(byte(0));
      lcd.write(":");

    } else if (etat == ETAT_PAUSE) {
      lcd.print("Pause ");
      lcd.write(byte(4));
    } else if (etat == ETAT_PLAY) {
      lcd.print("Play ");
      lcd.write(byte(5));
    }

    lcd.setCursor(0, 1);
    lcd.print(l2.substring(0, 16));

    if (actuelMillis - precedentMillis >= DUREE_AFFICHAGE_DEBUT) {
      precedentMillis = actuelMillis;
      if (len2 > 16) {
        etatDefilement = 1; // On passe au défilement si le texte est long
        indexDefilement = 1;
      } else {
        etatDefilement = 2; // Sinon, on saute directement à la pause de fin
      }
    }
  }

  // --- ÉTAT 1 : DÉFILEMENT (Toutes les 700ms) ---
  else if (etatDefilement == 1) {
    if (actuelMillis - precedentMillis >= DUREE_AFFICHAGE_DEFILEMENT) {
      precedentMillis = actuelMillis;

      String l2Extended = l2 + "                ";

      // Rafraîchissement Ligne 2
      lcd.setCursor(0, 1);
      if (len2 > 16) {
        lcd.print(l2Extended.substring(indexDefilement, indexDefilement + 16));
      } else {
        lcd.print(l2.substring(0, 16));
      }

      indexDefilement++;

      // Si on a atteint la fin du texte le plus long
      if (indexDefilement > (len2 - 16)) {
        etatDefilement = 2; // On passe à la pause de fin
      }
    }
  }

  // --- ÉTAT 2 : PAUSE DE FIN DE 2 SECONDES ---
  else if (etatDefilement == 2) {
    if (actuelMillis - precedentMillis >= DUREE_AFFICHAGE_FIN) {
      // La pause est finie, on réinitialise pour recommencer au début du texte
      EffacerEcran();
    }
  }
}

void AfficherVolume(int pourcentage) {

  EffacerEcran();

  int Volume032 = (32.0 / 100.0) * pourcentage;
  // int Volume016 = Volume032/2;
  //  int Volume016 = FVolume016;
  String l1 = "Volume: "; //+ pourcentage;

  lcd.setCursor(0, 0);
  lcd.print(l1);
  lcd.print(pourcentage);
  lcd.write("%");

  lcd.setCursor(0, 1);
  // lcd.print(Volume016);

  for (int i = 0; i < (Volume032 / 2); i++) {
    lcd.write(byte(2));
  }
  if (Volume032 % 2 == 1) {
    lcd.write(byte(3));
  }
}
