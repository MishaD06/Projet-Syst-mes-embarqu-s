#include "Fonctions_SD.h"
#include "RTC.h"

File fichier;
char fichierCourant[13];

// =====================================================
// Initialisation de la carte SD
// =====================================================
bool initSD() {
  Serial.println(F("[SD] Initialisation..."));
  if (!SD.begin(CS_PIN)) {
    Serial.println(F("[SD] Erreur : carte non détectée."));
    return false;
  }
  delay(100);
  Serial.println(F("[SD] Carte initialisée avec succès."));
  return true;
}

// =====================================================
// Génération d’un nom de fichier basé sur l’horloge RTC
// Format : YYMMDD_0.LOG
// =====================================================
void genereNomFichierRTC(char* nomFichier) {
  if (!nomFichier) return;

  byte sec, min, hour, dow, date, month, year;
  readRTC(&sec, &min, &hour, &dow, &date, &month, &year);

  snprintf(nomFichier, 13, "%02d%02d%02d_0.LOG", year, month, date);
  nomFichier[12] = '\0';

  Serial.print(F("[SD] Fichier courant : "));
  Serial.println(nomFichier);
}

// =====================================================
// Vérifie la taille du fichier courant et crée une nouvelle
// version si TAILLE_MAX est dépassée.
// =====================================================
bool verifieTailleEtRotation() {
  if (!SD.exists(fichierCourant)) return false;

  File f = SD.open(fichierCourant, FILE_READ);
  if (!f) return false;
  unsigned long taille = f.size();
  f.close();

  if (taille < TAILLE_MAX) return false; // ok

  // Taille dépassée → créer nouveau fichier
  char base[10];
  int rev = 0;
  sscanf(fichierCourant, "%[^_]_%d.LOG", base, &rev);

  char nouveauNom[13];
  do {
    rev++;
    snprintf(nouveauNom, 13, "%s_%d.LOG", base, rev);
  } while (SD.exists(nouveauNom));

  Serial.print(F("[SD] Rotation fichier -> "));
  Serial.println(nouveauNom);

  fermerFichier();  // fermer ancien fichier
  strncpy(fichierCourant, nouveauNom, sizeof(fichierCourant));
  fichier = SD.open(fichierCourant, FILE_WRITE);
  return true;
}

// =====================================================
// Écriture d’une ligne dans le fichier ouvert
// =====================================================
bool ecrireFichier(const char* ligne) {
    if (!ligne) {
        Serial.println(F("[SD] Ligne nulle !"));
        return false;
    }

    // Debug : nom du fichier
    Serial.print(F("[SD] Tentative d'écriture dans : "));
    Serial.println(fichierCourant);

    // Ouvre le fichier en ajout (append)
    File fichier = SD.open(fichierCourant, FILE_WRITE);
    if (!fichier) {
        Serial.print(F("[SD] Échec ouverture fichier : "));
        Serial.println(fichierCourant);
        return false;
    }

    // Écriture + flush
    if (fichier.println(ligne)) {
        fichier.flush();  // garantit l'écriture immédiate
        Serial.println(F("[SD] Ligne écrite OK"));
    } else {
        Serial.println(F("[SD] Erreur d’écriture !"));
        fichier.close();
        return false;
    }

    // Fermeture immédiate
    fichier.close();
    return true;
}


// =====================================================
// Fermeture propre du fichier
// =====================================================
void fermerFichier() {
  if (fichier) {
    fichier.flush();
    fichier.close();
    Serial.println(F("[SD] Fichier fermé."));
  }
}
