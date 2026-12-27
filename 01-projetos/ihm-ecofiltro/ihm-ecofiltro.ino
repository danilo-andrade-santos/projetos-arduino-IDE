#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

enum estados {
  HOME,
  SENSORES,
  ECODADOS,
  OPERACAO,
  REDE,
  MANUTENCAO
};
estados estadoAtual = HOME; 
estados estadoAnterior = HOME; 

int estadoB = 0;
int estadoAnteriorB = 0;
bool contar = false;
bool contarOP = false;
unsigned long tempoInicial = 0;
unsigned long tempoInicialOP = 0;
bool modo = 0;
bool acaoLongaExecutada = false;

void setup() {
  pinMode(2, OUTPUT);
  pinMode(3, INPUT);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("    Projeto 1:");
  lcd.setCursor(0, 1);
  lcd.print("    ECOfiltro ");
  delay(2000);
  lcd.clear();
}

void loop() {
  unsigned long m = millis() / 1000;
  int horas = m / 3600;
  int minutos = (m % 3600) / 60;

  estadoB = digitalRead(3);

  switch(estadoAtual){
    case HOME:
      contar = false;
      lcd.setCursor(0, 0);
      lcd.print(horas);
      lcd.print(F("h"));
      lcd.print(minutos);
      lcd.print(F("min"));
      lcd.print(F("   "));
      lcd.print(F("21:32  "));
      lcd.setCursor(0, 1);
      lcd.print("Proj. ECOfiltro ");
      if ((estadoB != estadoAnteriorB) && (estadoB == LOW)) {
        estadoAtual = SENSORES; 
        delay(100);
        contar = true;
      }
      break;
      
    case SENSORES:
      lcd.setCursor(0, 0);
      lcd.print("Nivel Agua: 70% ");
      lcd.setCursor(0, 1);
      lcd.print("Vazao: 8l/min   ");
      if ((estadoB != estadoAnteriorB) && (estadoB == LOW)) {
        estadoAtual = ECODADOS; 
        delay(100);
        contar = true;
      }
      if(contar) {
        tempoInicial = millis(); 
        contar = false;
      }
      if(millis() - tempoInicial >= 120000) {
        estadoAtual = HOME;
        contar = false;
      }
      break;
      
    case ECODADOS:
      lcd.setCursor(0, 0);
      lcd.print("Filtrados: 30l  ");
      lcd.setCursor(0, 1);
      lcd.print("Microplas.: 30g ");
      if ((estadoB != estadoAnteriorB) && (estadoB == LOW)) {
        estadoAtual = OPERACAO; 
        delay(100);
        contar = true;
      }
      if(contar) {
        tempoInicial = millis(); 
        contar = false;
      }
      if(millis() - tempoInicial >= 120000) {
        estadoAtual = HOME;
        contar = false;
      }
      break;
      
    case OPERACAO:
      lcd.setCursor(0, 0);
      lcd.print("Modo Trabalho:  ");
      if (modo) {
        lcd.setCursor(0, 1);
        lcd.print("  Simultaneo    ");
      } else {
        lcd.setCursor(0, 1);
        lcd.print("  Intercalado   ");
      }
      
      if (estadoB == HIGH && estadoAnteriorB == LOW) {
        tempoInicialOP = millis();  
        acaoLongaExecutada = false; 
      }

      if (estadoB == HIGH && estadoAnteriorB == HIGH) {
        if (millis() - tempoInicialOP >= 2000 && !acaoLongaExecutada) {
          modo = !modo;               
          acaoLongaExecutada = true;  
        }
      }

      if (estadoB == LOW && estadoAnteriorB == HIGH) {
        if (millis() - tempoInicialOP < 1000 && !acaoLongaExecutada) {
          estadoAtual = REDE; 
          delay(100);         
          contar = true;
        }
      }
      
      if(contar) {
        tempoInicial = millis(); 
        contar = false;
      }
      if(millis() - tempoInicial >= 120000) {
        estadoAtual = HOME;
        contar = false;
      }
      break;
      
    case REDE:
      lcd.setCursor(0, 0);
      lcd.print("REDE:ECOfiltro26");
      lcd.setCursor(0, 1);
      lcd.print("Senha: 123456   ");
      if ((estadoB != estadoAnteriorB) && (estadoB == LOW)) {
        estadoAtual = MANUTENCAO; 
        delay(100);
        contar = true;
      }
      if(contar) {
        tempoInicial = millis(); 
        contar = false;
      }
      if(millis() - tempoInicial >= 120000) {
        estadoAtual = HOME;
        contar = false;
      }
      break;
      
    case MANUTENCAO:
      lcd.setCursor(0, 0);
      lcd.print("desgaste: 15%   ");
      lcd.setCursor(0, 1);
      lcd.print("ERROS: Nenhum   ");
      if ((estadoB != estadoAnteriorB) && (estadoB == LOW)) {
        estadoAtual = HOME; 
        delay(100);
        contar = true;
      }
      if(contar) {
        tempoInicial = millis(); 
        contar = false;
      }
      if(millis() - tempoInicial >= 120000) {
        estadoAtual = HOME;
        contar = false;
      }
      break;
      
    default:
      break;
  }

  if (estadoAtual != estadoAnterior){
    lcd.clear();
  }
  
  estadoAnterior = estadoAtual;
  estadoAnteriorB = estadoB;
}
