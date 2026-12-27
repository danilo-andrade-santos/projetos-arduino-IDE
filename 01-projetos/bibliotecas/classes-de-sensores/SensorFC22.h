#pragma once
#include <Arduino.h>

class SensorFC22 {
  public:
    // Construtor
    SensorFC22(int pino);

    // Funções padronizadas
    void iniciar();
    void atualizar(float &ppmFumaca, int &valorAnalog, float &porcento);
    bool estaOperante();

    // Função de verificação de emergência
    bool emergencia(int valorAnalogico);

  private:
    int _pino;

    unsigned long _tempoAnterior;
    unsigned long _intervalo;

    // Variáveis para calibração e cálculo de PPM
    bool _calibrado;
    int _amostrasCalibracao;
    float _somaR0;
    float _R0;
};
