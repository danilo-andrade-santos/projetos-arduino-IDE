#include "BuzzerAtivo.h"

BuzzerAtivo buzzer(5);   // pino do buzzer

void setup() {
  buzzer.iniciar();
}

void loop() {
  buzzer.atualizar(BUZZER_MARIO);
}
