// ===== LIBRARIES =====
#include <Wire.h>
#include <SD.h>
#include "BME280.h"
#include "LED.h"
#include "Bouton.h"
#include "RTC.h"
#include "Lumiere.h"
#include "Fonctions_SD.h"
#include "GPS.h"
#include "config.h"

unsigned long LAST_MEASURE;
bool sdReady = false;

//===== CONFIG ======
unsigned long HOLD_TIME_MS    =  5000UL; // changer config
unsigned long TIME_BEF_MEASURE = 2000UL; // à changer dans config
unsigned long TAILLE_MAX    =    2000; // à changer dans config

// ===== MODES =====
enum Mode { STANDARD, CONFIG, MAINTENANCE, ECO };
Mode mode = STANDARD, prevBeforeMaint = STANDARD;

// ===== CODES ERREURS =====
enum ErrorCode { ERR_NONE=0, ERR_RTC, ERR_GPS_ACCESS, ERR_SENSOR_ACCESS,
                 ERR_SENSOR_INCOHERENT, ERR_SD_FULL, ERR_SD_RW };
ErrorCode errorCode = ERR_NONE;
unsigned long lastActivity = 0;

// ====== FONCTIONS ======

// Récupération mesures depuis capteurs
Mesures getMesures() {
  Mesures m;
  int32_t rawTemp, rawPress, rawHum;

  lireDonneesBrutes(rawTemp, rawPress, rawHum);
  m.temperature = compensate_T_int32(rawTemp);         // centièmes °C
  m.humidite    = (uint16_t)(compensate_H_int32(rawHum)/1024*10); 
  m.pression    = (uint16_t)((compensate_P_int64(rawPress)/256)/100*10); 
  m.luminosite  = lireLumiere();

  updateGPS();
  getLatitudeInt(&m.latInt, &m.latDec);
  getLongitudeInt(&m.lonInt, &m.lonDec);

  byte sec, min, hour, dow, date, month, year;
  readRTC(&sec, &min, &hour, &dow, &date, &month, &year);

  char gpsTime[9] = "", gpsDate[9] = "";
  getTimeStr(gpsTime, sizeof(gpsTime));
  getDateStr(gpsDate, sizeof(gpsDate));

  if(strlen(gpsTime)==8 && strlen(gpsDate)==8) {
    m.Heure = (gpsTime[0]-'0')*10 + (gpsTime[1]-'0');
    m.Minutes = (gpsTime[3]-'0')*10 + (gpsTime[4]-'0');
    m.Secondes = (gpsTime[6]-'0')*10 + (gpsTime[7]-'0');
    m.Jour = (gpsDate[0]-'0')*10 + (gpsDate[1]-'0');
    m.Mois = (gpsDate[3]-'0')*10 + (gpsDate[4]-'0');
    m.Annee = (gpsDate[6]-'0')*10 + (gpsDate[7]-'0');
  } else {
    m.Heure = hour; m.Minutes = min; m.Secondes = sec;
    m.Jour = date; m.Mois = month; m.Annee = year;
  }

  genereNomFichierRTC(fichierCourant);
  return m;
}


// Formate les mesures pour SD (entier + décimale)
void formaterMesure(const Mesures& m, char* buffer, size_t taille) {
  int tempInt  = m.temperature/100;
  int tempDec  = abs(m.temperature%100);

  int pressInt = m.pression/10;
  int pressDec = abs(m.pression%10);

  int humInt   = m.humidite/10;
  int humDec   = abs(m.humidite%10);

  snprintf(buffer, taille,
    "%02u/%02u/%02u %02u:%02u:%02u;%d,%02d;%d,%d;%d,%d;%u;%d,%05d;%05d,%05d",
    m.Jour, m.Mois, m.Annee,
    m.Heure, m.Minutes, m.Secondes,
    tempInt, tempDec,
    pressInt, pressDec,
    humInt, humDec,
    m.luminosite,
    m.latInt, m.latDec,
    m.lonDec, m.lonInt
  );
}

// Affiche les mesures sur moniteur série
void afficherMesures(const Mesures& m) {
    Serial.print(m.Jour); Serial.print('/');
    Serial.print(m.Mois); Serial.print('/');
    Serial.print(2000 + m.Annee);
    Serial.print(' '); Serial.print(m.Heure); Serial.print(':');
    Serial.print(m.Minutes); Serial.print(':'); Serial.print(m.Secondes);

    // Température
    Serial.print("  T=");
    Serial.print(m.temperature / 100);        // partie entière
    Serial.print('.');
    int tempDec = abs(m.temperature % 100);
    if(tempDec < 10) Serial.print('0');      // ajoute zéro si nécessaire
    Serial.print(tempDec);
    Serial.print("°C");

    // Pression
    Serial.print("  P=");
    Serial.print(m.pression / 10);           // partie entière
    Serial.print('.');
    Serial.print(abs(m.pression % 10));
    Serial.print(" hPa");

    // Humidité
    Serial.print("  H=");
    Serial.print(m.humidite / 10);
    Serial.print('.');
    Serial.print(abs(m.humidite % 10));
    Serial.print('%');

    // Luminosité
    Serial.print("  L="); Serial.print(m.luminosite);

    // Latitude
    Serial.print("  Lat=");
    Serial.print(m.latInt);
    Serial.print('.');
    int32_t latDec = m.latDec;
    // Affichage sur 5 chiffres
    if(latDec < 10000) Serial.print('0');
    if(latDec < 1000) Serial.print('0');
    if(latDec < 100) Serial.print('0');
    if(latDec < 10) Serial.print('0');
    Serial.print(abs(latDec));

    // Longitude
    Serial.print(" Lon: ");
    Serial.print(m.lonInt);
    Serial.print('.');
    int32_t lonDec = m.lonDec;
    if(lonDec < 10000) Serial.print('0');
    if(lonDec < 1000) Serial.print('0');
    if(lonDec < 100) Serial.print('0');
    if(lonDec < 10) Serial.print('0');
    Serial.println(abs(lonDec));
}


// Acquisition complète + écriture SD
void acquisition(Mesures &m, unsigned long &LAST_MEASURE, bool ECO_GPS, bool Presence_SD) {
    // --- Récupération mesures capteurs + GPS ---
    m = getMesures();  

    // --- Formatage en chaîne compatible SD ---
    char ligne[80];  // buffer réduit pour RAM
    formaterMesure(m, ligne, sizeof(ligne));

    // --- Écriture sur SD ---
    if (Presence_SD && sdReady) {
        if (!ecrireFichier(ligne)) {
            errorCode = ERR_SD_RW;
        }
    } else if (!sdReady) {
        errorCode = ERR_SD_RW;
    }

    // --- Affichage sur moniteur série ---
    afficherMesures(m);

    // --- Mise à jour du dernier timestamp de mesure ---
    LAST_MEASURE = millis();
}


// Gestion LED
void updateLedBySpec() {
  if (errorCode == ERR_NONE) {
    switch (mode) {
      case STANDARD: setColor(0,255,0); break;
      case CONFIG: setColor(255,255,0); break;
      case ECO: setColor(0,0,255); break;
      case MAINTENANCE: setColor(255,165,0); break;
    }
    return;
  }
  switch (errorCode) {
    case ERR_RTC: ledTwoColorBlink(255,0,0,0,0,255,BLINK_PERIOD_MS,0.5f); break;
    case ERR_GPS_ACCESS: ledTwoColorBlink(255,0,0,255,255,0,BLINK_PERIOD_MS,0.5f); break;
    case ERR_SENSOR_ACCESS: ledTwoColorBlink(255,0,0,0,255,0,BLINK_PERIOD_MS,0.5f); break;
    case ERR_SENSOR_INCOHERENT: ledTwoColorBlink(0,255,0,255,0,0,BLINK_PERIOD_MS,0.66f); break;
    case ERR_SD_FULL: ledTwoColorBlink(255,0,0,255,255,255,BLINK_PERIOD_MS,0.5f); break;
    case ERR_SD_RW: ledTwoColorBlink(255,255,255,255,0,0,BLINK_PERIOD_MS,0.66f); break;
    default: break;
  }
}

// ===== BOUTONS =====
Btn bVert  { BTN_VERT,  HIGH, 0, 0 };
Btn bRouge { BTN_ROUGE, HIGH, 0, 0 };
void enterMode(Mode m) { mode = m; if (m == CONFIG) lastActivity = millis(); }

void setup() {
  Serial.begin(9600);
  Serial.println(F("[DEBUG] Démarrage système..."));

  Wire.begin();
  beginGPS();
  delay(500);

  Serial.println(F("[DEBUG] Init capteur BME280"));
  configurerCapteur();
  lireDonneesCalibration();

  Serial.println(F("[DEBUG] Init SD..."));
  sdReady = initSD();
  if (sdReady) Serial.println(F("[DEBUG] SD OK."));
  else Serial.println(F("[ERREUR] Carte SD absente ou non détectée."));

  initLED();

  if (digitalRead(BTN_ROUGE) == LOW) enterMode(CONFIG);
  else enterMode(STANDARD);

  LAST_MEASURE = millis();
  Serial.println(F("[DEBUG] Setup terminé."));
}

void lireConfigDepuisSerie() {
  if (Serial.available()) {
    char buffer[64];
    Serial.readBytesUntil('\n', buffer, sizeof(buffer));
    buffer[sizeof(buffer)-1] = '\0'; // sécurité

    char nom[16];
    unsigned long val;

    if (sscanf(buffer, "%15[^=]=%lu", nom, &val) == 2) {
      if (strcmp(nom, "HOLD") == 0) {
        HOLD_TIME_MS = val;
        Serial.print(F("HOLD_TIME_MS mis à jour : "));
        Serial.println(HOLD_TIME_MS);
      } else if (strcmp(nom, "TIME") == 0) {
        TIME_BEF_MEASURE = val;
        Serial.print(F("TIME_BEF_MEASURE mis à jour : "));
        Serial.println(TIME_BEF_MEASURE);
      } else if (strcmp(nom, "TAILLE") == 0) {
        TAILLE_MAX = val;
        Serial.print(F("TAILLE_MAX mis à jour : "));
        Serial.println(TAILLE_MAX);
      } else {
        Serial.println(F("Nom de paramètre inconnu. Utilisez HOLD=, TIME= ou TAILLE="));
      }
    } else {
      Serial.println(F("Format invalide. Exemple : HOLD=4000"));
    }
  }
}

void loop() {
  bool lpV = false, lpR = false;
  handleButton(bVert, lpV);
  handleButton(bRouge, lpR);

  unsigned long now = millis();
  if (mode == CONFIG && now - lastActivity >= CONFIG_IDLE_MS) enterMode(STANDARD);

  Mesures m;
  switch (mode) {
    case STANDARD:
      updateGPS();
      if (now - LAST_MEASURE >= TIME_BEF_MEASURE){
        Serial.println(F("Mesurage"));
        acquisition(m, LAST_MEASURE, false, true);
        LAST_MEASURE=now;
      }
      if (lpV) enterMode(ECO);
      if (lpR) { prevBeforeMaint = STANDARD; enterMode(MAINTENANCE); }
      break;
    case ECO:
      updateGPS();
      if (now - LAST_MEASURE >= TIME_BEF_MEASURE){
        Serial.println(F("Mesurage"));
        acquisition(m, LAST_MEASURE, true, true);
        LAST_MEASURE=now;
      }
      if (lpR) enterMode(STANDARD);
      break;
    case MAINTENANCE:
      updateGPS();
      if (now - LAST_MEASURE >= TIME_BEF_MEASURE){
        Serial.println(F("Mesurage"));
        acquisition(m, LAST_MEASURE, false, false);
        LAST_MEASURE=now;
      }
      if (lpR){
        initSD();
        enterMode(prevBeforeMaint);
      }
      break;
    case CONFIG:
      lireConfigDepuisSerie();
      break;
  }

  updateLedBySpec();
}
