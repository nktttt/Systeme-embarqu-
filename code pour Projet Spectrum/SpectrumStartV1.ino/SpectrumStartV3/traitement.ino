// ===== Rôle Traitement (TP7.2) =====
// Entrées : fht_input[], fe. Sorties : octaveForte, niveauOctave, silence, hauteurs[], fMinHz, fMaxHz.
// Unités de fht_oct_out : 16 log2(amplitude), soit 16 unités = 6 dB.

const byte pinSensibilite = A0;       // potentiomètre (extrémités 3V3 et GND)

byte seuilSilence = 60;               // remplacé par la mesure de calibrerSilence()
const byte NB_TRAMES_BRUIT = 30;      // trames mesurées au démarrage
const byte MARGE_BRUIT = 6;           // marge au-dessus du bruit max (6 unités ~ 2 dB)

// Plage de niveau (au-dessus du seuil) qui correspond à une barre pleine :
// petite plage = sensible, grande plage = peu sensible.
const int PLAGE_SENSIBLE = 24;        // potentiomètre à fond d'un côté
const int PLAGE_PEU_SENS = 160;       // à fond de l'autre

void __attribute__((noinline)) calculerSpectre() {
  fht_window();
  fht_reorder();
  fht_transform();
  fht_mag_octave();
  asm volatile ("" ::: "r11", "memory");
}

// Mesure du bruit en silence au démarrage -> seuil de silence
void calibrerSilence() {
  afficherMessage("Silence svp...", "calibrage");
  byte pire = 0;
  for (byte m = 0; m < NB_TRAMES_BRUIT; m++) {
    acquerir();
    calculerSpectre();
    if (m < 3) continue;              // on jette les premières trames (stabilisation du micro)
    for (byte k = 1; k <= NB_OCTAVES; k++) {
      if (fht_oct_out[k] > pire) pire = fht_oct_out[k];
    }
  }
  seuilSilence = (pire + MARGE_BRUIT > 250) ? 250 : pire + MARGE_BRUIT;
  Serial.print("Bruit max : "); Serial.print(pire);
  Serial.print(" -> seuil de silence : "); Serial.println(seuilSilence);
  afficherMessage("Seuil mesure :", "");
  delay(800);
  afficherMessage("", "");
}

// Plage de niveau pour une barre pleine, selon le potentiomètre sur A0
int lirePlage() {
  analogRead(pinSensibilite);         // jette la 1re conversion après changement de voie
  int v = analogRead(pinSensibilite);
  return map(v, 0, 1023, PLAGE_PEU_SENS, PLAGE_SENSIBLE);
}

void analyser() {
  calculerSpectre();

  // Octave la plus forte
  octaveForte = 1;
  for (byte k = 2; k <= NB_OCTAVES; k++) {
    if (fht_oct_out[k] > fht_oct_out[octaveForte]) octaveForte = k;
  }
  niveauOctave = fht_oct_out[octaveForte];
  silence = (niveauOctave <= seuilSilence);

  // Hauteur de chaque barre (0 à 8)
  int plage = lirePlage();
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    int n = fht_oct_out[k];
    int h = 0;
    if (!silence && n > seuilSilence) {
      // arrondi par excès : dès qu'on dépasse le seuil, la barre fait au moins 1
      h = ((long)(n - seuilSilence) * 8 + plage - 1) / plage;
      if (h > 8) h = 8;
    }
    hauteurs[k - 1] = h;
  }

  // Bande de fréquences de l'octave la plus forte : raies [2^(k-1) ; 2^k[, résolution fe/256
  float deltaF = fe / FHT_SAMPLES_N;
  fMinHz = (int)(((1 << (octaveForte - 1)) - 0.5) * deltaF);
  fMaxHz = (int)(((1 << octaveForte) - 0.5) * deltaF);
}

// TEST 2
void testerTraitement() {
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    Serial.print(fht_oct_out[k]); Serial.print(' ');
  }
  Serial.print("-> octave "); Serial.print(octaveForte);
  Serial.print(" ("); Serial.print(fMinHz); Serial.print('-'); Serial.print(fMaxHz); Serial.print(" Hz)");
  Serial.print(", niveau "); Serial.print(niveauOctave);
  Serial.print(silence ? " [silence]" : "");
  Serial.print(" | barres : ");
  for (byte i = 0; i < NB_OCTAVES; i++) { Serial.print(hauteurs[i]); Serial.print(' '); }
  Serial.println();
  delay(150);
}

// TEST 4 : traceur série
void testerTraitementTraceur() {
  Serial.print("niveau:"); Serial.print(niveauOctave);
  Serial.print(",seuil:"); Serial.println(seuilSilence);
}

// TEST 7 : niveaux et seuil de silence au traceur série
void testerBruit() {
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    Serial.print("oct"); Serial.print(k); Serial.print(':'); Serial.print(fht_oct_out[k]); Serial.print(',');
  }
  Serial.print("seuil:"); Serial.println(seuilSilence);
}
git add .
git commit -m
git push
