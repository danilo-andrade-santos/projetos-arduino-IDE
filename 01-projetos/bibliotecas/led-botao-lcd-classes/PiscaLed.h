#pragma once
#include <Arduino.h>

class PiscaLed {
  private:  
    int _pino;
    int _intervalo;
    unsigned long _tempoAnterior; // Guarda a última vez que o LED piscou
    bool _estadoLuz;              // Guarda se está aceso ou apagado

  public:
    PiscaLed(int pino, int intervalo);
    void iniciar();
    void atualizar(); // Fica checando o cronômetro sem travar
};
