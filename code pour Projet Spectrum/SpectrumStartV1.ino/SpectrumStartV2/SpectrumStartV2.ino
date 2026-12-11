// ===== Onglet principal : SpectrumStartV2.ino =====
#define LOG_OUT 1
#define OCTAVE 1
#define FHT_N 256
#include <AvrFHT.h>
#include <fht_window.h>
#include <fht_reorder.h>
#include <fht_mag_octave.h>

#define TEST 0   // DOIT être à 0 pour afficher sur l'écran LCD

const byte NB_OCTAVES = 7;
byte octaveForte;
byte niveauOctave;

void setup() {
  Serial.begin(115200);
  initAffichage();    // initialise l'écran LCD en premier
  initAcquisition();
}

void loop() {
  acquerir();

  #if TEST == 1
    testerAcquisition();
  #elif TEST == 5
    testerFrequence();
  #else
    analyser();
    #if TEST == 2
      testerTraitement();
    #elif TEST == 4
      testerTraitementTraceur();
    #else
      #if TEST == 3
        testerAffichage();
      #endif
      afficher();
    #endif
  #endif
}
git add .
git commit -m
git push
