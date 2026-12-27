#pragma once
#include <Arduino.h>

class SensorZMPT {
  public:
    // Construtor: Nmedia foi trocado por tempoJanela (tempo de amostragem contínua)
    SensorZMPT(int pino, int GND, int fatorCalibracao = 415, int tempoJanela = 100);
    
    // Funções principais
    void iniciar();
    void atualizar(float &variavelTensao);
    
    // Verificações
    bool estaAqui();

  private:
    int _GND;
    int _pino;
    int _fatorCalibracao;
    
    // Variáveis para o cálculo contínuo não bloqueante
    unsigned long _inicioJanela;
    unsigned long _tempoJanela;
    long _contagemAmostras;
    float _somaQuadrados;
    float _offsetADC;
};
