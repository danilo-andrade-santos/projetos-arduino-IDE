#include "DisplayLCD.h"

// Inicializa a tela com os parâmetros que vieram do construtor
DisplayLCD::DisplayLCD(int endereco, int colunas, int linhas) : _tela(endereco, colunas, linhas) {
  // A sintaxe ": _tela(...)" é uma forma avançada de iniciar objetos dentro de objetos em C++
}

void DisplayLCD::iniciar() {
  _tela.init();       // Liga a tela
  _tela.backlight();  // Liga a luz de fundo
}

void DisplayLCD::mostrarMensagem(String linha1, String linha2) {
  _tela.clear();           // Limpa a tela
  _tela.setCursor(0, 0);   // Vai para a primeira linha
  _tela.print(linha1);     // Escreve a primeira frase
  
  _tela.setCursor(0, 1);   // Vai para a segunda linha
  _tela.print(linha2);     // Escreve a segunda frase
}
