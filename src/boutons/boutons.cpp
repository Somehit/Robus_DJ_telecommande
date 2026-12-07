#include "boutons.h"

bool MemoirePause;

void BoutonsInit() {
  pinMode(BROCHE_ENCODEUR_CLK, INPUT_PULLUP);
  pinMode(BROCHE_ENCODEUR_DT, INPUT_PULLUP);
  pinMode(BROCHE_ENCODEUR_SW, INPUT_PULLUP);
  pinMode(BROCHE_JOYSTICK_SW, INPUT_PULLUP);

  MemoirePause = false;
}

BoutonsNavigation LireBoutonNavigation() {

  if (digitalRead(BROCHE_ENCODEUR_CLK) == LOW) {
    if (digitalRead(BROCHE_ENCODEUR_DT) == LOW) {
      return BOUTON_SUIVANT;
    } else if (digitalRead(BROCHE_ENCODEUR_DT) == HIGH) {
      return BOUTON_PRECEDENT;
    }
  }
  if ((digitalRead(BROCHE_ENCODEUR_SW) == LOW)) {
    return BOUTON_SELECTION;
  }

  if ((digitalRead(BROCHE_JOYSTICK_SW) == LOW)) {
    if (MemoirePause == false) {
      MemoirePause = true;
      return BOUTON_PAUSE;
    }
    if (MemoirePause == true) {
      MemoirePause = false;
      return BOUTON_PLAY;
    }
  }

  return AUCUN_BOUTON;
}



PositionJoystick LirePositionJoystick() {

    int vrx = analogRead(BROCHE_JOYSTICK_VRX);
    int vry = analogRead(BROCHE_JOYSTICK_VRY);

    // Seuils pour détecter une direction franche (et laisser une zone morte au centre)
    const int SEUIL_BAS = 800;
    const int SEUIL_HAUT = 3200;

    bool haut   = (vrx < SEUIL_BAS);
    bool bas    = (vrx > SEUIL_HAUT);
    bool gauche = (vry < SEUIL_BAS);
    bool droite = (vry > SEUIL_HAUT);

    // Vérifie les diagonales
    if (haut && gauche) return HAUT_GUACHE;
    if (haut && droite) return HAUT_DROIT;
    if (bas && gauche)  return BAS_GUACHE;
    if (bas && droite)  return BAS_DROIT;

    // Vérifie les directions
    if (haut)   return HAUT;
    if (bas)    return BAS;
    if (gauche) return GAUCHE;
    if (droite) return DROITE;

    // 3. Sinon, le joystick est au repos
    return MILLIEU;

}

