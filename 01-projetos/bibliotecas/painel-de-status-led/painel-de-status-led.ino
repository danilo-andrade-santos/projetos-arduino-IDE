#include "FitaLed.h"

FitaLed ledin(1, 48);

  enum LedsTorno {
    NUM_PZEM004T,        
    NUM_ZMPT,           
    NUM_TERMOPAR,      
    NUM_ADXL,           
    NUM_DHT11,            
    NUM_FC22,
    NUM_VL53L0X,
    NUM_TEMPERATURAESP32,
    NUM_DISPLAYS,
    NUM_WIFI
  };

  SensorLed meusSensores[10] = {
    // {   numLed,                  {R,   G,   B},    piscando}
    {      NUM_PZEM004T,            {0,   0,   0},    false}, // Sensor de Corrente, Tensão, Fator de Potência, Potência, e constantes elétricas do Torno;
    {      NUM_ZMPT,                {0,   0,   0},    false}, // Sensor de Presença das Fases R, S, T;
    {      NUM_TERMOPAR,            {0,   0,   0},    false}, // Sensor de Temperatura do Torno;
    {      NUM_ADXL,                {0,   0,   0},    false}, // Sensor de vibração e Sensor de integridade do Torno;
    {      NUM_DHT11,               {0,   0,   0},    false}, // Sensor de Temperatura Interna do Painel do Torno;
    {      NUM_FC22,                {0,   0,   0},    false}, // Sensor de Fumaça e Gás Interno do Painel do Torno;
    {      NUM_VL53L0X,             {0,   0,   0},    false}, // Sensor de Painel Fechado Interno do Painel;
    {      NUM_TEMPERATURAESP32,    {0,   0,   0},    false}, // Sensor de Temperatura interna do Microcontrolador ESP32;
    {      NUM_DISPLAYS,            {0,   0,   0},    false}, // Sensor de Integridade dos Displays diversos do Painel;
    {      NUM_WIFI,                {0,   0,   0},    false}  // Sensor de Integridade do Site; 
  };

void setup() {
  // put your setup code here, to run once:
  ledin.iniciar();

}

void loop() {
  // put your main code here, to run repeatedly:
  ledin.atualizar(true, meusSensores);

}
