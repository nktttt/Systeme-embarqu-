// ===== Rôle Acquisition =====
const byte micPin = A1;
const int ECHELLE = 8; // facteur d'échelle pour la précision de la FHT
int micMoy;
unsigned long dureeTrame; // durée des 256 conversions en microsecondes

void initAcquisition() {
  analogReference(EXTERNAL);
  analogRead(micPin); // première conversion jetée
}

void acquerir() {
  long somme = 0;

  unsigned long debut = micros();
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] = analogRead(micPin);
    somme += fht_input[i];
  }
  dureeTrame = micros() - debut;

  micMoy = somme / FHT_SAMPLES_N;
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] = (fht_input[i] - micMoy) * ECHELLE;
  }
}

// TEST 5 : mesure de la fréquence d'échantillonnage et de la résolution fréquentielle
void testerFrequence() {
  float fe = (float)FHT_SAMPLES_N * 1000000.0 / dureeTrame; // en Hz
  float df = fe / FHT_SAMPLES_N;                            // écart entre deux raies en Hz

  Serial.print("Duree trame : ");
  Serial.print(dureeTrame);
  Serial.print(" us | fe = ");
  Serial.print(fe, 1);
  Serial.print(" Hz | df = ");
  Serial.print(df, 2);
  Serial.println(" Hz");
  delay(500);
}
git add .
git commit -m
git push
