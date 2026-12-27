#include "PiscaLed.h"

PiscaLed::PiscaLed(int pino, int intervalo) {
  _pino = pino;
  _intervalo = intervalo;
  _tempoAnterior = 0;
  _estadoLuz = false;
}

void PiscaLed::iniciar() {
  pinMode(_pino, OUTPUT);
  digitalWrite(_pino, LOW);
}

void PiscaLed::atualizar() {
  unsigned long tempoAtual = millis(); // Vê que horas são agora no cronômetro do ESP32

  // Se a diferença de tempo for maior que o intervalo, inverte o LED
  if (tempoAtual - _tempoAnterior >= _intervalo) {
    _tempoAnterior = tempoAtual; // Reseta o cronômetro
    
    _estadoLuz = !_estadoLuz;    // Inverte o estado (se era false, vira true)
    digitalWrite(_pino, _estadoLuz);
  }
}
