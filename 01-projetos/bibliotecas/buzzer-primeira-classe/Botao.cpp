#include "Botao.h"

Botao::Botao(int pino) {
  _pino = pino;
}

void Botao::iniciar() {
  pinMode(_pino, INPUT_PULLUP);
  digitalWrite(_pino, LOW);
}

bool Botao::foi_pressionado() {
  if (digitalRead(_pino) == HIGH) {
    return false;
  } else {
    return true;
  }
}
