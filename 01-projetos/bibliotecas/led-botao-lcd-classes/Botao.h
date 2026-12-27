#pragma once
#include <Arduino.h>

class Botao {
  private:
    int _pino;

  public:
    Botao(int pino);
    void iniciar();
    bool foiPressionado(); // Retorna verdadeiro ou falso
};
