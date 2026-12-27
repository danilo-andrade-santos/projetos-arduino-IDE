// Vou considerar que sempre me garante uma Leitura correta, então não vou colocar precauções para verificar se a leitura esta correta ou não, seria muito dificil

#pragma once
#include <Arduino.h>

class SensorLDR {
private:
  int _D0;
  int _pino;
  unsigned long _intervalo;
  unsigned long _tempoAnterior;
  float _resistorFixo;
public:
  SensorLDR(int pino, int D0);
  void iniciar();
  void atualizar(float &variavelLux, float &variavelPorcentagem, int &variavelAnalogica);
  bool emergencia(int &variavelAnalogica);
  bool estaAqui();
  bool calcular(float &valorLux, int &variavelAnalogica);
};
