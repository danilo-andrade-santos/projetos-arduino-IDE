#include "Contator.h"

Contator::Contator(int pino, bool ativoEmLow) {
    _pino = pino;
    _ativoEmLow = ativoEmLow;
    _estaAcionado = false;
    _status = 0; // 0 = OK, 99 = Falha
    _tempoAnterior = 0;
}

void Contator::iniciar() {
    pinMode(_pino, OUTPUT);
    desacionar(); // Garante que o contator inicie desligado por segurança
}

bool Contator::estaOperante() {
    return (_status != 99);
}

bool Contator::estaAcionado() {
    return _estaAcionado;
}

void Contator::acionar() {
    if (_status == 99 || !estaOperante()) return;

    digitalWrite(_pino, _ativoEmLow ? LOW : HIGH);
    _estaAcionado = true;
}

void Contator::desacionar() {
    // Permite desacionar mesmo em caso de falha/emergência
    digitalWrite(_pino, _ativoEmLow ? HIGH : LOW);
    _estaAcionado = false;
}

void Contator::alternar() {
    if (_estaAcionado) {
        desacionar();
    } else {
        acionar();
    }
}

void Contator::piscar(unsigned long intervalo) {
    if (_status == 99 || !estaOperante()) return;

    unsigned long tempoAtual = millis();
    if (tempoAtual - _tempoAnterior >= intervalo) {
        _tempoAnterior = tempoAtual;
        alternar(); // Usa o alternar() para manter o estado _estaAcionado sempre sincronizado
    }
}
