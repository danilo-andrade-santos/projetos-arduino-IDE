#include <Servo.h> // Importa a biblioteca padrão para servos

Servo servo1; // Objeto para o primeiro servo
Servo servo2; // Objeto para o segundo servo

int pinoServo1 = 9;  // Pino do primeiro servo
int pinoServo2 = 10; // Pino do segundo servo

void setup() {
  Serial.begin(9600);
  
  // Conecta os servos aos respectivos pinos
  servo1.attach(pinoServo1); 
  servo2.attach(pinoServo2); 
  
  Serial.println("Servos inicializados nos pinos 9 e 10.");
}

void loop() {
  Serial.println("Movimento: Servo 1 (0 -> 180) | Servo 2 (180 -> 0)");
  
  // Varredura de 0 até 180 graus
  for (int x = 10; x <= 170; x++) {
    servo1.write(x);           // Servo 1 assume o ângulo atual (x)
    servo2.write(180 - x);     // Servo 2 assume o ângulo inverso (180 - x)
    delay(15);                 // Pequena pausa para dar tempo do motor se mover fisicamente
  }

  delay(1000); // Aguarda 1 segundo na posição final

  Serial.println("Movimento: Servo 1 (180 -> 0) | Servo 2 (0 -> 180)");
  
  // Varredura reversa de 180 até 0 graus
  for (int x = 170; x >= 10; x--) {
    servo1.write(x);           // Servo 1 assume o ângulo atual (x)
    servo2.write(180 - x);     // Servo 2 assume o ângulo inverso (180 - x)
    delay(15);
  }

  delay(1000); // Aguarda 1 segundo antes de reiniciar o ciclo
}
