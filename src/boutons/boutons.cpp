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



//BoutonsNavigation LireBoutonMouvement() {

/*  if (digitalRead(BROCHE_JOYSTICK_VRX) < )
  
  
  if (digitalRead(BROCHE_JOYSTICK_VRX) < )*/


