#include "FitaLed.h"

FitaLed::FitaLed(uint8_t numLeds, uint8_t pinoDados)
  : _pixels(numLeds, pinoDados, NEO_GRB + NEO_KHZ800) {
    _numLeds = numLeds;
    _pinoDados = pinoDados;
    _status = 0; // 0 = OK, 99 = Falha

    _tempoAnteriorRainbow = 0;
    _primeiroPixelHue = 0;

    // Aloca arrays dinamicamente de acordo com a quantidade real de LEDs
    _temposAnteriores = new unsigned long[_numLeds]();
    _estadoLeds = new bool[_numLeds]();
}

// Libera a memória ao destruir o objeto
FitaLed::~FitaLed() {
    delete[] _temposAnteriores;
    delete[] _estadoLeds;
}

void FitaLed::iniciar(uint8_t iluminacao) {
    _pixels.begin();
    _pixels.setBrightness(iluminacao);
    apagarTodos();
}

bool FitaLed::estaOperante() {
    return (_status != 99);
}

void FitaLed::atualizarLedIndividual(uint8_t numLed, uint8_t r, uint8_t g, uint8_t b) {
    if (numLed < _numLeds) {
        _pixels.setPixelColor(numLed, _pixels.Color(r, g, b));
        _pixels.show(); // Atualização pontual imediata
    }
}

void FitaLed::apagarTodos() {
    _pixels.clear();
    _pixels.show();
}

void FitaLed::executarRainbow() {
    unsigned long tempoAtual = millis();

    if (tempoAtual - _tempoAnteriorRainbow >= 100) {
        _tempoAnteriorRainbow = tempoAtual;

        for (int i = 0; i < _numLeds; i++) {
            int pixelHue = _primeiroPixelHue + (i * 65536L / _numLeds);
            _pixels.setPixelColor(i, _pixels.gamma32(_pixels.ColorHSV(pixelHue)));
        }
        
        _pixels.show(); // Transmite todos os LEDs do efeito de uma só vez
        _primeiroPixelHue += 1026;
    }
}

void FitaLed::atualizar(bool rainbow, SensorLed sensor[]) {
    if (_status == 99 || !estaOperante()) return;

    // Se estiver no modo Rainbow, executa a rotina dedicada do Rainbow
    if (rainbow) {
        executarRainbow();
        return;
    }

    // Caso contrário, atualiza o status de cada sensor/LED
    unsigned long tempoAtual = millis();

    for (int i = 0; i < _numLeds; i++) {
        uint8_t idx = sensor[i].numLed;

        if (idx >= _numLeds) continue; // Proteção contra estouro de índice

        if (sensor[i].piscando) {
            // Controle de pisca-pisca individual sem travar a execução
            if (tempoAtual - _temposAnteriores[idx] >= 750) {
                _temposAnteriores[idx] = tempoAtual;
                _estadoLeds[idx] = !_estadoLeds[idx];
            }

            if (_estadoLeds[idx]) {
                _pixels.setPixelColor(idx, _pixels.Color(sensor[i].cor[0], sensor[i].cor[1], sensor[i].cor[2]));
            } else {
                _pixels.setPixelColor(idx, _pixels.Color(0, 0, 0)); // Apagado
            }
        } else {
            // LED aceso de forma contínua
            _pixels.setPixelColor(idx, _pixels.Color(sensor[i].cor[0], sensor[i].cor[1], sensor[i].cor[2]));
        }
    }

    // Apenas UMA chamada ao hardware no final de todo o processamento de cores
    _pixels.show();
}
