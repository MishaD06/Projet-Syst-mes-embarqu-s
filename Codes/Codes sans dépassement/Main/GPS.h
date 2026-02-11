#ifndef SIMPLE_GPS
#define SIMPLE_GPS

#include <Arduino.h>
#include <SoftwareSerial.h>

#define GPS_RX_PIN 5
#define GPS_TX_PIN 6

void beginGPS();       // Initialisation du GPS
void updateGPS();      // Lire et parser les nouvelles trames GPS

void getLatitudeInt(int16_t* deg, int32_t* dec);
void getLongitudeInt(int16_t* deg, int32_t* dec);
void getDateStr(char* buf, size_t size); // "DD/MM/YY"
void getTimeStr(char* buf, size_t size); // "HH:MM:SS"

#endif
