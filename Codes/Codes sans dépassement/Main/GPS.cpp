#include "GPS.h"
#include <SoftwareSerial.h>
#include <stdlib.h>
#include <string.h>

static SoftwareSerial gpsSerial(GPS_RX_PIN, GPS_TX_PIN);

// Coordonnées stockées sous forme entière pour SD
static int16_t latInt = 0;
static int32_t latDec = 0;
static int16_t lonInt = 0;
static int32_t lonDec = 0;

static char date[7] = "";   // "DDMMYY"
static char time[7] = "";   // "HHMMSS"

static char nmeaBuffer[64];
static uint8_t bufferIndex = 0;

void beginGPS() {
    gpsSerial.begin(9600);
}

void updateGPS() {
    while (gpsSerial.available()) {
        char c = gpsSerial.read();

        if (c == '\n') {
            nmeaBuffer[bufferIndex] = '\0';
            bufferIndex = 0;

            // On ne garde que les trames RMC
            if (strncmp(nmeaBuffer, "$GNRMC", 6) == 0 || strncmp(nmeaBuffer, "$GPRMC", 6) == 0) {
                // Extraction manuelle des champs séparés par virgule
                const char* fields[13];
                uint8_t f = 0;
                fields[0] = nmeaBuffer; // start
                for (int i = 0; nmeaBuffer[i] != '\0' && f < 13; i++) {
                    if (nmeaBuffer[i] == ',') {
                        nmeaBuffer[i] = '\0';
                        fields[++f] = &nmeaBuffer[i + 1];
                    }
                }

                // Vérifie nombre minimal de champs
                if (f < 9) return;

                // Vérifie trame valide ('A')
                if (fields[2][0] != 'A') return;

                // Heure et date
                strncpy(time, fields[1], 6); time[6] = '\0';
                strncpy(date, fields[9], 6); date[6] = '\0';

                // Latitude : DDMM.MMMM
                if (strlen(fields[3]) >= 4) {
                    double rawLat = atof(fields[3]);
                    int deg = (int)(rawLat / 100);
                    double min = rawLat - deg * 100;
                    latInt = deg;
                    latDec = (int)(min * 100000 / 60.0);
                    if (fields[4][0] == 'S') latInt = -latInt;
                }

                // Longitude : DDDMM.MMMM
                if (strlen(fields[5]) >= 5) {
                    double rawLon = atof(fields[5]);
                    int deg = (int)(rawLon / 100);
                    double min = rawLon - deg * 100;
                    lonInt = deg;
                    lonDec = (int)(min * 100000 / 60.0);
                    if (fields[6][0] == 'W') lonInt = -lonInt;
                }
            }
        } 
        else if (c != '\r' && bufferIndex < sizeof(nmeaBuffer) - 1) {
            nmeaBuffer[bufferIndex++] = c;
        }
    }
}


// Accès aux coordonnées sous forme entière
void getLatitudeInt(int16_t* deg, int32_t* dec) { *deg = latInt; *dec = latDec; }
void getLongitudeInt(int16_t* deg, int32_t* dec){ *deg = lonInt; *dec = lonDec; }

void getDateStr(char* buf, size_t size) {
    if(size<9) return;
    if(strlen(date)<6){ buf[0]='\0'; return; }
    snprintf(buf,size,"%.2s/%.2s/%.2s",date,date+2,date+4);
}

void getTimeStr(char* buf, size_t size) {
    if(size<9) return;
    if(strlen(time)<6){ buf[0]='\0'; return; }
    snprintf(buf,size,"%.2s:%.2s:%.2s",time,time+2,time+4);
}
