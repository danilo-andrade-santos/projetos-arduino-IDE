#include "InterruptoresInternos.h"

InterruptoresInternos::InterruptoresInternos(const uint8_t pinosInterruptores[10]) {
    _status = 0; // 0 = OK, 99 = Falha
    _intervaloDebounce = 50; // 50ms para filtragem de ruído mecânico

    // Copia os pinos e zera os estados internos de debounce
    for (int i = 0; i < 8; i++) {
        _pinosInterruptores[i] = pinosInterruptores[i];
        _estadosDebounced[i] = false;
        _estadosAnteriores[i] = false;
        _temposAnteriores[i] = 0;
    }
}

void InterruptoresInternos::iniciar() {
    for (int i = 0; i < 8; i++) {
        // Configura os pinos como entrada com Pull-Up interno
        pinMode(_pinosInterruptores[i], INPUT_PULLUP);

        // Com INPUT_PULLUP: LOW = Chave Pressionada (true), HIGH = Solta (false)
        bool estadoInicial = (digitalRead(_pinosInterruptores[i]) == LOW);
        _estadosDebounced[i] = estadoInicial;
        _estadosAnteriores[i] = estadoInicial;
    }
}

bool InterruptoresInternos::estaOperante() {
    return (_status != 99);
}

void InterruptoresInternos::atualizar(bool estadoInterruptores[8]) {
    // Se o módulo estiver em falha, zera todos os retornos e aborta
    if (_status == 99 || !estaOperante()) {
        for (int i = 0; i < 8; i++) {
            estadoInterruptores[i] = false;
        }
        return;
    }

    unsigned long tempoAtual = millis();

    for (int i = 0; i < 8; i++) {
        // Leitura física instantânea (LOW = acionado/true)
        bool leituraAtual = (digitalRead(_pinosInterruptores[i]) == LOW);

        // Se o sinal do pino mudou (ruído ou acionamento real), reseta o cronômetro do pino
        if (leituraAtual != _estadosAnteriores[i]) {
            _temposAnteriores[i] = tempoAtual;
            _estadosAnteriores[i] = leituraAtual;
        }

        // Se o sinal se mantiver estável por mais de 50ms, valida a nova posição do interruptor
        if ((tempoAtual - _temposAnteriores[i]) >= _intervaloDebounce) {
            _estadosDebounced[i] = _estadosAnteriores[i];
        }

        // Repassa o valor filtrado para o array global do .ino
        estadoInterruptores[i] = _estadosDebounced[i];
    }
}
