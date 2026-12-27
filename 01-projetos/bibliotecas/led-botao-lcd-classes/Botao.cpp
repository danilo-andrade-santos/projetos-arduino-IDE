#include "Botao.h"

Botao::Botao(int pino) {
  _pino = pino;
}

void Botao::iniciar() {
  pinMode(_pino, INPUT_PULLUP); // Aciona o resistor interno do ESP32
}

bool Botao::foiPressionado() {
  // Como usamos PULLUP, o botão pressionado conecta ao GND (LOW)
  if (digitalRead(_pino) == LOW) {
    return true;
  } else {
    return false;
  }
}
