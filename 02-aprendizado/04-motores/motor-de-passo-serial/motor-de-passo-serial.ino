#include <AccelStepper.h>

// Pinos do ESP32 clássico (WROOM DevKit)
// TODO: confirmar que os pinos 25, 26, 27 e 14 existem na sua placa
#define IN1 16
#define IN2 17
#define IN3 18
#define IN4 19

// Ordem dos pinos: IN1, IN3, IN2, IN4
AccelStepper motor(AccelStepper::FULL4WIRE, IN1, IN3, IN2, IN4);

// Avança (ou recua, se negativo) a quantidade de passos pedida
void avancar(long passos) {
  motor.move(passos);        // soma os passos ao destino atual
  Serial.print("Avançando ");
  Serial.print(passos);
  Serial.println(" passos");
}

void setup() {
  Serial.begin(115200);
  motor.setMaxSpeed(800);        // passos/s
  motor.setAcceleration(500);    // passos/s²
  Serial.println("Digite o número de passos e envie (negativo para voltar)");
}

void loop() {
  motor.run();   // sempre chamado, executa o movimento

  // Lê o número de passos enviado pela Serial
  if (Serial.available()) {
    long passos = Serial.parseInt();
    if (passos != 0) {
      avancar(passos);
    }
  }

  // Ao terminar, solta as bobinas para não esquentar
  if (motor.distanceToGo() == 0 && motor.speed() == 0) {
    motor.disableOutputs();
  }
}
