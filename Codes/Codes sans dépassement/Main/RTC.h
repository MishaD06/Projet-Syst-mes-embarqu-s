#ifndef RTC     // Si RTC n’est pas encore défini
#define RTC       // On le définit
#define DS1307_ADDRESS 0x68  // Adresse I2C du module RTC (Grove RTC v1.2)

void setRTC(byte sec, byte min, byte hour, byte dow, byte date, byte month, byte year);
void readRTC(byte *sec, byte *min, byte *hour, byte *dow, byte *date, byte *month, byte *year);

#endif
