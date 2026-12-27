#include "DHT.h" // Inclui a biblioteca DHT

// Define o pino digital onde o DATA do DHT11 esta conectado
#define DHTPIN 2 

// Define o tipo de sensor: DHT11
#define DHTTYPE DHT11

// Inicializa o objeto DHT
DHT dht(DHTPIN, DHTTYPE);

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Teste LCD I2C");
  lcd.setCursor(0, 1);
  lcd.print("Arduino");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DHT11 Iniciado!");
  delay(2000);
  lcd.clear();

  // Inicia a comunicacao com o sensor
  dht.begin();
}

void loop() {
  // O DHT11 precisa de um tempo para fazer a leitura.
  // Nao leia mais que uma vez a cada 2 segundos (2000 ms).
  delay(2000);

  // Le a Umidade (h)
  float h = dht.readHumidity();
  // Le a Temperatura (t) em Celsius
  float t = dht.readTemperature(); 

  // Checa se alguma leitura falhou (muito importante!)
  if (isnan(h) || isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("Falha na Leitura");
    delay(1000);
    lcd.clear();
    return; // Sai do loop e tenta novamente na proxima iteracao
  }

  // Imprime os valores no Monitor 
  lcd.setCursor(0, 0);
  lcd.print("Umidade: ");
  lcd.print(h);
  lcd.print(" %\t");
  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(t);
  lcd.print(" *C");
  delay(2000);
  lcd.clear();
}
