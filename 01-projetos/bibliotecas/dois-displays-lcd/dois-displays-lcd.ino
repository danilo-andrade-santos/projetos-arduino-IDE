#include "DisplayLcd.h"

DisplayLcd lcdEntrada;
DisplayLcd lcdSaida;

void setup() {
  Serial.begin(115200);
  Wire.begin();

  lcdEntrada.iniciar(0x27);  // 1º iniciado = ENTRADA
  lcdSaida.iniciar(0x26);    // 2º iniciado = SAIDA
}

void loop() {
  lcdEntrada.atualizar(true, "uid_texto[0]");
  lcdSaida.atualizar(true, "uid_texto[1]");
}
