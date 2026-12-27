// Exemplo mínimo para testar as classes desta pasta (ESP32)
#include "Contator.h"
#include "InterruptoresInternos.h"
#include "SensorFC22.h"
#include "SensorLDR.h"
#include "SensorZMPT.h"

const uint8_t PINOS_CHAVES[10] = {13, 14, 16, 17, 18, 19, 21, 22, 23, 27};

Contator contator(26);
InterruptoresInternos chaves(PINOS_CHAVES);
SensorFC22 fumaca(34);
SensorLDR luz(35, 25);            // analógico, D0
SensorZMPT rede(32, 33);          // analógico, pino de presença

bool estadoChaves[10] = {false};
float ppm = 0, porcentoFumaca = 0, lux = 0, porcentoLuz = 0, tensao = 0;
int adcFumaca = 0, adcLuz = 0;

void setup() {
  Serial.begin(115200);
  contator.iniciar();
  chaves.iniciar();
  fumaca.iniciar();
  luz.iniciar();
  rede.iniciar();
}

void loop() {
  chaves.atualizar(estadoChaves);
  fumaca.atualizar(ppm, adcFumaca, porcentoFumaca);
  luz.atualizar(lux, porcentoLuz, adcLuz);
  rede.atualizar(tensao);

  if (estadoChaves[0]) contator.acionar();
  else contator.desacionar();

  static unsigned long anterior = 0;
  if (millis() - anterior >= 1000) {
    anterior = millis();
    Serial.printf("Fumaca: %.1f ppm | Luz: %.1f lux | Rede: %.0f V\n", ppm, lux, tensao);
  }
}
