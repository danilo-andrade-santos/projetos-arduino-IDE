#pragma once
#include <Arduino.h>

// Modos disponíveis
enum ModoBuzzer {
    BUZZER_DESLIGADO,  // buzzer em silêncio
    BUZZER_MARIO,      // ritmo do tema do Super Mario Bros (toca uma vez)
    BUZZER_BIPE        // "bip bip" espaçado, em sequência infinita
};

class BuzzerAtivo {
  public:
    // pino: GPIO ligado ao buzzer
    // ativoEmHigh: true = liga com HIGH | false = liga com LOW (módulos "low level trigger")
    BuzzerAtivo(uint8_t pino, bool ativoEmHigh = true);

    // Funções padronizadas
    void iniciar();
    void atualizar(ModoBuzzer modo);
    bool estaOperante();

    // Utilitário
    void desligar();

  private:
    uint8_t _pino;
    bool _ativoEmHigh;
    int _status;                // 0 = OK, 99 = Falha

    // Controle de estado e tempo (sem delay, tudo por millis)
    int _modoAnterior;          // detecta mudança de modo
    unsigned long _tempoAnterior;
    bool _buzzerLigado;

    // Mario
    uint16_t _indiceNota;       // posição atual na melodia
    unsigned long _duracaoNota; // duração total da nota atual (ms)
    bool _notaComSom;           // true = nota | false = pausa
    bool _musicaTerminada;

    // Bipe
    uint8_t _passoBipe;

    // Funções internas
    void ligar();
    void executarMario();
    void iniciarNota();
    void executarBipe();
};
