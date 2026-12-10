#include "boutons.h"

bool MemoirePause;
bool EtatPrecedent;
BoutonsNavigation BoutonPrecedent;

unsigned long Millis67Precedent = -1;

void BoutonsInit() {
  pinMode(BROCHE_ENCODEUR_CLK, INPUT_PULLUP);
  pinMode(BROCHE_ENCODEUR_DT, INPUT_PULLUP);
  pinMode(BROCHE_ENCODEUR_SW, INPUT_PULLUP);
  pinMode(BROCHE_JOYSTICK_SW, INPUT_PULLUP);
  pinMode(BROCHE_MODE_MAN, INPUT_PULLUP);

  EtatPrecedent = digitalRead(BROCHE_MODE_MAN);
  BoutonPrecedent = AUCUN_BOUTON;
  MemoirePause = false;
}

// Fontionne mais Empeche les commande quand entre deux coche
/* BoutonsNavigation LireBoutonNavigation() {

  if ((digitalRead(BROCHE_ENCODEUR_SW) == LOW)) {
    return BOUTON_SELECTION;
  }

  if (digitalRead(BROCHE_JOYSTICK_SW) == LOW) {
    if (Millis67Precedent == -1) {
      Millis67Precedent = millis();
    }
  }
  if (digitalRead(BROCHE_ENCODEUR_CLK) == LOW) {
    if (digitalRead(BROCHE_ENCODEUR_DT) == LOW) {
      return BOUTON_PRECEDENT;
    } else if (digitalRead(BROCHE_ENCODEUR_DT) == HIGH) {
      return BOUTON_SUIVANT;
    }
  }

  if (Millis67Precedent != -1) {

    if (digitalRead(BROCHE_JOYSTICK_SW) == HIGH) {
      if (millis() - Millis67Precedent < 3000) {
        Serial.println("===============================================");
        Millis67Precedent = -1;
        return BOUTON_PAUSE_PLAY;
      } else {
        Serial.println("==mmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm=");
        Millis67Precedent = -1;
        return BOUTON_67;
      }
    }
  }

  return AUCUN_BOUTON;
} */

BoutonsNavigation LireBoutonNavigation() {
  static int DernierEtatCLK = HIGH;
  BoutonsNavigation BoutonActuel = AUCUN_BOUTON;
  int EtatActuelCLK = digitalRead(BROCHE_ENCODEUR_CLK);

  // Bouton de l'encodeur
  if ((digitalRead(BROCHE_ENCODEUR_SW) == LOW)) {
    BoutonActuel = BOUTON_SELECTION;
  }

  if (digitalRead(BROCHE_JOYSTICK_SW) == LOW) {
    if (Millis67Precedent == -1) {
      Millis67Precedent = millis();
    }
  }

  // Rotation de l'encodeur (toujours vérifiée pour maintenir DernierEtatCLK à
  // jour)

  // On détecte N'IMPORTE QUEL changement sur CLK (montant ou descendant)
  if (EtatActuelCLK != DernierEtatCLK && EtatActuelCLK == HIGH) {
    // Si DT est différent de CLK, on tourne dans un sens
    if (digitalRead(BROCHE_ENCODEUR_DT) != EtatActuelCLK) {
      BoutonActuel = BOUTON_SUIVANT;
    } else {
      BoutonActuel = BOUTON_PRECEDENT;
    }
  }

  DernierEtatCLK = EtatActuelCLK;

  if (Millis67Precedent != -1) {

    if (digitalRead(BROCHE_JOYSTICK_SW) == HIGH) {
      if (millis() - Millis67Precedent < 3000) {
        Serial.println("===============================================");
        BoutonActuel = BOUTON_PAUSE_PLAY;
      } else {
        Serial.println("==mmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm=");
        BoutonActuel = BOUTON_67;
      }
      Millis67Precedent = -1;
    }
  }
  return BoutonActuel;
}

PositionJoystick LirePositionJoystick() {

  int vrx = analogRead(BROCHE_JOYSTICK_VRX);
  int vry = analogRead(BROCHE_JOYSTICK_VRY);

  // Seuils pour détecter une direction franche (et laisser une zone morte au
  // centre)
  const int SEUIL_BAS = 800;
  const int SEUIL_HAUT = 3200;

  bool haut = (vrx < SEUIL_BAS);
  bool bas = (vrx > SEUIL_HAUT);
  bool droite = (vry < SEUIL_BAS);
  bool gauche = (vry > SEUIL_HAUT);

  // Vérifie les diagonales
  if (haut && gauche)
    return HAUT_GAUCHE;
  if (haut && droite)
    return HAUT_DROIT;
  if (bas && gauche)
    return BAS_GAUCHE;
  if (bas && droite)
    return BAS_DROIT;

  // Vérifie les directions
  if (haut)
    return HAUT;
  if (bas)
    return BAS;
  if (gauche)
    return GAUCHE;
  if (droite)
    return DROITE;

  // 3. Sinon, le joystick est au repos
  return MILLIEU;
}

bool ModeManuel() {
  bool EtatActuel = digitalRead(BROCHE_MODE_MAN);
  bool changementEtat = (EtatActuel != EtatPrecedent);

  if (changementEtat) {
    uint8_t Mode_Out[1] = {EtatActuel};
    Message MessageMode = creerMessage(TYPE_SWITCH_MODE, Mode_Out, 1);
    // Envoyer le message------------------------
    esp_now_send(MAC_ROBOT, (uint8_t *)&MessageMode, sizeof(MessageMode));
  }

  EtatPrecedent = EtatActuel;
  return EtatActuel;
}

unsigned long precedentMillisMan = 0;

void ControlManuelle() {
  uint8_t Mouvement_Out[1] = {LirePositionJoystick()};

  unsigned long MillisActuelMan = millis();

  if ((MillisActuelMan - precedentMillisMan) >= 200) {
    precedentMillisMan = millis();
    Message MessageMouvement = creerMessage(TYPE_MOVEMENT, Mouvement_Out, 1);

    Serial.print(Mouvement_Out[0]);
    // Envoyer le message------------------------
    esp_now_send(MAC_ROBOT, (uint8_t *)&MessageMouvement,
                 sizeof(MessageMouvement));
  }
}
