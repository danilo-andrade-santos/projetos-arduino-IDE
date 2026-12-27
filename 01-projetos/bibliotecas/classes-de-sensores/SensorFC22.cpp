#include "SensorFC22.h"
#include <cmath>  // Para a função pow() usada no cálculo de PPM

SensorFC22::SensorFC22(int pino) {
    _pino = pino;
    _tempoAnterior = 0;
    _intervalo = 30; // Atualiza a cada 30ms

    // Setup inicial para a calibração do sensor
    _calibrado = false;
    _amostrasCalibracao = 0;
    _somaR0 = 0.0;
    _R0 = 10.0;  // Valor padrão inicial caso falhe a calibração
}

void SensorFC22::iniciar() {
    pinMode(_pino, INPUT);
}

bool SensorFC22::estaOperante() {
    // TODO: sem D0, não há confirmação de presença por hardware.
    // Se quiser, dá pra validar aqui por faixa de leitura analógica
    // (ex: valor travado em 0 ou 4095 indicando fio solto/curto).
    return true;
}

void SensorFC22::atualizar(float &ppmFumaca, int &valorAnalog, float &porcento) {
    unsigned long tempoAtual = millis();

    if (tempoAtual - _tempoAnterior >= _intervalo) {
        _tempoAnterior = tempoAtual;

        // 1. LEITURA BRUTA E PORCENTAGEM
        valorAnalog = analogRead(_pino);

        // Evita divisões por zero ou leituras absurdas de curto-circuito no ESP32
        if (valorAnalog < 10) valorAnalog = 10;
        if (valorAnalog > 4090) valorAnalog = 4090;

        porcento = (valorAnalog * 100.0) / 4095.0;

        // 2. CÁLCULO DE RESISTÊNCIA E CALIBRAÇÃO AUTOMÁTICA
        float Vout = (valorAnalog * 3.3) / 4095.0;
        if (Vout >= 3.3) Vout = 3.29;  // Proteção contra divisão por zero
        float Rs = (3.3 - Vout) / Vout;

        // Rotina de Calibração (Primeiras 50 leituras em ar limpo)
        if (!_calibrado) {
            // No ar limpo, a razão Rs/R0 para o MQ-2 é aproximadamente 9.83
            float R0_estimado = Rs / 9.83;
            _somaR0 += R0_estimado;
            _amostrasCalibracao++;

            if (_amostrasCalibracao >= 50) {
                _R0 = _somaR0 / 50.0;
                _calibrado = true;
            }

            ppmFumaca = 0.0; // Não retorna PPM enquanto não terminar de calibrar
            return;
        }

        // 3. CÁLCULO DO PPM (Curva Logarítmica do MQ-2 para Fumaça)
        float razao = Rs / _R0;
        float a = 59.18;
        float b = -2.88;

        ppmFumaca = a * pow(razao, b);
    }
}

// Verifica se o valor passou do limite aceitável
bool SensorFC22::emergencia(int valorAnalogico) {
    if (valorAnalogico >= 1000) {
        return true;
    }
    return false;
}
