#pragma once
#include <Arduino.h>

class InterruptoresInternos {
  public:
    // Construtor: recebe o array com os 10 pinos dos interruptores
    InterruptoresInternos(const uint8_t pinosInterruptores[10]);

    // Funções padronizadas
    void iniciar();
    void atualizar(bool estadoInterruptores[10]);
    bool estaOperante();

  private:
    uint8_t _pinosInterruptores[10];
    bool _estadosDebounced[10];
    bool _estadosAnteriores[10];
    unsigned long _temposAnteriores[10];
    unsigned long _intervaloDebounce;
    int _status;
};
