#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

class DisplayLcd {
  public:
    // Construtor e Destrutor
    DisplayLcd();
    ~DisplayLcd();

    // Funções padronizadas
    // O endereço I2C é recebido aqui. O 1º display iniciado vira ENTRADA e o 2º vira SAIDA.
    // Lembrete: Wire.begin() e Serial.begin() ficam por conta do setup do projeto.
    void iniciar(uint8_t endereco);
    // pecaPresente: true se há peça | uid: texto do id da peça (ex.: uid_texto[i])
    void atualizar(bool pecaPresente, const char* uid);
    bool estaOperante();

    // Varredura rápida: lista no Serial todos os endereços I2C encontrados na linha
    void varrerI2C();

  private:
    LiquidCrystal_I2C* _lcd;
    uint8_t _endereco;
    int _status;                // 0 = OK, 99 = Falha
    bool _iniciado;

    const char* _titulo;        // "ENTRADA" ou "SAIDA" (definido pela ordem de inicialização)
    static uint8_t _totalIniciados;

    // Controle para só redesenhar quando o texto muda (evita piscar a tela)
    char _textoAnterior[17];
    bool _forcarDesenho;

    // Funções internas
    bool enderecoExiste(uint8_t endereco);
    void escreverCentralizado(uint8_t linha, const char* texto);
};
