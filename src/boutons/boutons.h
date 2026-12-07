#ifndef BOUTONS_H
#define BOUTONS_H

#include <Arduino.h>

enum BoutonsNavigation : uint8_t {
  AUCUN_BOUTON,
  BOUTON_PRECEDENT,
  BOUTON_SUIVANT,
  BOUTON_SELECTION,
  BOUTON_PAUSE,
  BOUTON_PLAY
};

// A voir si on decide de faire aussi des diagonal
enum BoutonsMouvement : uint8_t {
  AUCUN_MOUVEMENT,
  AVANCE,
  RECULE,
  TOURNE_GAUCHE,
  TOURNE_DROITE,
};


// Boutons de navigation (à confirmer)
const int BROCHE_JOYSTICK_SW = 16;
const int BROCHE_ENCODEUR_CLK = 17;
const int BROCHE_ENCODEUR_DT = 18;
const int BROCHE_ENCODEUR_SW = 19;


const int BROCHE_JOYSTICK_VRX = 34;
const int BROCHE_JOYSTICK_VRY = 35;
const int BROCHE_VOLUME = 32;

void BoutonsInit();

/**
 * @brief Indique quel bouton de navigation vient d'être appuyé.
 * @return Bouton appuyé, ou AUCUN_BOUTON.
 */
BoutonsNavigation LireBoutonNavigation();




#endif
