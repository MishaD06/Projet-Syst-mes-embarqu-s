#include <Arduino.h>
#include <Wire.h>
#include "RTC.h"


// --- Conversion BCD ---
byte bcdToDec(byte val) { return (val >> 4) * 10 + (val & 0x0F); }
byte decToBcd(byte val) { return ((val / 10) << 4) | (val % 10); }

// --- Écriture complète (règle la RTC) ---
void setRTC(byte sec, byte min, byte hour, byte dow, byte date, byte month, byte year) {
  Wire.beginTransmission(DS1307_ADDRESS);
  Wire.write(0x00);                      // pointeur au registre secondes
  Wire.write(decToBcd(sec & 0x7F));      // secondes (bit 7 = CH, 0 = horloge active)
  Wire.write(decToBcd(min));             // minutes
  Wire.write(decToBcd(hour));            // heures (format 24h)
  Wire.write(decToBcd(dow));             // jour de la semaine (1 = lundi)
  Wire.write(decToBcd(date));            // jour du mois
  Wire.write(decToBcd(month));           // mois (1 = janvier, 10 = octobre, etc.)
  Wire.write(decToBcd(year));            // année sur 2 chiffres (25 = 2025)
  Wire.endTransmission();
}

// --- Lecture complète ---
void readRTC(byte *sec, byte *min, byte *hour, byte *dow, byte *date, byte *month, byte *year) {
  Wire.beginTransmission(DS1307_ADDRESS);
  Wire.write(0x00); // on lit à partir des secondes
  Wire.endTransmission();

  Wire.requestFrom(DS1307_ADDRESS, 7);

  byte rawSec   = Wire.read();      // bit 7 = CH
  byte rawMin   = Wire.read();
  byte rawHour  = Wire.read();      // bit 6 = format 12/24h
  byte rawDOW   = Wire.read();
  byte rawDate  = Wire.read();
  byte rawMonth = Wire.read();
  byte rawYear  = Wire.read();

  *sec   = bcdToDec(rawSec  & 0x7F);
  *min   = bcdToDec(rawMin);
  *hour  = bcdToDec(rawHour & 0x3F);
  *dow   = bcdToDec(rawDOW);
  *date  = bcdToDec(rawDate);
  *month = bcdToDec(rawMonth);
  *year  = bcdToDec(rawYear);
}
