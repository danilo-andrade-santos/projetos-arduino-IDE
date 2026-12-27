#pragma once
#include <Arduino.h>
#include <RotaryEncoder.h>

class EncoderRotativo {
  public:
    EncoderRotativo(int CLK, int DT, int SW);

    // Funções padronizadas
    void iniciar(void (*funcaoISR)());
    void atualizar(int &posicao, bool &botaoPressionado);
    bool estaOperante();

    // Interrupção do hardware (chamada pelo ISR no .ino)
    void IRAM_ATTR checarMovimentoEncoder();
    
    // Leitura individual do clique do botão (opcional)
    bool click();

  private:
    RotaryEncoder _encoder; // Instância oculta para manter o encapsulamento
    
    int _CLK;
    int _DT;
    int _SW;
    int _status;

    // Controle de debounce do botão mecânico
    unsigned long _tempoUltimoDebounce;
    bool _ultimoEstadoBotao;
    bool _estadoBotaoDebounced;
};
