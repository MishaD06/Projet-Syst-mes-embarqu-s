#include <Arduino.h>
#include <Wire.h>
#include "BME280.h"

int32_t t_fine; //variable importantes

//structure pour la calibration
struct DonneesCalibrationBME280 {
  uint16_t dig_T1;
  int16_t  dig_T2;
  int16_t  dig_T3;

  uint16_t dig_P1;
  int16_t  dig_P2;
  int16_t  dig_P3;
  int16_t  dig_P4;
  int16_t  dig_P5;
  int16_t  dig_P6;
  int16_t  dig_P7;
  int16_t  dig_P8;
  int16_t  dig_P9;

  uint8_t  dig_H1;
  int16_t  dig_H2;
  uint8_t  dig_H3;
  int16_t  dig_H4;
  int16_t  dig_H5;
  int8_t   dig_H6;
};

DonneesCalibrationBME280 calib;

//Fonction de compensation temperature(faut voir la data sheet pour comprendre)
float compensate_T_int32(int32_t adc_T) {
  int32_t var1, var2, T;
  var1 = ((((adc_T >> 3) - ((int32_t)calib.dig_T1 << 1))) * ((int32_t)calib.dig_T2)) >> 11;
  var2 = (((((adc_T >> 4) - ((int32_t)calib.dig_T1)) * ((adc_T >> 4) - ((int32_t)calib.dig_T1))) >> 12) * ((int32_t)calib.dig_T3)) >> 14;
  t_fine = var1 + var2;
  T = (t_fine * 5 + 128) >> 8;
  return T;
}

//Fonction de compensation temperature
float compensate_P_int64(int32_t adc_P) {
  int64_t var1, var2, p;
  var1 = ((int64_t)t_fine) - 128000;
  var2 = var1 * var1 * (int64_t)calib.dig_P6;
  var2 = var2 + ((var1 * (int64_t)calib.dig_P5) << 17);
  var2 = var2 + (((int64_t)calib.dig_P4) << 35);
  var1 = ((var1 * var1 * (int64_t)calib.dig_P3) >> 8) + ((var1 * (int64_t)calib.dig_P2) << 12);
  var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)calib.dig_P1) >> 33;
  if (var1 == 0) {
    return 0; // Évite la division par zéro
  }
  p = 1048576 - adc_P;
  p = (((p << 31) - var2) * 3125) / var1;
  var1 = (((int64_t)calib.dig_P9) * (p >> 13) * (p >> 13)) >> 25;
  var2 = (((int64_t)calib.dig_P8) * p) >> 19;
  p = ((p + var1 + var2) >> 8) + (((int64_t)calib.dig_P7) << 4);
  return (uint32_t)p;
}

//Fonction de compensation temperature
float compensate_H_int32(int32_t adc_H) {
  int32_t v_x1_u32r;
  v_x1_u32r = (t_fine - ((int32_t)76800));
  v_x1_u32r = (((((adc_H << 14) - (((int32_t)calib.dig_H4) << 20) - (((int32_t)calib.dig_H5) * v_x1_u32r)) + ((int32_t)16384)) >> 15) * (((((((v_x1_u32r * ((int32_t)calib.dig_H6)) >> 10) * (((v_x1_u32r * ((int32_t)calib.dig_H3)) >> 11) + ((int32_t)32768))) >> 10) + ((int32_t)2097152)) * ((int32_t)calib.dig_H2) + 8192) >> 14));
  v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) * ((int32_t)calib.dig_H1)) >> 4));
  v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
  v_x1_u32r = (v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r);
  return (uint32_t)(v_x1_u32r >> 12);
}


//Fonction utiles
void ecrireRegistre(byte reg, byte data) {
  Wire.beginTransmission(BME280_ADRESSE);
  Wire.write(reg);
  Wire.write(data);
  Wire.endTransmission();
}


uint8_t lireRegistre8bits(byte reg) {
  Wire.beginTransmission(BME280_ADRESSE);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(BME280_ADRESSE, 1);
  return Wire.read();
}

uint16_t lireRegistre16bits_LE(byte reg) {
  Wire.beginTransmission(BME280_ADRESSE);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(BME280_ADRESSE, 2);
  byte lsb = Wire.read(); // Lit l'octet de poids faible (LSB)
  byte msb = Wire.read(); // Lit l'octet de poids fort (MSB)
  return (uint16_t)msb << 8 | lsb; // Combine les deux
}

int16_t lireRegistreS16bits_LE(byte reg) {
  // On utilise la fonction précédente et on "caste" le résultat en signé
  return (int16_t)lireRegistre16bits_LE(reg);
}

void lireDonneesBrutes(long &temp, long &press, long &hum) {
  // Lecture groupée : Pression (3 octets), Température (3 octets), Humidité (2 octets)
  Wire.beginTransmission(BME280_ADRESSE);
  Wire.write(0xF7); // Registre de départ (Pression MSB)
  Wire.endTransmission();
  Wire.requestFrom(BME280_ADRESSE, 8);

  if (Wire.available() < 8) {
    Serial.println("Erreur : lecture BME280 incomplète !");
    temp = press = hum = 0;
    return;
  }

  // Lecture des 8 octets
  byte p_msb  = Wire.read();
  byte p_lsb  = Wire.read();
  byte p_xlsb = Wire.read();
  byte t_msb  = Wire.read();
  byte t_lsb  = Wire.read();
  byte t_xlsb = Wire.read();
  byte h_msb  = Wire.read();
  byte h_lsb  = Wire.read();

  // --- Assemblage des valeurs brutes ---
  // 20 bits pour pression et température, 16 bits pour humidité
  press = ((uint32_t)p_msb << 12) | ((uint32_t)p_lsb << 4) | ((uint32_t)p_xlsb >> 4);
  temp  = ((uint32_t)t_msb << 12) | ((uint32_t)t_lsb << 4) | ((uint32_t)t_xlsb >> 4);
  hum   = ((uint32_t)h_msb << 8)  | (uint32_t)h_lsb;
}

void configurerCapteur() {
  // Registre ctrl_hum (0xF2), oversampling x1 pour l'humidité
  // 0b00000001 = 0x01
  ecrireRegistre(0xF2, 0x01);

  // Registre ctrl_meas (0xF4) :
  // oversampling x1 temp (0b001), oversampling x1 press (0b001), mode normal (0b11)
  // 0b00100111 = 0x27
  ecrireRegistre(0xF4, 0x27);
}

void lireDonneesCalibration() {
  calib.dig_T1 = lireRegistre16bits_LE(0x88);
  calib.dig_T2 = lireRegistreS16bits_LE(0x8A);
  calib.dig_T3 = lireRegistreS16bits_LE(0x8C);

  calib.dig_P1 = lireRegistre16bits_LE(0x8E);
  calib.dig_P2 = lireRegistreS16bits_LE(0x90);
  calib.dig_P3 = lireRegistreS16bits_LE(0x92);
  calib.dig_P4 = lireRegistreS16bits_LE(0x94);
  calib.dig_P5 = lireRegistreS16bits_LE(0x96);
  calib.dig_P6 = lireRegistreS16bits_LE(0x98);
  calib.dig_P7 = lireRegistreS16bits_LE(0x9A);
  calib.dig_P8 = lireRegistreS16bits_LE(0x9C);
  calib.dig_P9 = lireRegistreS16bits_LE(0x9E);

  calib.dig_H1 = lireRegistre8bits(0xA1);
  calib.dig_H2 = lireRegistreS16bits_LE(0xE1);
  calib.dig_H3 = lireRegistre8bits(0xE3);
  
  // La lecture pour H4, H5, H6 est bizzare, voir datasheet
  byte e4 = lireRegistre8bits(0xE4);
  byte e5 = lireRegistre8bits(0xE5);
  byte e6 = lireRegistre8bits(0xE6);

  calib.dig_H4 = (e4 << 4) | (e5 & 0x0F);
  calib.dig_H5 = (e5 >> 4) | (e6 << 4);
  calib.dig_H6 = (int8_t)lireRegistre8bits(0xE7);
}