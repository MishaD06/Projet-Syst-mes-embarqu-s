#include <Arduino.h>
#include "Lumiere.h"

uint16_t lireLumiere() {
  uint16_t valeurBrute = analogRead(CAPTEUR_LUMIERE);
  return valeurBrute;
}
