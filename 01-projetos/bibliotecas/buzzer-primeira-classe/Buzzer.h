#pragma once
#include <Arduino.h>

enum variacoes {
  CONTINUO,
  BIPBIP
};

class Buzzer {
  private:
    int _pino;
    unsigned long _tempo_anterior;
    bool _estado;
  
  public:
    Buzzer(int pino);
    void iniciar();
    void ligar(variacoes variacao = CONTINUO, unsigned long intervalo_ligado = 300, unsigned long intervalo_desligado = 300);
    void desligar();
};
