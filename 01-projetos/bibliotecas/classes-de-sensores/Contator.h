#pragma once
#include <Arduino.h>

class Contator {
  public:
    // Construtor: permite definir o pino e se aciona em LOW (padrão) ou HIGH
    Contator(int pino, bool ativoEmLow = true);

    // Funções padronizadas
    void iniciar();
    bool estaOperante();

    // Controles do Contator
    void acionar();
    void desacionar();
    void alternar();
    void piscar(unsigned long intervalo = 500);

    // Consulta de estado
    bool estaAcionado();

  private:
    int _pino;
    bool _ativoEmLow;
    bool _estaAcionado;
    int _status;
    unsigned long _tempoAnterior;
};
