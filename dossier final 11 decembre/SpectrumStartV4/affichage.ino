// ===== Rôle Affichage (Bande de fréquences + 7 barres sur LCD 16x2) =====
#include <LiquidCrystal.h>

const byte rs = 2, en = 3, d4 = 4, d5 = 5, d6 = 6, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// 8 caractères personnalisés : barres de 1 à 8 pixels de haut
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
  // 1. Ligne du haut : bande de fréquences de l'octave dominante
  lcd.setCursor(0, 0);
  if (hauteurs[octaveForte] == 0 || dureeTrame == 0) {
    lcd.print("Silence         ");
  } else {
    float fe = 256.0 * 1000000.0 / dureeTrame;
    float deltaF = fe / 256.0;
    int fMin = (int)(((1 << (octaveForte - 1)) - 0.5) * deltaF);
    int fMax = (int)(((1 << octaveForte) - 0.5) * deltaF);

    lcd.print("O");
    lcd.print(octaveForte);
    lcd.print(":");
    lcd.print(fMin);
    lcd.print("-");
    lcd.print(fMax);
    lcd.print("Hz    ");
  }

  // 2. Ligne du bas : une barre par octave (colonnes 1, 3, 5, 7, 9, 11, 13)
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    byte h = constrain(hauteurs[k], 0, 8);
    lcd.setCursor(2 * k - 1, 1);
    if (h == 0) {
      lcd.print(' ');
    } else {
      lcd.write((byte)(h - 1));
    }
  }

  delay(80);
}

// TEST 3 : escalier de 1 à 8 pour tester les 8 caractères personnalisés
void testerAffichage() {
  octaveForte = 4;
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    hauteurs[k] = k + 1; // hauteurs de 2 à 8
  }
}
git add .
git commit -m
git push
