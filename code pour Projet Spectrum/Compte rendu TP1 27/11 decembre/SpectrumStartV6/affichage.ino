// ===== Rôle Affichage =====
// Entrées : hauteurs[], niveauGlobal, octaveForte, frequenceEch. Sortie : LCD1602.

LiquidCrystal lcd(2, 3, 4, 5, 6, 7); // RS, E, DB4, DB5, DB6, DB7

void initAffichage() {
  lcd.begin(16, 2);

  // 8 caractères personnalisés : le caractère n a (n + 1) lignes allumées, en partant du bas
  for (byte n = 0; n < 8; n++) {
    byte motif[8];
    for (byte ligne = 0; ligne < 8; ligne++) {
      motif[ligne] = (ligne >= 7 - n) ? 0b11111 : 0;
    }
    lcd.createChar(n, motif);
  }
  lcd.clear(); // obligatoire après createChar()
}

void afficherCalibration() {
  lcd.clear();
  lcd.print("Silence svp...");
}

void finCalibration() {
  lcd.clear();
}

void dessinerBarre(byte colonne, byte hauteur) {
  lcd.setCursor(colonne, 1);
  if (hauteur == 0) lcd.write(' ');
  else lcd.write((byte)(hauteur - 1));
}

void afficher() {
  // Barres : octaves 1 à 7 en colonnes 0, 2, 4 ... 12 ; volume en colonne 15
  bool silence = (niveauGlobal == 0);
  for (byte k = 0; k < NB_OCTAVES; k++) {
    dessinerBarre(2 * k, hauteurs[k]);
    if (hauteurs[k] > 0) silence = false;
  }
  dessinerBarre(15, niveauGlobal);

  // Texte, rafraîchi 5 fois par seconde pour rester lisible
  static unsigned long dernierTexte = 0;
  if (millis() - dernierTexte < 200) return;
  dernierTexte = millis();

  char texte[17];
  if (silence) {
    strcpy(texte, "silence");
  } else {
    // octave k : de 2^(k-1) à 2^k raies, une raie = fe / 256
    unsigned int f1 = (unsigned long)(1 << (octaveForte - 1)) * frequenceEch / FHT_SAMPLES_N;
    unsigned int f2 = (unsigned long)(1 << octaveForte) * frequenceEch / FHT_SAMPLES_N;
    snprintf(texte, sizeof(texte), "%u-%u Hz", f1, f2);
  }

  lcd.setCursor(0, 0);
  lcd.print(texte);
  for (byte i = strlen(texte); i < 15; i++) lcd.write(' ');
  lcd.setCursor(15, 0);
  lcd.write('V');
}

// TEST 3 : valeurs fictives, une vague qui se déplace
void testerAffichage() {
  static byte pas = 0;
  for (byte k = 0; k < NB_OCTAVES; k++) hauteurs[k] = (pas + k) % 9;
  niveauGlobal = pas % 9;
  octaveForte = pas % NB_OCTAVES + 1;
  frequenceEch = 19200;
  pas++;
  delay(500);
}
