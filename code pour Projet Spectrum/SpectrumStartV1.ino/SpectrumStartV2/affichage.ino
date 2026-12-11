// ===== Rôle Affichage (Niveau dB, Peak et mini-spectre 7 octaves) =====
#include <LiquidCrystal.h>

const byte rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Calibration de l'échelle en dB et des mini-barres
const int SEUIL_BRUIT = 60;  // bruit de fond au repos
const int NIVEAU_MAX  = 255; // saturation FHT
const int DB_MIN      = 40;  // niveau dB affiché dans le calme
const int DB_MAX      = 95;  // niveau dB affiché au maximum

int peakDb = DB_MIN;
unsigned long dernierResetPeak = 0;

// 8 caractères personnalisés : barres de 1 à 8 pixels de haut sur une seule ligne
byte barres[8][8] = {
  {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b11111}, // 1/8
  {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b11111, 0b11111}, // 2/8
  {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b11111, 0b11111, 0b11111}, // 3/8
  {0b00000, 0b00000, 0b00000, 0b00000, 0b11111, 0b11111, 0b11111, 0b11111}, // 4/8
  {0b00000, 0b00000, 0b00000, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111}, // 5/8
  {0b00000, 0b00000, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111}, // 6/8
  {0b00000, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111}, // 7/8
  {0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111}  // 8/8
};

void initAffichage() {
  lcd.begin(16, 2);
  for (byte i = 0; i < 8; i++) {
    lcd.createChar(i, barres[i]);
  }
  lcd.clear();
}

void afficher() {
  // 1. Conversion du niveau maximal de la trame en valeur dB estimée
  int nivBorne = constrain(niveauOctave, SEUIL_BRUIT, NIVEAU_MAX);
  int dbActuel = map(nivBorne, SEUIL_BRUIT, NIVEAU_MAX, DB_MIN, DB_MAX);

  // Mise à jour du Peak (remis à zéro toutes les 3 secondes)
  if (dbActuel > peakDb || millis() - dernierResetPeak > 3000) {
    peakDb = dbActuel;
    dernierResetPeak = millis();
  }

  // 2. Ligne du haut (colonnes 0 à 8) : "L 62dB S "
  lcd.setCursor(0, 0);
  lcd.print("L ");
  if (dbActuel < 10) lcd.print(' ');
  lcd.print(dbActuel);
  lcd.print("dB S ");

  // 3. Ligne du haut (colonnes 9 à 15) : les 7 mini-barres du spectre
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    int nivOct = constrain(fht_oct_out[k], SEUIL_BRUIT, NIVEAU_MAX);
    byte hauteur = map(nivOct, SEUIL_BRUIT, NIVEAU_MAX, 0, 8); // 0 à 8 pixels

    lcd.setCursor(8 + k, 0); // colonnes 9 à 15
    if (hauteur == 0) {
      lcd.print(' ');
    } else {
      lcd.write((byte)(hauteur - 1));
    }
  }

  // 4. Ligne du bas (colonnes 0 à 15) : "61dBA Peak 78dB"
  lcd.setCursor(0, 1);
  if (dbActuel < 10) lcd.print(' ');
  lcd.print(dbActuel);
  lcd.print("dBA Peak ");
  if (peakDb < 10) lcd.print(' ');
  lcd.print(peakDb);
  lcd.print("dB ");

  delay(80);
}

// TEST 3 : simulation pour tester l'écran sans son
void testerAffichage() {
  niveauOctave = 140;
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    fht_oct_out[k] = map(k, 1, NB_OCTAVES, SEUIL_BRUIT, NIVEAU_MAX);
  }
}
git add .
git commit -m
git push
