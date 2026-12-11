/*
  SpectrumStart : visualiseur de spectre en vumètre (TP7.2, projet Spectrum)
  Licence CC BY-SA 4.0.
  Écran LCD1602 :
    ligne 0 : bande de fréquences de l'octave la plus forte, "V" = volume global
    ligne 1 : 7 barres d'octaves (graves -> aigus) + 1 barre de volume global (colonne 15)
  Montage :
  - micro MAX9814 : OUT sur A1, VDD sur 3V3, GAIN à la masse (50 dB) ;
  - AREF relié au 3V3 : référence EXTERNAL ;
  - afficheur LCD1602 : RS = 2, E = 3, DB4 = 4, DB5 = 5, DB6 = 6, DB7 = 7 ;
  - potentiomètre (option) : extrémités sur 3V3 et GND, curseur sur A0.

  Au démarrage : NE PAS PARLER pendant environ 3 s (mesure du bruit de fond).
*/

#define FHT_SAMPLES_N 256 // nombre d'échantillons, lu par AvrFHT (avant les #include)
#define OCT_NORM 1        // énergie de chaque octave divisée par son nombre de raies

#include <AvrFHT.h>
#include <fht_window.h>
#include <fht_reorder.h>
#include <fht_mag_octave.h>
#include <LiquidCrystal.h>

// 0 : normal | 1 : Acquisition | 2 : Traitement | 3 : Affichage | 4 : Traitement (traceur)
// Remettre TEST à 0 avant chaque commit.
#define TEST 0

// Contrat entre les rôles
const byte NB_OCTAVES = 7; // octaves 1 à 7 (l'octave 0, continue, est ignorée)
byte hauteurs[NB_OCTAVES]; // hauteur de chaque barre (0 à 8), indice 0 = octave 1
byte niveauGlobal;         // hauteur de la barre de volume (0 à 8)
byte octaveForte = 1;      // rang de l'octave de plus haut niveau (1 à 7)
byte niveauOctave;         // niveau de cette octave (0 à 255)
unsigned int frequenceEch; // fréquence d'échantillonnage mesurée (Hz)
unsigned int amplitudeCC;  // amplitude crête à crête (pas du CAN)
float valeurEfficace;      // valeur efficace (pas du CAN)

void setup() {
  Serial.begin(115200);
  initAcquisition();
  initAffichage();
  calibrerSilence();
}

void loop() {
#if TEST == 1
  acquerir();
  testerAcquisition();
#elif TEST == 2
  acquerir();
  analyser();
  testerTraitement();
#elif TEST == 4
  acquerir();
  analyser();
  testerTraitementTraceur();
#elif TEST == 3
  testerAffichage();
  afficher();
#else
  acquerir();
  analyser();
  afficher();
#endif
}
