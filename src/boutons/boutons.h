#ifndef BOUTONS_H
#define BOUTONS_H

#include <Arduino.h>
#include <protocole/protocole.h>
#include <radio/radio.h>

enum BoutonsNavigation : uint8_t {
  AUCUN_BOUTON,
  BOUTON_PRECEDENT,
  BOUTON_SUIVANT,
  BOUTON_SELECTION,
  BOUTON_PAUSE,
  BOUTON_PLAY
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

// A voir si on decide de faire aussi des diagonales
enum ControleMouvement : uint8_t {
  AUCUN_MOUVEMENT,
  AVANCE,
  RECULE,
  TOURNE_GAUCHE,
  TOURNE_DROITE
};

const int BROCHE_MODE_MAN = 5;

const int BROCHE_ENCODEUR_CLK = 22; //35
const int BROCHE_ENCODEUR_DT = 23; //32
const int BROCHE_ENCODEUR_SW = 16; //33

const int BROCHE_JOYSTICK_SW = 32;
const int BROCHE_JOYSTICK_VRX = 35;
const int BROCHE_JOYSTICK_VRY = 34;
const int BROCHE_VOLUME = 33;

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

/**
 * @brief Indique si on est en mode manuel.
 * @return 1 pour manuel et 0 pour auto.
 */
bool ModeManuel();

void ControlManuelle();

#endif
