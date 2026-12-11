// ===== Rôle Acquisition =====

const byte micPin = A1;
const byte ECHELLE = 8;
int micMoy;
unsigned long dureeTrame;

void initAcquisition() {
  analogReference(EXTERNAL);

  // Augmente fe en passant le diviseur d'horloge du CAN de 128 à 64 (fe ~ 17,8 kHz)
  // Pour un diviseur à 32 (fe ~ 35,6 kHz), remplacer 0b00000110 par 0b00000101
  ADCSRA = (ADCSRA & 0b11111000) | 0b00000110;

  analogRead(micPin); // première conversion jetée
}

void acquerir() {
  long somme = 0;
  int valMin = 1023;
  int valMax = 0;

  unsigned long debut = micros();

  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    int val = analogRead(micPin);
    fht_input[i] = val;
    somme += val;
    if (val < valMin) valMin = val;
    if (val > valMax) valMax = val;
  }

  dureeTrame = micros() - debut;
  micMoy = somme / FHT_SAMPLES_N;
  amplitudeCC = valMax - valMin;

  long sommeCarres = 0;
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    int centre = fht_input[i] - micMoy;
    sommeCarres += (long)centre * centre;
    fht_input[i] = centre * ECHELLE;
  }
  valeurEfficace = sqrt((float)sommeCarres / FHT_SAMPLES_N);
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

  Serial.println("\n===== MESURE FREQUENCE & AMPLITUDE =====");
  Serial.print("Duree trame : "); Serial.print(dureeTrame); Serial.println(" us");
  Serial.print("Frequence fe : "); Serial.print(fe); Serial.println(" Hz");
  Serial.print("Resolution deltaF : "); Serial.print(deltaF); Serial.println(" Hz");
  Serial.print("Amplitude crete-a-crete : "); Serial.print(amplitudeCC); Serial.println(" pas");
  Serial.print("Valeur efficace (RMS) : "); Serial.print(valeurEfficace, 1); Serial.println(" pas");

  Serial.println("\n===== BANDES DES OCTAVES =====");
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    float fMin = ((1 << (k - 1)) - 0.5) * deltaF;
    float fMax = ((1 << k) - 0.5) * deltaF;

    Serial.print("Octave "); Serial.print(k);
    Serial.print(" : "); Serial.print(fMin, 1);
    Serial.print(" Hz - "); Serial.print(fMax, 1);
    Serial.println(" Hz");
  }
  Serial.println("========================================");
  delay(500);
}
git add .
git commit -m
git push
