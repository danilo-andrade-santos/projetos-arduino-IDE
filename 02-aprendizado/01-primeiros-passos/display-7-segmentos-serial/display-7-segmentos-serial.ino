#include <Arduino.h> // Garante que os tipos básicos do Arduino sejam reconhecidos
String Entrada = "";
int W, led1=3, led2=4, led3=5, led4=9, led5=6, led6=7, led7=2;
bool mensagemExibida = false; // Variável para controlar a exibição da mensagem
void setup() {
    Serial.begin(9600);
    Serial.println("Digite um número inteiro e pressione Enter:");

    pinMode(2, OUTPUT);
    pinMode(3, OUTPUT);
    pinMode(4, OUTPUT);
    pinMode(5, OUTPUT);
    pinMode(6, OUTPUT);
    pinMode(7, OUTPUT);
    pinMode(8, OUTPUT);
    pinMode(9, OUTPUT);
}

void loop() {
    if (Serial.available() > 0) {
        Entrada = Serial.readStringUntil('\n');
        W = Entrada.toInt();
        mensagemExibida = false; // Reseta a variável para permitir nova exibição

        if (W >= 0 && W <= 9) {
            // Apaga todos os LEDs antes de acender os corretos
            digitalWrite(led1, LOW);
            digitalWrite(led2, LOW);
            digitalWrite(led3, LOW);
            digitalWrite(led4, LOW);
            digitalWrite(led5, LOW);
            digitalWrite(led6, LOW);
            digitalWrite(led7, LOW);

            // Acende os LEDs conforme o número digitado
            if (W == 0) {
                digitalWrite(led1, HIGH);
                digitalWrite(led2, HIGH);
                digitalWrite(led3, HIGH);
                digitalWrite(led4, HIGH);
                digitalWrite(led5, HIGH);
                digitalWrite(led6, HIGH);
            } else if (W == 1) {
                digitalWrite(led3, HIGH);
                digitalWrite(led4, HIGH);
            } else if (W == 2) {
                digitalWrite(led2, HIGH);
                digitalWrite(led3, HIGH);
                digitalWrite(led5, HIGH);
                digitalWrite(led6, HIGH);
                digitalWrite(led7, HIGH);
            } else if (W == 3) {
                digitalWrite(led2, HIGH);
                digitalWrite(led3, HIGH);
                digitalWrite(led4, HIGH);
                digitalWrite(led5, HIGH);
                digitalWrite(led7, HIGH);
            } else if (W == 4) {
                digitalWrite(led1, HIGH);
                digitalWrite(led3, HIGH);
                digitalWrite(led4, HIGH);
                digitalWrite(led7, HIGH);
            } else if (W == 5) {
                digitalWrite(led1, HIGH);
                digitalWrite(led2, HIGH);
                digitalWrite(led4, HIGH);
                digitalWrite(led5, HIGH);
                digitalWrite(led7, HIGH);
            } else if (W == 6) {
                digitalWrite(led1, HIGH);
                digitalWrite(led2, HIGH);
                digitalWrite(led4, HIGH);
                digitalWrite(led5, HIGH);
                digitalWrite(led6, HIGH);
                digitalWrite(led7, HIGH);
            } else if (W == 7) {
                digitalWrite(led2, HIGH);
                digitalWrite(led3, HIGH);
                digitalWrite(led4, HIGH);
            } else if (W == 8) {
                digitalWrite(led1, HIGH);
                digitalWrite(led2, HIGH);
                digitalWrite(led3, HIGH);
                digitalWrite(led4, HIGH);
                digitalWrite(led5, HIGH);
                digitalWrite(led6, HIGH);
                digitalWrite(led7, HIGH);
            } else if (W == 9) {
                digitalWrite(led1, HIGH);
                digitalWrite(led2, HIGH);
                digitalWrite(led3, HIGH);
                digitalWrite(led4, HIGH);
                digitalWrite(led5, HIGH);
                digitalWrite(led7, HIGH);
            }
        } else {
            if (!mensagemExibida) { // Exibe a mensagem apenas uma vez
                Serial.println("Os números devem estar entre 0 e 9, que são as capacidades do 7 segmentos.");
                mensagemExibida = true; // Marca que a mensagem já foi exibida
            }
        }
    }
}
