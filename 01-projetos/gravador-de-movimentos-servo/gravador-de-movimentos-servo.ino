#include <Servo.h>
Servo servo1; // Objeto para o primeiro servo

bool estadoA = false;
bool estadoAnteriorA = false;
bool estadoB = false;
bool estadoAnteriorB = false;
bool estadoC = false;
bool estadoAnteriorC = false;
byte cont = 0;
unsigned long temp = 0;
unsigned long temp2 = 0;
unsigned long temp3 = 0;
unsigned long tempEstado = 0;
int dif = 0;
byte action = 0;
byte actionAnterior = 0;
byte pos[500];
int local = 0;

void setup() {
  // put your setup code here, to run once:
  servo1.attach(10); 
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP); // SW
  pinMode(3, INPUT);        // DT
  pinMode(4, INPUT);        // CLK
  pinMode(13, OUTPUT);

}

void loop() {

  estadoA = digitalRead(3);
  estadoB = digitalRead(4);
  estadoC = !digitalRead(2);

  // put your main code here, to run repeatedly:
  if (digitalRead(2) == LOW) {
    if (millis() >= temp2){
      temp2 = millis() + 1000;
      digitalWrite(13, HIGH);
    } else if (millis() >= temp2 - 750) {
      digitalWrite(13, LOW);
    }
  } else {
    digitalWrite(13, LOW);
  }

  if (estadoC != estadoAnteriorC) {
    if (estadoC == HIGH){
      tempEstado = millis();
    } else {
      dif = millis() - tempEstado;
      if (dif <= 500) {
        if (actionAnterior == 2){
          action = 0;
          Serial.println("-----------Gravação Concluida-------------");
        } else {
          action = 1;
          Serial.println("-----------Modo Reprodução de Gravação-------------");
        }
      } else if (dif <= 2000) {
        Serial.println("-----------Modo Gravação (Periodo Máximo 25 segundos)-------------");
        // Sintaxe: memset(nome_do_vetor, valor_para_preencher, tamanho_em_bytes);
        memset(pos, 0, sizeof(pos));
        local = 0;
        action = 2;
      } else {
        Serial.println("-----------Gravação Anterior Apagada-------------");
        action = 0;

        // Sintaxe: memset(nome_do_vetor, valor_para_preencher, tamanho_em_bytes);
        memset(pos, 0, sizeof(pos));
      }
    }
  }


  switch (action) {
    case 0:
      if (estadoA != estadoAnteriorA && estadoA != estadoB) {
        if (cont <= 0){
          cont = 0;
        } else {
          cont -= 5;
          servo1.write(cont);
          delay(10);
        }
      }

      if (estadoB != estadoAnteriorB && estadoB != estadoA) {
        if (cont >= 180){
          cont = 180;
        } else {
          cont += 5;
          servo1.write(cont);
          delay(10);
        }
      }
      break;
    case 1:
      for (int i = 0; i <= 499; i++){
        if (pos[i] != 0){
          servo1.write(pos[i]);
          delay(25);
        } else {
          action = 0;
          break;
        }
      }
      break;
    case 2:
      if (estadoA != estadoAnteriorA && estadoA != estadoB) {
        if (cont <= 0){
          cont = 0;
        } else {
          cont -= 5;
          servo1.write(cont);
          delay(10);
        }
      }

      if (estadoB != estadoAnteriorB && estadoB != estadoA) {
        if (cont >= 180){
          cont = 180;
        } else {
          cont += 5;
          servo1.write(cont);
          delay(10);
        }
      }

      if (millis() >= temp3){
        temp3 = millis() + 50;
        if (local > 499){
          break;
        } else {
          pos[local] = (cont == 0 ? 1 : cont);
          local++;
        }
      }
      break;
    default:
      break;
  }



















  if (millis() >= temp){
    temp = millis() + 2000;
    Serial.println(cont);
    Serial.println(action);
  }






  actionAnterior = action;
  estadoAnteriorC = estadoC;
  estadoAnteriorB = estadoB;
  estadoAnteriorA = estadoA;
}
