#ifndef FONCTIONS_SD_H
#define FONCTIONS_SD_H

#include <Arduino.h>
#include <SD.h>
#include "config.h"

// === CONFIG ===
#define CS_PIN 4       // Chip Select du module SD
#define TAILLE_MAX 20000UL  // Taille max avant rotation (exemple : 100 ko)

// === VARIABLES GLOBALES ===
extern File fichier;             // fichier SD courant (géré globalement)
extern char fichierCourant[13];  // Nom de type "YYMMDD_0.LOG"

// === FONCTIONS ===
bool initSD();
bool ecrireFichier(const char* ligne);
bool verifieTailleEtRotation();
void genereNomFichierRTC(char* nomFichier);
void fermerFichier();

#endif
