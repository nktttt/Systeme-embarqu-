/*
  SpectrumStart : visualiseur de spectre, TP7.2 (projet Spectrum).
  Licence CC BY-SA 4.0.

  TP7.2 : une barre par octave, seuil de silence, sensibilité au potentiomètre,
  bande de fréquences de l'octave la plus forte, fe plus élevée, Vpp et valeur efficace.

  Un rôle par onglet (l'IDE assemble : celui-ci d'abord, puis les autres par ordre alphabétique) :
  - acquisition.ino : micro, 256 conversions, centrage, diviseur du CAN, fe, Vpp, RMS ;
  - affichage.ino   : LCD1602, 7 barres (8 caractères personnalisés), bande de fréquences ;
  - traitement.ino  : spectre, hauteurs des barres, seuil de silence, sensibilité (A0).

  Montage :
  - micro MAX9814 : OUT sur A1, VDD sur 3V3, GAIN à la masse (50 dB) ;
  - AREF relié au 3V3 (téléverser d'abord, relier AREF ensuite) ;
  - potentiomètre : extrémités sur 3V3 et GND (PAS le 5 V : la référence est 3,3 V), curseur sur A0 ;
  - afficheur LCD1602 : voir affichage.ino.
*/

#define FHT_SAMPLES_N 256
#define OCT_NORM 1
#include <AvrFHT.h>
#include <fht_window.h>
#include <fht_reorder.h>
#include <fht_mag_octave.h>

// 0 : normal ; 1 : signal micro ; 2 : niveaux des octaves ; 3 : affichage fictif (sans micro) ;
// 4 : traceur du niveau ; 5 : fréquence d'échantillonnage et bandes ; 6 : Vpp et RMS ;
// 7 : bruit et seuil de silence.   DOIT être à 0 avant de commiter.
#define TEST 0

// ---- Contrat entre les rôles (TP7.2) ----
// Acquisition : fht_input[], dureeTrame, fe, vpp, rms
// Traitement  : octaveForte, niveauOctave, silence, hauteurs[], fMinHz, fMaxHz
// Affichage   : lit tout cela
const byte NB_OCTAVES = 7;
byte octaveForte;                 // 1 à 7
byte niveauOctave;                // 0 à 255
bool silence;                     // true si le niveau est sous le seuil de silence
byte hauteurs[NB_OCTAVES];        // hauteur de la barre de l'octave k+1 : 0 à 8 (case 0 = octave 1)
int fMinHz, fMaxHz;               // bande de l'octave la plus forte, en Hz
unsigned long dureeTrame;         // durée des 256 conversions (µs)
float fe;                         // fréquence d'échantillonnage mesurée (Hz)
int vpp;                          // amplitude crête à crête (pas du CAN)
float rms;                        // valeur efficace (pas du CAN)

void setup() {
  Serial.begin(115200);
  initAffichage();      // LCD en premier
  initAcquisition();
#if TEST == 0 || TEST == 7
  calibrerSilence();    // mesure du bruit : rester silencieux ~2 s au démarrage
#endif
}

void loop() {
#if TEST == 3
  testerAffichage();
  afficher();
#else
  acquerir();
  #if TEST == 1
    testerAcquisition();
  #elif TEST == 5
    testerFrequence();
  #elif TEST == 6
    testerSignal();
  #else
    analyser();
    #if TEST == 2
      testerTraitement();
    #elif TEST == 4
      testerTraitementTraceur();
    #elif TEST == 7
      testerBruit();
    #else
      afficher();
    #endif
  #endif
#endif
}
git add .
git commit -m
git push
