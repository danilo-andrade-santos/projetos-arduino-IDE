#include "FitaLed.h"

FitaLed fita(56, 4);

void setup() {
  fita.iniciar(80);
}

void loop() {
  fita.atualizar(COR_ROXO, ACAO_ALTERNADO, MODO_CONTAGEM, 3);
}
