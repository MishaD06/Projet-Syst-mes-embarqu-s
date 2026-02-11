#ifndef BME280       // Si BME280 n’est pas encore défini
#define BME280       // On le définit

#include <stdint.h>   // Pour les types de variables

#define BME280_ADRESSE 0x77 //Adresse I2C

void lireDonneesBrutes(int32_t &temp, int32_t &press, int32_t &hum);
float compensate_T_int32(int32_t adc_T);
float compensate_P_int64(int32_t adc_P);
float compensate_H_int32(int32_t adc_H);
void configurerCapteur();
void lireDonneesCalibration();

#endif
