#ifndef Bouton     // Si Bouton n’est pas encore défini
#define Bouton       // On le définit

#define FONCTION BOUTON
#define BTN_VERT 2
#define BTN_ROUGE  3

struct Btn { uint8_t pin; bool prev; unsigned long tPress; unsigned long lastChange; };

const unsigned long DEBOUNCE_MS = 20UL;

extern unsigned long lastActivity;
extern unsigned long HOLD_TIME_MS;

void handleButton(Btn &b, bool &lp);
bool elapsed(unsigned long now, unsigned long since, unsigned long delayMs);
void SetupBouton();

#endif
