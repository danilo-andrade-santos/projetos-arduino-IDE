#include <ESP32Servo.h>

Servo meuServo;

const int PINO_SERVO = 18;    // GPIO do sinal do servo (laranja/amarelo)
const int PULSO_MIN  = 500;   // µs correspondente a 0°
const int PULSO_MAX  = 2400;  // µs correspondente a 180°
const int ATRASO_MS  = 15;    // tempo entre cada grau (menor = mais rápido)

void setup() {
  // Reserva os timers de PWM do ESP32
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  meuServo.setPeriodHertz(50);  // servos analógicos padrão: 50 Hz
  meuServo.attach(PINO_SERVO, PULSO_MIN, PULSO_MAX);
}

void loop() {
  // Vai de 0° até 180°
  for (int angulo = 0; angulo <= 180; angulo++) {
    meuServo.write(angulo);
    delay(ATRASO_MS);
  }

  delay(500);

  // Volta de 180° até 0°
  for (int angulo = 180; angulo >= 0; angulo--) {
    meuServo.write(angulo);
    delay(ATRASO_MS);
  }
}
