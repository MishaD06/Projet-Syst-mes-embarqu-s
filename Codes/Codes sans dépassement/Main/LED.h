#ifndef LED     // Si LED n’est pas encore défini
#define LED       // On le définit

#define CLOCK_PIN 8   // P9813 CI
#define DATA_PIN  9   // P9813 DI
void initLED();
void setColor(unsigned char r, unsigned char g, unsigned char b);
void turnOff();
void ledTwoColorBlink(uint8_t rA,uint8_t gA,uint8_t bA,
                      uint8_t rB,uint8_t gB,uint8_t bB,
                      unsigned long periodMs, float dutyA=0.5f);

#endif LED
