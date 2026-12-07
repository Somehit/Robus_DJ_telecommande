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

// A voir si on decide de faire aussi des diagonales
enum ControleMouvement : uint8_t {
  AUCUN_MOUVEMENT,
  AVANCE,
  RECULE,
  TOURNE_GAUCHE,
  TOURNE_DROITE
};

enum PositionJoystick : uint8_t {
  MILLIEU,
  HAUT,
  BAS,
  GAUCHE,
  DROITE,
  HAUT_GUACHE,
  HAUT_DROIT,
  BAS_GUACHE,
  BAS_DROIT
};


// Boutons de navigation (à confirmer)

const int BROCHE_ENCODEUR_CLK = 33;
const int BROCHE_ENCODEUR_DT = 32;
const int BROCHE_ENCODEUR_SW = 35;


const int BROCHE_JOYSTICK_SW = 16;
const int BROCHE_JOYSTICK_VRX = 22;
const int BROCHE_JOYSTICK_VRY = 23;
const int BROCHE_VOLUME = 34;

void BoutonsInit();

/**
 * @brief Indique quel bouton de navigation vient d'être appuyé.
 * @return Bouton appuyé, ou AUCUN_BOUTON.
 */
BoutonsNavigation LireBoutonNavigation();

/**
 * @brief Indique dans quel position le joystick est.
 * @return Direction du joystick.
 */
PositionJoystick LirePositionJoystick();

#endif
