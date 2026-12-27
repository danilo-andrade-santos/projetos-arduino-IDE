/*
 * TCC - Sistema de Medição de Grandezas Elétricas com ESP32 e PZEM-004T V3.0
 * Roteamento: Utilizando os pinos físicos padrão RX2 e TX2
 */

#include <PZEM004Tv30.h>

// Definindo os pinos físicos originais da Serial2 no ESP32
#define PZEM_RX_PIN 16 // Pino RX2 do ESP32 -> Ligar no TX do PZEM
#define PZEM_TX_PIN 17 // Pino TX2 do ESP32 -> Ligar no RX do PZEM

// Inicializa o sensor usando a porta de hardware Serial2 nos pinos padrão
PZEM004Tv30 pzem(Serial2, PZEM_RX_PIN, PZEM_TX_PIN);

void setup() {
  // Inicializa o Monitor Serial para visualização no PC
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("=============================================");
  Serial.println("Iniciando Leitura do PZEM-004T via Serial2    ");
  Serial.println("Pinos Padrão: RX2 (GPIO 16) | TX2 (GPIO 17) ");
  Serial.println("=============================================");
}

void loop() {
  // Coleta de dados do sensor via protocolo Modbus
  float voltage   = pzem.voltage();
  float current   = pzem.current();
  float power     = pzem.power();
  float energy    = pzem.energy();
  float frequency = pzem.frequency();
  float pf        = pzem.pf();

  // Verificação de falha na comunicação
  if (isnan(voltage)) {
    Serial.println("Erro: Sem resposta do PZEM-004T.");
    Serial.println("- Verifique se o TX do PZEM está no pino 16 (RX2) e o RX no 17 (TX2).");
    Serial.println("- Certifique-se de que o PZEM está sendo alimentado com 5V reais.");
    Serial.println("=============================================");
  } else {
    // Exibição dos dados formatados
    Serial.print("Tensao:         "); Serial.print(voltage);      Serial.println(" V");
    Serial.print("Corrente:       "); Serial.print(current);      Serial.println(" A");
    Serial.print("Potencia:       "); Serial.print(power);        Serial.println(" W");
    Serial.print("Energia Cons.:  "); Serial.print(energy, 3);    Serial.println(" kWh");
    Serial.print("Frequencia:     "); Serial.print(frequency, 1); Serial.println(" Hz");
    Serial.print("Fator de Pot.:  "); Serial.println(pf);
    Serial.println("=============================================");
  }

  // Pausa de 2 segundos recomendada para não sobrecarregar o barramento
  delay(2000);
}
