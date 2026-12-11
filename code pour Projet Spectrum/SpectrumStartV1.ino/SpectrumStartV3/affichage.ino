// ===== Rôle Affichage (TP7.2) =====
// Entrées : hauteurs[0..6] (0 à 8), octaveForte, silence, fMinHz, fMaxHz.
//
// Disposition 16x2 :
//   ligne 0 : colonnes 0-6 = 7 barres (octaves 1 à 7), colonnes 8-15 = "Oct 5"
//   ligne 1 : bande de fréquences de l'octave la plus forte ("1100-2200 Hz") ou "silence"
#include <LiquidCrystal.h>

// Broches : adapter à TON câblage (le sujet donne RS=2, E=3, D4..D7 = 4..7)
const byte rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// 8 caractères personnalisés : barres de 1 à 8 pixels de haut (caractère i = hauteur i+1)
byte barres[8][8] = {
  {0,0,0,0,0,0,0,31},
  {0,0,0,0,0,0,31,31},
  {0,0,0,0,0,31,31,31},
  {0,0,0,0,31,31,31,31},
  {0,0,0,31,31,31,31,31},
  {0,0,31,31,31,31,31,31},
  {0,31,31,31,31,31,31,31},
  {31,31,31,31,31,31,31,31}
};

void initAffichage() {
  lcd.begin(16, 2);
  for (byte i = 0; i < 8; i++) lcd.createChar(i, barres[i]);
  lcd.clear();                         // obligatoire après createChar
}

// Écrit un texte sur 'largeur' colonnes, complété par des espaces (efface les anciens caractères)
void ecrireTexte(byte col, byte ligne, const char* txt, byte largeur) {
  lcd.setCursor(col, ligne);
  byte n = 0;
  while (txt[n] != '\0' && n < largeur) { lcd.write((uint8_t)txt[n]); n++; }
  while (n < largeur) { lcd.write(' '); n++; }
}

void afficherMessage(const char* l1, const char* l2) {
  ecrireTexte(0, 0, l1, 16);
  ecrireTexte(0, 1, l2, 16);
}

void afficher() {
  char buf[17];

  // Ligne 0 : une barre par octave
  lcd.setCursor(0, 0);
  for (byte i = 0; i < NB_OCTAVES; i++) {
    if (hauteurs[i] == 0) lcd.write(' ');
    else lcd.write((uint8_t)(hauteurs[i] - 1));   // caractère 0 = barre de 1 pixel, etc.
  }
  lcd.write(' ');

  if (silence) {
    ecrireTexte(8, 0, "", 8);
    ecrireTexte(0, 1, "silence", 16);
  } else {
    snprintf(buf, sizeof(buf), "Oct %d", octaveForte);
    ecrireTexte(8, 0, buf, 8);
    snprintf(buf, sizeof(buf), "%d-%d Hz", fMinHz, fMaxHz);
    ecrireTexte(0, 1, buf, 16);
  }
}

// TEST 3 : valeurs fictives (sans micro), une étape par demi-seconde
void testerAffichage() {
  static byte etape = 0;
  if (etape == 8) {                    // étape "silence"
    silence = true;
    for (byte i = 0; i < NB_OCTAVES; i++) hauteurs[i] = 0;
  } else {
    silence = false;
    for (byte i = 0; i < NB_OCTAVES; i++) hauteurs[i] = (i + etape) % 9;
    octaveForte = etape % NB_OCTAVES + 1;
    fMinHz = 35 * ((1 << (octaveForte - 1)) - 1) + 17;
    fMaxHz = 35 * ((1 << octaveForte) - 1) + 17;
  }
  etape = (etape + 1) % 9;
  delay(500);
}
git add .
git commit -m
git push
