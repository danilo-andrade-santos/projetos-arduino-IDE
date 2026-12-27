#pragma once
#include <Arduino.h>

class Botao {
  private:
    int _pino;
  
  public:
    Botao(int pino);
    bool foi_pressionado();
    void iniciar();
};
