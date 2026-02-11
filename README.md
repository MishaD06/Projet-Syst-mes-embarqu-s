# Projet Systèmes Embarqués - Station Météo

## 📋 Description

Station météo embarquée basée sur Arduino capable de collecter, enregistrer et gérer des données environnementales via différents capteurs (température, humidité, pression, luminosité, GPS).

## 🎯 Fonctionnalités

### Mesures et Capteurs
- **Capteur BME280** : Température, humidité et pression atmosphérique
- **Capteur de luminosité** : Mesure de l'intensité lumineuse ambiante
- **Module GPS** : Géolocalisation (latitude/longitude)
- **Module RTC (DS1307)** : Horodatage précis des mesures

### Modes de Fonctionnement
Le système fonctionne selon 4 modes :
- **STANDARD** : Acquisition normale des données
- **CONFIG** : Configuration des paramètres
- **MAINTENANCE** : Mode maintenance pour diagnostics
- **ECO** : Mode économie d'énergie

### Stockage des Données
- Enregistrement sur carte SD
- Rotation automatique des fichiers par date (format `YYMMDD_X.LOG`)
- Gestion de la taille maximale des fichiers

### Interface Utilisateur
- LED RGB pour indication d'état et codes d'erreur
- Boutons de contrôle (vert et rouge) avec anti-rebond
- Détection d'appui long pour changement de mode

## 📁 Structure du Projet

```
Projet-Syst-mes-embarqu-s/
├── Codes/
│   ├── Codes sans dépassement/
│   │   └── Main/
│   │       ├── Main.ino           # Programme principal
│   │       ├── BME280.h/.cpp      # Gestion capteur BME280
│   │       ├── LED.h/.cpp         # Contrôle LED RGB
│   │       ├── RTC.h/.cpp         # Module horloge temps réel
│   │       ├── GPS.h/.cpp         # Module GPS
│   │       ├── Lumiere.h/.cpp     # Capteur luminosité
│   │       ├── Bouton.h/.cpp      # Gestion des boutons
│   │       ├── Fonctions_SD.h     # Gestion carte SD
│   │       └── config.h           # Configurations système
│   └── Codes avec dépassement RAM/
├── Livrable1/
└── Livrable4/
```

## 🔧 Configuration Matérielle

### Composants Requis
- **Microcontrôleur** : Arduino (compatible)
- **Capteur environnemental** : BME280 (I2C, adresse 0x77)
- **Module RTC** : DS1307 (I2C, adresse 0x68)
- **Module GPS** : Compatible NMEA
- **LED RGB** : P9813 (Clock pin 8, Data pin 9)
- **Capteur de luminosité** : Analogique (pin A0)
- **Carte SD** : Module SD (CS pin 4)
- **Boutons** : 2 boutons poussoirs (configurables)

### Connexions I2C
- **SDA** : Pin dédié I2C
- **SCL** : Pin dédié I2C
- Capteurs : BME280, DS1307

### Pins Utilisés
```
LED RGB Clock:     Pin 8
LED RGB Data:      Pin 9
Capteur Lumière:   Pin A0
SD Card CS:        Pin 4
```

## 🚀 Installation

### Prérequis
1. IDE Arduino installé
2. Bibliothèques nécessaires :
   - `Wire.h` (I2C)
   - `SD.h` (Carte SD)

### Compilation et Téléversement
1. Cloner le dépôt :
```bash
git clone https://github.com/MishaD06/Projet-Syst-mes-embarqu-s.git
```

2. Ouvrir `Main/Main.ino` dans l'IDE Arduino

3. Vérifier la configuration dans `config.h` :
```c
#define HOLD_TIME_MS      5000UL  // Durée appui long
#define CONFIG_IDLE_MS    10000UL // Timeout config
#define TIME_BEF_MEASURE  2000UL  // Intervalle mesures
#define TAILLE_MAX        2000    // Taille max fichier
```

4. Téléverser vers l'Arduino

## 📊 Structure des Données

Les mesures sont enregistrées avec la structure suivante :
```c
struct Mesures {
  int16_t temperature;    // Centièmes de °C (ex: 2534 = 25.34°C)
  int16_t pression;       // 0.1 hPa (ex: 10132 = 1013.2 hPa)
  uint16_t humidite;      // 0.1 % (ex: 523 = 52.3 %)
  uint16_t luminosite;    // Valeur brute du capteur
  int16_t latInt;         // Latitude partie entière
  int32_t latDec;         // Latitude décimale × 100000
  int16_t lonInt;         // Longitude partie entière
  int32_t lonDec;         // Longitude décimale × 100000
  uint8_t Heure, Minutes, Secondes;
  uint8_t Jour, Mois, Annee;
};
```

## 🔴 Codes d'Erreur

Le système gère les erreurs suivantes :
- `ERR_NONE` : Aucune erreur
- `ERR_RTC` : Problème module RTC
- `ERR_GPS_ACCESS` : Accès GPS impossible
- `ERR_SENSOR_ACCESS` : Accès capteur impossible
- `ERR_SENSOR_INCOHERENT` : Données capteur incohérentes
- `ERR_SD_FULL` : Carte SD pleine
- `ERR_SD_RW` : Erreur lecture/écriture SD

## 🎨 Indications LED

La LED RGB indique l'état du système :
- Mode standard : clignotement spécifique
- Erreurs : codes couleur selon le type d'erreur
- Configuration : indication visuelle du mode

## 🔍 Utilisation

1. **Démarrage** : Le système démarre en mode STANDARD
2. **Acquisition** : Les mesures sont prises selon l'intervalle configuré
3. **Stockage** : Les données sont enregistrées sur la carte SD
4. **Changement de mode** : Appui long sur les boutons
5. **Configuration** : Mode CONFIG pour ajuster les paramètres

## 📝 Format des Fichiers LOG

Les fichiers sont nommés selon le format `YYMMDD_X.LOG` où :
- `YY` : Année sur 2 chiffres
- `MM` : Mois
- `DD` : Jour
- `X` : Numéro de rotation (incrémenté si taille max atteinte)

## ⚠️ Notes Importantes

- Deux versions du code sont disponibles :
  - **Sans dépassement RAM** : Version optimisée
  - **Avec dépassement RAM** : Version de référence
- Vérifier la disponibilité de la carte SD au démarrage
- Synchronisation GPS nécessaire pour horodatage précis
- Le module RTC sert de backup si GPS indisponible

## 🛠️ Maintenance

- Vérifier régulièrement l'espace disponible sur la carte SD
- Calibration périodique des capteurs recommandée
- Nettoyer les fichiers LOG anciens si nécessaire

---

Pour plus d'informations sur le code, consultez les fichiers individuels dans le dossier `Codes/`.