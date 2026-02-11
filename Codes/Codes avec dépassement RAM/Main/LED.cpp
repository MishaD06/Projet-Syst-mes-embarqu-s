#include <Arduino.h>
#include <Wire.h>
#include "LED.h"
#include"config.h"
void initLED(){
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  digitalWrite(DATA_PIN, LOW);
  digitalWrite(CLOCK_PIN, LOW);
}

void sendBit(unsigned char bitValue){
  digitalWrite(DATA_PIN, bitValue ? HIGH : LOW);
  digitalWrite(CLOCK_PIN, HIGH); delayMicroseconds(1);
  digitalWrite(CLOCK_PIN, LOW);
}

void sendZeroFrame(){ for(int i=0;i<32;i++) sendBit(0); }

void sendByte(unsigned char value){
  for(int i=0;i<8;i++){ sendBit(value & 0x80); value <<= 1; }
}

void setColor(unsigned char r, unsigned char g, unsigned char b){
  unsigned char flag = 0xC0 | ((b & 0xC0)>>2) | ((g & 0xC0)>>4) | ((r & 0xC0)>>6);
  sendZeroFrame();
  sendByte(flag); sendByte(b); sendByte(g); sendByte(r);
  sendZeroFrame();
}

void turnOff(){
  setColor(0,0,0); 
}

void SetupRGB(){
  pinMode(CLOCK_PIN, OUTPUT); pinMode(DATA_PIN, OUTPUT);
  digitalWrite(CLOCK_PIN, LOW); digitalWrite(DATA_PIN, LOW);
}

// ===== LED BLINK STATE =====
struct LedBlink { unsigned long t0=0; bool phase=false; } led;
void ledTwoColorBlink(uint8_t rA,uint8_t gA,uint8_t bA,
                      uint8_t rB,uint8_t gB,uint8_t bB,
                      unsigned long periodMs, float dutyA=0.5f){
  unsigned long now = millis();
  unsigned long durA = (unsigned long)(periodMs * dutyA);
  unsigned long durB = periodMs - durA;
  unsigned long dt = now - led.t0;
  if(!led.phase){ setColor(rA,gA,bA); if(dt>=durA){ led.phase=true; led.t0=now; } }
  else          { setColor(rB,gB,bB); if(dt>=durB){ led.phase=false; led.t0=now; } } 

}
