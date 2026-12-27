void setup() {

Serial.begin(115200);
}

void loop() {

float soma_x = 0;

for (int i = 0; i<10; i++){
  float queda_y = analogRead(A0) * 3.3 / 4095; // queda em Rfixo
  float i_sistema = queda_y / 2420.0;
  float queda_rx = 3.3 - queda_y;
  float x = queda_rx / i_sistema;
  soma_x = soma_x + x;
  delay(200);
}
float rx = soma_x/10;
Serial.print("----------");
Serial.print("Valor da resistencia: ");
Serial.print(rx);
Serial.print(" ohms");
Serial.println("----------");
delay(200);
}
