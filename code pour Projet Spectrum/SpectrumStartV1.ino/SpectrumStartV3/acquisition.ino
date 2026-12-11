// ===== Rôle Acquisition (TP7.2) =====
// Sorties : fht_input[] centré, dureeTrame, fe, vpp, rms.

const byte micPin = A1;
const int ECHELLE = 8;
int micMoy;

// Diviseur d'horloge du CAN : 128 (défaut, fe ~ 9 kHz), 64, 32 ou 16.
// Chaque division par 2 double fe environ ; au-delà de 32 le CAN perd en précision.
#define DIVISEUR_CAN 64

// ADCSRA bits ADPS2..ADPS0 : 001=/2 010=/4 011=/8 100=/16 101=/32 110=/64 111=/128
void reglerDiviseurCAN(byte diviseur) {
  byte bits;
  switch (diviseur) {
    case 2:  bits = 1; break;
    case 4:  bits = 2; break;
    case 8:  bits = 3; break;
    case 16: bits = 4; break;
    case 32: bits = 5; break;
    case 64: bits = 6; break;
    default: bits = 7; break;   // 128
  }
  ADCSRA = (ADCSRA & 0xF8) | bits;   // ne touche que ADPS2..ADPS0
}

void initAcquisition() {
  analogReference(EXTERNAL);
  analogRead(micPin);                // première conversion jetée
  reglerDiviseurCAN(DIVISEUR_CAN);
}

void acquerir() {
  analogRead(micPin);                // jette la conversion qui suit un changement de voie (A0 lu avant)

  long somme = 0;
  unsigned long debut = micros();
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] = analogRead(micPin);
    somme += fht_input[i];
  }
  dureeTrame = micros() - debut;
  fe = FHT_SAMPLES_N * 1000000.0 / dureeTrame;

  micMoy = somme / FHT_SAMPLES_N;

  // Crête à crête et valeur efficace (avant la mise à l'échelle), puis centrage
  int mini = 1023, maxi = 0;
  long sommeCarres = 0;
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    int v = fht_input[i];
    if (v < mini) mini = v;
    if (v > maxi) maxi = v;
    long c = v - micMoy;
    sommeCarres += c * c;
    fht_input[i] = c * ECHELLE;
  }
  vpp = maxi - mini;
  rms = sqrt((float)sommeCarres / FHT_SAMPLES_N);
}

// TEST 1
void testerAcquisition() {
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    Serial.print("micro:");
    Serial.println(fht_input[i] / ECHELLE);
  }
}

// TEST 5 : fe et bandes des octaves. Changer DIVISEUR_CAN et constater le déplacement des bandes.
void testerFrequence() {
  float deltaF = fe / FHT_SAMPLES_N;
  Serial.print("Diviseur CAN : "); Serial.println(DIVISEUR_CAN);
  Serial.print("Duree trame : "); Serial.print(dureeTrame); Serial.println(" us");
  Serial.print("fe : "); Serial.print(fe); Serial.println(" Hz");
  Serial.print("deltaF : "); Serial.print(deltaF); Serial.println(" Hz");
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    Serial.print("Octave "); Serial.print(k); Serial.print(" : ");
    Serial.print(((1 << (k - 1)) - 0.5) * deltaF, 0); Serial.print(" - ");
    Serial.print(((1 << k) - 0.5) * deltaF, 0); Serial.println(" Hz");
  }
  Serial.println("-----");
  delay(500);
}

// TEST 6 : Vpp et valeur efficace (Vref = 3,3 V, 1024 pas)
void testerSignal() {
  const float PAS_MV = 3300.0 / 1024.0;
  Serial.print("Vpp : "); Serial.print(vpp); Serial.print(" pas = ");
  Serial.print(vpp * PAS_MV, 0); Serial.print(" mV | RMS : ");
  Serial.print(rms, 1); Serial.print(" pas = ");
  Serial.print(rms * PAS_MV, 0); Serial.println(" mV");
  delay(200);
}
git add .
git commit -m
git push
