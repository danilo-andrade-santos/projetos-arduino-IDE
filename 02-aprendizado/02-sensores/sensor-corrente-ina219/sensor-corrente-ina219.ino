/*
  ============================================================
   Leitura do sensor INA219 em ESP32 (Arduino IDE)
   - Codigo organizado em funcoes
   - As variaveis globais sao atualizadas por REFERENCIA (&)
   - Inclui funcao para verificar se o sensor esta operante
  ============================================================

  Biblioteca necessaria (Gerenciador de Bibliotecas do Arduino IDE):
   - "Adafruit INA219" (instala junto a dependencia Adafruit BusIO)

  Ligacoes padrao (I2C do ESP32):
   INA219 VCC -> 3V3
   INA219 GND -> GND
   INA219 SDA -> GPIO21
   INA219 SCL -> GPIO22
*/

#include <Wire.h>
#include <Adafruit_INA219.h>

// ---------------- Objeto do sensor ----------------
Adafruit_INA219 ina219;

// Endereco I2C padrao do INA219 (muda conforme os pinos A0/A1 do modulo)
const uint8_t ENDERECO_INA219 = 0x40;

// ---------------- Variaveis globais ----------------
// Sao estas variaveis que as funcoes vao atualizar
float tensaoBarramento = 0.0;  // Tensao no barramento (V)
float tensaoShunt      = 0.0;  // Tensao sobre o resistor shunt (mV)
float tensaoCarga      = 0.0;  // Tensao total na carga (V) = barramento + shunt
float corrente         = 0.0;  // Corrente medida (mA) - pode vir negativa dependendo do sentido
float potencia         = 0.0;  // Potencia (mW)

bool sensorOperante = false;   // true quando o sensor responde no barramento I2C

// ---------------- Prototipos das funcoes ----------------
bool iniciarINA219();
bool verificarINA219();
void lerINA219(float &vTensaoBarramento, float &vTensaoShunt, float &vTensaoCarga, float &vCorrente, float &vPotencia);
void imprimirLeituras();

// ============================================================
void setup() {
  Serial.begin(115200);
  delay(500);

  Wire.begin(); // ESP32 padrao: SDA = GPIO21, SCL = GPIO22

  Serial.println("Iniciando sensor INA219...");

  if (iniciarINA219()) {
    Serial.println("Sensor INA219 iniciado com sucesso!");
  } else {
    Serial.println("ERRO: nao foi possivel iniciar o INA219. Verifique as conexoes.");
  }
}

// ============================================================
void loop() {

  // Antes de ler, verifica se o sensor ainda esta operante
  if (verificarINA219()) {

    // Atualiza as 5 variaveis globais de uma vez, passando-as por referencia
    lerINA219(tensaoBarramento, tensaoShunt, tensaoCarga, corrente, potencia);

    imprimirLeituras();

  } else {
    Serial.println("Sensor INA219 nao esta respondendo (verifique fiacao/alimentacao).");
  }

  delay(1000);
}

// ============================================================
// Inicializa a comunicacao com o sensor. Chamar uma vez, dentro do setup().
bool iniciarINA219() {
  ina219.begin();            // Inicializa e configura a calibracao interna do sensor
  return verificarINA219();  // Confirma se o sensor responde no barramento
}

// ============================================================
// Verifica se o sensor esta operante, testando o ACK no barramento I2C
bool verificarINA219() {
  Wire.beginTransmission(ENDERECO_INA219);
  uint8_t erro = Wire.endTransmission();

  sensorOperante = (erro == 0); // 0 = dispositivo respondeu (ACK)
  return sensorOperante;
}

// ============================================================
// Le todas as grandezas do INA219 e atualiza as variaveis recebidas por referencia
void lerINA219(float &vTensaoBarramento, float &vTensaoShunt, float &vTensaoCarga, float &vCorrente, float &vPotencia) {
  vTensaoBarramento = ina219.getBusVoltage_V();
  vTensaoShunt      = ina219.getShuntVoltage_mV();
  vCorrente         = ina219.getCurrent_mA();
  vPotencia         = ina219.getPower_mW();

  // Tensao de carga = tensao de barramento + tensao de shunt (convertendo mV para V)
  vTensaoCarga = vTensaoBarramento + (vTensaoShunt / 1000.0);
}

// ============================================================
// Imprime as variaveis globais atuais no monitor serial
void imprimirLeituras() {
  Serial.println("----------------------------------------");
  Serial.print("Tensao de barramento: "); Serial.print(tensaoBarramento, 3); Serial.println(" V");
  Serial.print("Tensao de shunt:      "); Serial.print(tensaoShunt, 3);      Serial.println(" mV");
  Serial.print("Tensao de carga:      "); Serial.print(tensaoCarga, 3);      Serial.println(" V");
  Serial.print("Corrente:             "); Serial.print(corrente, 3);         Serial.println(" mA");
  Serial.print("Potencia:             "); Serial.print(potencia, 3);         Serial.println(" mW");
  Serial.println("----------------------------------------");
}
