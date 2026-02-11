#include <Arduino.h>
#include"Bouton.h"
#include "config.h"
void SetupBouton(){
  pinMode(BTN_VERT, INPUT_PULLUP); pinMode(BTN_ROUGE, INPUT_PULLUP);
}

bool elapsed(unsigned long now, unsigned long since, unsigned long delayMs){
  return (now - since) >= delayMs; // overflow-safe
}

void handleButton(Btn &b, bool &lp){
  unsigned long now = millis();
  bool etat = digitalRead(b.pin);
  if(etat != b.prev && elapsed(now, b.lastChange, DEBOUNCE_MS)){
    b.lastChange = now;
    lastActivity = now;
    b.tPress = (etat==LOW) ? now : 0;
    b.prev = etat;
  }
  if(b.prev==LOW && b.tPress && elapsed(now, b.tPress, HOLD_TIME_MS)){
    lp = true; b.tPress = 0;
  }
}
