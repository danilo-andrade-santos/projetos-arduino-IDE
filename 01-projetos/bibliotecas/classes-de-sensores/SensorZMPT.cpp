#include "SensorZMPT.h"
#include <cmath>  // Para a função sqrt()

SensorZMPT::SensorZMPT(int pino, int GND, int fatorCalibracao, int tempoJanela) {
    _pino = pino;
    _GND = GND;
    _fatorCalibracao = fatorCalibracao;  
    _tempoJanela = tempoJanela; // Tempo acumulando leituras (ex: 100ms)

    // Ponto central teórico do ZMPT101B num ESP32 de 12 bits (3.3V / 2)
    _offsetADC = 2048.0;  
    
    _somaQuadrados = 0.0;
    _contagemAmostras = 0;
    _inicioJanela = 0;
}

void SensorZMPT::iniciar() {
    pinMode(_pino, INPUT);
    pinMode(_GND, INPUT_PULLUP);
    _inicioJanela = millis();
}

bool SensorZMPT::estaAqui() {
    // Se estiver em LOW, significa que o sensor está fisicamente conectado
    if (digitalRead(_GND) == LOW) {
        return true;
    }
    return false;
}

void SensorZMPT::atualizar(float &variavelTensao) {
    // Auto-conferência: Se o sensor acusar que está desligado, zera e aborta
    if (digitalRead(_GND) == HIGH) {
        variavelTensao = 0.0;
        _somaQuadrados = 0.0;
        _contagemAmostras = 0;
        return;
    }

    // 1. FAZ UMA ÚNICA LEITURA MUITO RÁPIDA (Não trava o loop)
    float leitura = analogRead(_pino);
    float sinalCentralizado = leitura - _offsetADC;
    _somaQuadrados += (sinalCentralizado * sinalCentralizado);
    _contagemAmostras++;

    // 2. VERIFICA SE JÁ DEU O TEMPO DE FECHAR O PACOTE (ex: 100ms)
    unsigned long tempoAtual = millis();
    if (tempoAtual - _inicioJanela >= _tempoJanela) {
        
        // Evita divisão por zero caso o loop rode devagar
        if (_contagemAmostras > 0) {
            // Calcula o RMS do período
            float mediaQuadrados = _somaQuadrados / _contagemAmostras;
            float rmsInstante = sqrt(mediaQuadrados);
            float valorFinalBruto = rmsInstante * (_fatorCalibracao / 1000.0);

            // --- FILTRO DE FAIXA DE TENSÃO SIMPLIFICADO ---
            // Força a leitura apenas para 0V, 127V ou 220V
            if (valorFinalBruto < 70.0) {
                variavelTensao = 0.0;
            } else if (valorFinalBruto < 170.0) {
                variavelTensao = 127.0;
            } else {
                variavelTensao = 220.0;
            }
        }

        // 3. RESETA PARA A PRÓXIMA JANELA
        _somaQuadrados = 0.0;
        _contagemAmostras = 0;
        _inicioJanela = tempoAtual;
    }
}
