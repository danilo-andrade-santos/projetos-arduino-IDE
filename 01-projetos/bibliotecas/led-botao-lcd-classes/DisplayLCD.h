#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h> // A biblioteca base que fará o trabalho sujo

class DisplayLCD {
  private:
    LiquidCrystal_I2C _tela; // O objeto original do LCD fica guardado aqui dentro

  public:
    // Construtor: Endereço I2C (geralmente 0x27), colunas e linhas
    DisplayLCD(int endereco, int colunas, int linhas); 
    
    void iniciar();
    void mostrarMensagem(String linha1, String linha2);
};
