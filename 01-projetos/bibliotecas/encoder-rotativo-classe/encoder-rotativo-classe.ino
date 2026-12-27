// Exemplo mínimo para testar a classe EncoderRotativo (ESP32)
#include "EncoderRotativo.h"

EncoderRotativo encoder(32, 33, 25);  // CLK, DT, SW

void IRAM_ATTR isrEncoder() {
  encoder.checarMovimentoEncoder();
}

void setup() {
  Serial.begin(115200);
  encoder.iniciar(isrEncoder);
}

void loop() {
  int posicao;
  bool clicou;
  static int anterior = 0;

  encoder.atualizar(posicao, clicou);

  if (clicou) Serial.println("Botao pressionado");
  if (posicao != anterior) {
    Serial.println(posicao);
    anterior = posicao;
  }
}
