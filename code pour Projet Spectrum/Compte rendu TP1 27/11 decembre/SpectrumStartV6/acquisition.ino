// ===== Rôle Acquisition =====
const byte micPin = A1; // broche analogique du micro MAX9814
const int ECHELLE = 64; // amplification numérique avant la FHT (meilleure résolution)

// Diviseur d'horloge du CAN : 128 (fe ~ 8,9 kHz), 64 (~ 19 kHz), 32 (~ 38 kHz)
#define DIVISEUR_CAN 64

void initAcquisition() {
#if DIVISEUR_CAN == 128
  const byte bits = 7;
#elif DIVISEUR_CAN == 64
  const byte bits = 6;
#else
  const byte bits = 5;
#endif
  ADCSRA = (ADCSRA & 0xF8) | bits; // bits ADPS2..ADPS0
  analogReference(EXTERNAL);       // référence 3,3 V sur AREF
  analogRead(micPin);              // première conversion jetée pour valider AREF
}

void acquerir() {
  long somme = 0;
  analogRead(micPin); // conversion jetée (le multiplexeur a pu lire A0)

  unsigned long debut = micros();
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] = analogRead(micPin);
    somme += fht_input[i];
  }
  unsigned long duree = micros() - debut;
  frequenceEch = FHT_SAMPLES_N * 1000000UL / duree;

  int moyenne = somme / FHT_SAMPLES_N; // composante continue
  int mini = 1023, maxi = -1023;
  long sommeCarres = 0;

  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    int v = fht_input[i] - moyenne;
    if (v < mini) mini = v;
    if (v > maxi) maxi = v;
    sommeCarres += (long)v * v;
    fht_input[i] = constrain(v, -511, 511) * ECHELLE; // évite le débordement
  }

  amplitudeCC = maxi - mini;
  valeurEfficace = sqrt((float)sommeCarres / FHT_SAMPLES_N);
}

void testerAcquisition() {
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    Serial.print("micro:");
    Serial.print(fht_input[i] / ECHELLE);
    Serial.print(",crete:");
    Serial.print(amplitudeCC);
    Serial.print(",efficace:");
    Serial.println(valeurEfficace);
  }
}
