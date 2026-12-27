#include "SensorLDR.h"

SensorLDR::SensorLDR(int pino, int D0) {
  _D0 = D0;
  _pino = pino;
  _tempoAnterior = 0;
  _intervalo = 100;  // um valor q poderia ser mudado facilmente por micro SD
  _resistorFixo = 10000.0;
}

bool SensorLDR::calcular(float &valorLux, int &variavelAnalogica) {
  if (digitalRead(_D0) == HIGH) {
    valorLux = 0.0;
    variavelAnalogica = 0;
    return false;  // Sensor inativo ou desconectado
  }

  variavelAnalogica = analogRead(_pino);

  // Evita divisão por zero se a leitura for os extremos do ADC
  if (variavelAnalogica <= 0) variavelAnalogica = 1;
  if (variavelAnalogica >= 4095) variavelAnalogica = 4094;

  // 1. Converte a leitura de 12 bits para Volts (0 a 3.3V)
  float tensaoLida = variavelAnalogica * (3.3 / 4095.0);

  // 2. Calcula a resistência atual do LDR em Ohms (Divisor de tensão com o resistor de 10k)
  float resistenciaLDR = _resistorFixo * ((3.3 - tensaoLida) / tensaoLida);

  // 3. Aplica a equação característica (Lux = 500 / R_ldr_kOhms)
  // Converte a resistência para kOhms dividindo por 1000
  float resistencia_kOhms = resistenciaLDR / 1000.0;
  valorLux = 500.0 / resistencia_kOhms;

  return true;
}

void SensorLDR::atualizar(float &variavelLux, float &variavelPorcentagem, int &variavelAnalogica) {
  unsigned long tempoAtual = millis();

  if (tempoAtual - _tempoAnterior >= _intervalo) {
    _tempoAnterior = tempoAtual;

    float luxCalculado;
    if (calcular(luxCalculado, variavelAnalogica)) {
      variavelLux = luxCalculado;

      // Mapeia a porcentagem com base em um teto ideal (ex: 1000 Lux = 100% de luz)
      variavelPorcentagem = (luxCalculado / 1000.0) * 100.0;

      // Trava em 100% para não passar disso se colocar uma lanterna no sensor
      if (variavelPorcentagem > 100.0) variavelPorcentagem = 100.0;
    } else {
      variavelLux = 0.0;
      variavelPorcentagem = 0.0;
    }
  }
}

bool SensorLDR::emergencia(int &variavelAnalogica) {
  if (variavelAnalogica >= 3400) {  // um valor q poderia ser mudado facilmente por micro SD
    return true;
  } else {
    return false;
  }
}

void SensorLDR::iniciar() {
  pinMode(_pino, INPUT);
  pinMode(_D0, INPUT_PULLUP);
}

bool SensorLDR::estaAqui() {
  if (digitalRead(_D0) == LOW) {
    return true;
  } else {
    return false;
  }
}
