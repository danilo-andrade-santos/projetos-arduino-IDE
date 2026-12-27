#include "Adafruit_VL53L0X.h"

// 1. Instanciando o objeto do sensor
Adafruit_VL53L0X lox = Adafruit_VL53L0X();

void setup() {
  Serial.begin(115200);

  // Aguarda o monitor serial abrir (necessário para alguns Arduinos como o Leonardo)
  while (! Serial) { delay(1); }

  Serial.println("Iniciando teste do VL53L0X...");

  // 2. Inicializando o sensor
  if (!lox.begin()) {
    Serial.println(F("Falha ao encontrar o sensor!"));
    while (1);
  }
  
  Serial.println(F("Sensor pronto!"));
}

void loop() {
  // 3. Criando a estrutura para receber os dados
  VL53L0X_RangingMeasurementData_t measure;
    
  Serial.print("Lendo... ");
  
  // 4. Solicitando uma medição
  lox.rangingTest(&measure, false); // o "false" serve para não mostrar debug no serial

  // 5. Verificando se a leitura é válida
  if (measure.RangeStatus != 4) {  // Status 4 significa "fase de erro" (fora de alcance)
    Serial.print("Distancia (mm): "); 
    Serial.println(measure.RangeMilliMeter);
  } else {
    Serial.println(" Fora de alcance ");
  }
    
  delay(100);
}
