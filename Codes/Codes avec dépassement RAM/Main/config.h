#ifndef config_H
#define config_H
// ===== CONFIGURATIONS (pas de RAM utilisée) =====
extern unsigned long HOLD_TIME_MS; //5000 changer config
#define CONFIG_IDLE_MS    10000UL 
#define BLINK_PERIOD_MS   1000UL
extern unsigned long TIME_BEF_MEASURE;  //2000UL à changer dans config
extern unsigned long TAILLE_MAX;        // 2000 à changer dans config

extern bool sdReady;

struct Mesures {
  int16_t temperature;    // centièmes de °C (ex: 2534 = 25.34°C)
  int16_t pression;       // 0.1 hPa (ex: 10132 = 1013.2 hPa)
  uint16_t humidite;      // 0.1 % (ex: 523 = 52.3 %)
  uint16_t luminosite;

  int16_t latInt;         // Partie entière latitude
  int32_t latDec;         // Partie décimale * 100000
  int16_t lonInt;         // Partie entière longitude
  int32_t lonDec;         // Partie décimale * 100000

  uint8_t Heure, Minutes, Secondes;
  uint8_t Jour, Mois, Annee;
};




#endif
