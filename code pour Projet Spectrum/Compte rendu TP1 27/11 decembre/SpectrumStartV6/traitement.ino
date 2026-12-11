// ===== Rôle Traitement =====
// Entrée : fht_input[0..255] (signal centré).
// Sorties : hauteurs[], niveauGlobal, octaveForte, niveauOctave.

// ----- Réglages -----
#define AVEC_POT 0              // mettre 1 quand le potentiomètre est câblé sur A0
const byte potPin = A0;
const int PLAGE_FIXE = 64;      // niveau pour une barre pleine (16 unités = 6 dB)
const byte MARGE = 8;           // marge au-dessus du bruit de fond (8 unités = 3 dB)
const byte DESCENTE_MS = 45;    // vitesse de retombée des barres (ms par cran)

byte seuils[NB_OCTAVES];        // bruit de fond de chaque octave
float bruitDb;                  // bruit de fond global (dB)

// Fourni, à ne pas modifier.
// Spectre (boîte noire) : fenêtre, réordonnancement, transformée de Hartley, niveau par octave
// dans fht_oct_out[0..7], en 16 log2(amplitude) (16 unités = 6 dB). fht_mag_octave() modifie le
// registre r11 sans le sauver (défaut d'AvrFHT 1.1.1) ; la dernière ligne le signale au
// compilateur, qui sauve r11 à l'entrée de la fonction ; sans elle, la carte redémarre en boucle.
void __attribute__((noinline)) calculerSpectre() {
  fht_window();
  fht_reorder();
  fht_transform();
  fht_mag_octave();
  asm volatile ("" ::: "r11", "memory");
}

float niveauEnDb() {
  return 20.0 * log10(max(valeurEfficace, 1.0));
}

// Mesure du bruit en silence : on garde le maximum observé sur chaque octave
void calibrerSilence() {
  afficherCalibration();
  delay(2000); // le temps que le gain automatique du micro se stabilise

  for (byte k = 0; k < NB_OCTAVES; k++) seuils[k] = 0;
  bruitDb = 0;

  for (byte n = 0; n < 60; n++) {
    acquerir();
    calculerSpectre();
    for (byte k = 1; k <= NB_OCTAVES; k++) {
      if (fht_oct_out[k] > seuils[k - 1]) seuils[k - 1] = fht_oct_out[k];
    }
    if (niveauEnDb() > bruitDb) bruitDb = niveauEnDb();
    delay(10);
  }
  finCalibration();
}

// Convertit "ce qui dépasse le bruit" en hauteur de 0 à 8
byte hauteurBarre(int exces, int plage) {
  if (exces <= 0) return 0;
  long h = (exces * 8L + plage - 1) / plage;
  return h > 8 ? 8 : h;
}

// Montée immédiate, descente progressive (effet vumètre)
void lisser(byte &barre, byte cible, bool descendre) {
  if (cible >= barre) barre = cible;
  else if (descendre) barre--;
}

void analyser() {
  calculerSpectre(); // remplit fht_oct_out[1..7]

  // Sensibilité : potentiomètre à droite = plus sensible
  int plage = PLAGE_FIXE;
#if AVEC_POT
  plage = map(analogRead(potPin), 0, 1023, 112, 32);
#endif

  static unsigned long dernierCran = 0;
  bool descendre = millis() - dernierCran >= DESCENTE_MS;
  if (descendre) dernierCran = millis();

  // Une barre par octave
  octaveForte = 1;
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    int exces = (int)fht_oct_out[k] - seuils[k - 1] - MARGE;
    lisser(hauteurs[k - 1], hauteurBarre(exces, plage), descendre);
    if (fht_oct_out[k] > fht_oct_out[octaveForte]) octaveForte = k;
  }
  niveauOctave = fht_oct_out[octaveForte];

  // Barre de volume global (dB convertis dans la même unité que les octaves)
  int excesGlobal = (int)((niveauEnDb() - bruitDb) * 16.0 / 6.0) - MARGE;
  lisser(niveauGlobal, hauteurBarre(excesGlobal, plage), descendre);
}

// TEST 2 : niveaux des octaves 1 à 7, une ligne par trame (moniteur série)
void testerTraitement() {
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    Serial.print(fht_oct_out[k]);
    Serial.print(' ');
  }
  Serial.print("-> octave ");
  Serial.print(octaveForte);
  Serial.print(", niveau ");
  Serial.print(niveauOctave);
  Serial.print(", fe ");
  Serial.println(frequenceEch);
}

// TEST 4 : niveau au traceur série
void testerTraitementTraceur() {
  Serial.print("niveau:");
  Serial.println(niveauOctave);
}
