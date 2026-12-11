
// ===== Rôle Acquisition =====

const byte micPin = A1;
const byte ECHELLE = 1;
int micMoy;
unsigned long dureeTrame;

void initAcquisition() {
  analogReference(EXTERNAL);
  analogRead(micPin);
}

void acquerir() {

  long somme = 0;

  // Début du chronométrage
  unsigned long debut = micros();

  // Acquisition des 256 conversions
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] = analogRead(micPin);
    somme += fht_input[i];
  }

  // Durée totale des conversions
  dureeTrame = micros() - debut;

  // Calcul de la moyenne
  micMoy = somme / FHT_SAMPLES_N;

  // Suppression de la composante continue
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] -= micMoy;
  }
}

void testerAcquisition() {
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    Serial.print("micro:");
    Serial.println(fht_input[i] / ECHELLE);
  }
}

void testerFrequence() {
  if (dureeTrame == 0) return;

  float fe = 256.0 * 1000000.0 / dureeTrame;
  float deltaF = fe / 256.0;

  Serial.println("\n===== MESURE FREQUENCE =====");
  Serial.print("Duree trame : ");
  Serial.print(dureeTrame);
  Serial.println(" us");

  Serial.print("Frequence fe : ");
  Serial.print(fe);
  Serial.println(" Hz");

  Serial.print("Resolution deltaF : ");
  Serial.print(deltaF);
  Serial.println(" Hz");

  Serial.println("\n===== BANDES DES OCTAVES =====");
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    float fMin = ((1 << (k - 1)) - 0.5) * deltaF;
    float fMax = ((1 << k) - 0.5) * deltaF;

    Serial.print("Octave ");
    Serial.print(k);
    Serial.print(" : ");
    Serial.print(fMin, 1);
    Serial.print(" Hz - ");
    Serial.print(fMax, 1);
    Serial.println(" Hz");
  }
  Serial.println("=============================");
  delay(500);
}
git add .
git commit -m
git push
