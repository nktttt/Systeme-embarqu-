/*
  SpectrumStart : visualiseur de spectre, version de départ du TP7.1 (projet Spectrum), à compléter en équipe
  Licence CC BY-SA 4.0.
  But de cette première étape : afficher le niveau du son capté par le micro dans l'octave la plus
  forte (la bande de fréquences, de 1 à 7, où il est le plus fort), et le rang de cette octave.
  Un rôle par onglet (l'IDE assemble les onglets : celui-ci d'abord, puis les autres par ordre alphabétique) :
  - acquisition.ino : rôle Acquisition : micro, 256 conversions, centrage ;
  - traitement.ino : rôle Traitement : spectre par octave (fourni), octave la plus forte et son
  niveau ;
  - affichage.ino : rôle Affichage : afficheur LCD1602, texte.
  Cet onglet (rôle Intégrateur, tournant) : contrat entre les rôles, setup() et loop() ; il est
  complet, ne le modifier qu'en équipe.
  Règle : une variable partagée entre deux onglets se déclare ici ; une variable d'un seul rôle
  se déclare en haut de son onglet.
  Les parties à écrire sont marquées "À compléter" ; le croquis compile dès le départ, chaque rôle
  peut téléverser et tester sa partie seul (TEST ci-dessous).
  Montage :
  - micro MAX9814 : OUT sur A1, VDD sur 3V3, GAIN à la masse (50 dB) ;
  - AREF relié au 3V3 : référence EXTERNAL (voir acquisition.ino) ;
  - afficheur LCD1602 : RS = 2, E = 3, DB4 = 4, DB5 = 5, DB6 = 6, DB7 = 7.

*/
// ===== Onglet principal : SpectrumStartV3.ino =====
#define LOG_OUT 1
#define OCTAVE 1
#define FHT_N 256
#include <AvrFHT.h>
#include <fht_window.h>
#include <fht_reorder.h>
#include <fht_mag_octave.h>

#define TEST 0   // 0 = LCD normal, 1 = traceur micro, 2 = octaves, 3 = test LCD, 5 = mesure fe


const byte NB_OCTAVES = 7;

// Variables partagées (contrat d'équipe)
byte octaveForte;
byte niveauOctave;
byte hauteurs[NB_OCTAVES + 1]; // indices 1 à 7, valeurs de 0 à 8
int amplitudeCC;               // amplitude crête à crête (en pas CAN)
float valeurEfficace;          // valeur efficace RMS (en pas CAN)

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
