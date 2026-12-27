#include "Buzzer.h"

Buzzer::Buzzer(int pino) {
  _pino = pino;
  _tempo_anterior = 0;
  _estado = false;
}

void Buzzer::iniciar() {
  pinMode(_pino, OUTPUT);
  digitalWrite(_pino, LOW);
}

void Buzzer::ligar(variacoes variacao, unsigned long intervalo_ligado, unsigned long intervalo_desligado) {

  unsigned long tempo_atual = millis();

  switch (variacao) {
    case CONTINUO:
      digitalWrite(_pino, HIGH);
      break;
    case BIPBIP:
      if (tempo_atual >= _tempo_anterior + intervalo_desligado && _estado) {
        _tempo_anterior = tempo_atual;
        digitalWrite(_pino, HIGH);
        _estado = !_estado;
      } else if (tempo_atual >= _tempo_anterior + intervalo_ligado && !_estado) {
        _tempo_anterior = tempo_atual;
        digitalWrite(_pino, LOW);
        _estado = !_estado;
      } else {}
      break;
    default:
      break;
  }

}

void Buzzer::desligar() {
  digitalWrite(_pino, LOW);
}
