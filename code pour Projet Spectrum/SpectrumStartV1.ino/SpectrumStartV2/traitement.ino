// ===== Rôle Traitement =====

void __attribute__((noinline)) calculerSpectre() {
  fht_window();
  fht_reorder();
  fht_transform();
  fht_mag_octave();
  asm volatile ("" ::: "r11", "memory");
}

// Recherche de l'octave dominante
void analyser() {
  calculerSpectre();

  octaveForte = 1;
  for (byte k = 2; k <= NB_OCTAVES; k++) {
    if (fht_oct_out[k] > fht_oct_out[octaveForte]) {
      octaveForte = k;
    }
  }

  niveauOctave = fht_oct_out[octaveForte];
}

// TEST 2 : affichage des niveaux des sept octaves
void testerTraitement() {
  static bool bandesAffichees = false;

  // Affichage des bandes une seule fois
  if (!bandesAffichees && dureeTrame > 0) {
    float fe = 256.0 * 1000000.0 / dureeTrame;
    float deltaF = fe / 256.0;

    Serial.println("\n===== BANDES OCTAVES =====");
    for (byte k = 1; k <= NB_OCTAVES; k++) {
      float fMin = ((1 << (k - 1)) - 0.5) * deltaF;
      float fMax = ((1 << k) - 0.5) * deltaF;

      Serial.print("Octave ");
      Serial.print(k);
      Serial.print(" : ");
      Serial.print(fMin, 1);
      Serial.print(" - ");
      Serial.print(fMax, 1);
      Serial.println(" Hz");
    }
    Serial.println("==========================");
    bandesAffichees = true;
  }

  // Niveaux mesurés
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    Serial.print(fht_oct_out[k]);
    Serial.print(' ');
  }

  Serial.print(" -> octave ");
  Serial.print(octaveForte);
  Serial.print(", niveau ");
  Serial.println(niveauOctave);
  delay(150);
}

// TEST 4 : traceur série
void testerTraitementTraceur() {
  Serial.print("niveau:");
  Serial.println(niveauOctave);
}
git add .
git commit -m
git push
