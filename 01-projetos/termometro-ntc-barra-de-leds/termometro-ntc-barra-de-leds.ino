/*****  MF58‑50 k NTC  +  9 LEDs (GPIO 1‑9)  *****/
#include <math.h>

/* === Termistor === */
const float VCC        = 3.3;          // alimentação real
const float ADC_STEPS  = 4095.0;       // 12 bits
const float R_FIXED    = 10000.0;      // 10 kΩ em série (para o GND)

/* Steinhart–Hart (coef. para MF58‑503 50 kΩ) */
const float A = 0.00061483;
const float B = 0.00025316;
const float C = 6.389e-22;             // quase nulo, mas incluído

/* === LED pins === */
const int ledPins[9] = {1,2,3,4,5,6,7,8,9};  // GPIOs 1‑9

void setup() {
  Serial.begin(115200);

  /* configura todos como saída e garante apagados */
  for (int i = 0; i < 9; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void loop() {
  /* 1) Leitura do ADC e tensão */
  int   raw   = analogRead(A0);
  float volts = raw * VCC / ADC_STEPS;

  /* 2) Resistência do NTC (topo do divisor) */
  float r_ntc = R_FIXED * (VCC / volts - 1.0);

  /* 3) Temperatura via Steinhart‑Hart (3 termos) */
  float lnR   = log(r_ntc);
  float invT  = A + B * lnR + C * lnR * lnR * lnR;
  float tempC = (1.0 / invT) - 273.15;

  /* 4) Converte temperatura em nível 0‑9 (cada nível ≈ 15.6 °C) */
  int level = map((int)(tempC * 10), -300, 1100, 0, 9); // usa décimos para evitar truncagem
  level = constrain(level, 0, 9);

  /* 5) Atualiza LEDs */
  for (int i = 0; i < 9; i++) {
    digitalWrite(ledPins[i], (i < level) ? HIGH : LOW);
  }

  /* 6) Serial debug */
  Serial.print("Temp = ");
  Serial.print(tempC, 2);
  Serial.print(" °C  |  LEDs ON: ");
  Serial.println(level);

  delay(1000);
}
