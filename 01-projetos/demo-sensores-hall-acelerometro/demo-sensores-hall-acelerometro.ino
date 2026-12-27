#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <avr/wdt.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// Cria o objeto do acelerômetro
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

LiquidCrystal_I2C lcd(0x27, 16, 2);

int estadoAtualB = 0, estadoAnteriorB = 0;
int umaVez = 0;

enum estado {efeitoHALL, acelerometro};

estado estadoAtual = efeitoHALL;

int analise = 1;

void setup() {
  // Inicia o LCD primeiro para acordar o barramento I2C
  lcd.init();
  lcd.backlight();

  // Inicia o acelerômetro (Correção!)
  accel.begin();
  accel.setRange(ADXL345_RANGE_2_G);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Teste LCD I2C");
  lcd.setCursor(0, 1);
  lcd.print("Arduino NANO");
  delay(2000);
  lcd.clear();

  pinMode(2, OUTPUT);
  pinMode(4, INPUT_PULLUP);
  pinMode(3, OUTPUT);
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);
}

void loop() {
  estadoAtualB = !(digitalRead(4));

  // Removido o lcd.clear() daqui para não travar a comunicação (Correção!)
  if (digitalRead(4) == LOW){ // Led + Buzzer quando botão pressionado
    digitalWrite(2, HIGH);
    digitalWrite(3, HIGH);
  } else {
    digitalWrite(2, LOW);
    digitalWrite(3, LOW);
  }

  if (umaVez == false){ // Apresenta a Primeiro Momento o sensor de eixo analógico
    if (estadoAtualB == estadoAnteriorB){
      testeAN();
    } else {
      delay(200);
      lcd.clear();
      umaVez = true;
    }
  }

  if (umaVez == true){ // Se a demonstração do analógico já aconteceu

    switch(estadoAtual){
      case efeitoHALL:

        if (analise == false){
          lcd.setCursor(0, 0);
          lcd.print("    Sensor    >");
          lcd.setCursor(0, 1);
          lcd.print("  Efeito Hall   ");
          if (analogRead(A0) < 50){
            delay(100);
            estadoAtual = acelerometro;
          }
          if (estadoAtualB != estadoAnteriorB && estadoAtualB == HIGH){
            analise = true;
            lcd.clear(); // Limpa a tela uma única vez ao mudar de modo
          }
        } else { // analise == true
          aprHALL();
          if (estadoAtualB != estadoAnteriorB && estadoAtualB == HIGH){
            analise = false;
            lcd.clear(); // Limpa a tela uma única vez ao voltar pro menu
          }
        }
        break;
      case acelerometro:
        if (analise == false){
          lcd.setCursor(0, 0);
          lcd.print("<    Sensor     ");
          lcd.setCursor(0, 1);
          lcd.print("  Acelerometro  ");
          if (analogRead(A0) > 980){
            delay(100);
            estadoAtual = efeitoHALL;
          }
          if (estadoAtualB != estadoAnteriorB && estadoAtualB == HIGH){
            analise = true;
            lcd.clear();
          }
        } else { // analise == true
          aprACELEROMETRO();
          if (estadoAtualB != estadoAnteriorB && estadoAtualB == HIGH){
            analise = false;
            lcd.clear();
          }
        }
        break;
      default:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Falha no Codigo");
        lcd.setCursor(0, 1);
        lcd.print("'estadoAtual'");
        // wdt_enable(WDTO_15MS); // Reseta Arduino
        break;
    }
  }
  estadoAnteriorB = estadoAtualB;
}


void aprHALL() {
  // Cria o cronômetro igual fizemos no acelerômetro
  static unsigned long tempoUltimoUpdate = 0;

  // Atualiza a tela a cada 500ms (meio segundo)
  if (millis() - tempoUltimoUpdate >= 500) {
    tempoUltimoUpdate = millis();

    // Faz as leituras dos pinos que você conectou
    int valorAnalogico = analogRead(A2); 
    int valorDigital = digitalRead(5);   

    // Linha 0 do LCD: Mostra a leitura Analógica (Força)
    lcd.setCursor(0, 0);
    lcd.print("Forca: ");
    lcd.print(valorAnalogico);
    lcd.print("       "); // Espaços para limpar números antigos

    // Linha 1 do LCD: Mostra a leitura Digital (Alarme de presença)
    lcd.setCursor(0, 1);
    
    // A maioria desses módulos aciona o nível LOW (0) quando o ímã chega perto
    if (valorDigital == LOW) { 
      lcd.print("Ima: DETECTADO! ");
    } else {
      lcd.print("Ima: Longe...   ");
    }
  }
}

void aprACELEROMETRO() {
  static unsigned long tempoUltimoUpdate = 0;

  // 1000ms = 1 segundo. É a "lerdesa" ideal para leitura humana.
  if (millis() - tempoUltimoUpdate >= 1000) {
    tempoUltimoUpdate = millis();

    sensors_event_t event; 
    accel.getEvent(&event);

    // Linha 0: Z e X lado a lado
    lcd.setCursor(0, 0);
    lcd.print("Z:");
    lcd.print(event.acceleration.z, 1); // ", 1" limita a uma casa decimal
    lcd.print("  X:");
    lcd.print(event.acceleration.x, 1);
    lcd.print("    "); // Limpa qualquer resto de número anterior

    // Linha 1: Y sozinho
    lcd.setCursor(0, 1);
    lcd.print("Y:");
    lcd.print(event.acceleration.y, 1);
    lcd.print("             "); // Limpa o resto da linha
  }
}


void testeAN() {
  lcd.setCursor(0, 0);
  lcd.print("<   VRX:");
  lcd.print(analogRead(A1));
  lcd.print("   ");
  lcd.setCursor(0, 1);
  lcd.print("<   VRY:");
  lcd.print(analogRead(A0));
  lcd.print("   ");
  lcd.setCursor(15, 1);
  lcd.print(">");
  lcd.setCursor(15, 0);
  lcd.print(">");
}
