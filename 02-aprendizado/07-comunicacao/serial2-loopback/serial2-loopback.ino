#define PINO_RX 32
#define PINO_TX 33

void setup() {
  Serial.begin(115200);
  
  // Aqui esta a mudanca: Inicializando a Serial2 forçada nos pinos 32 e 33
  Serial2.begin(9600, SERIAL_8N1, PINO_RX, PINO_TX);
  
  delay(1000);
  Serial.println("===========================================");
  Serial.println("--- Iniciando Teste Loopback na Serial2 ---");
  Serial.println("===========================================");
}

void loop() {
  Serial2.print("TESTE"); // O pino 33 envia o dado usando a Serial2
  delay(100);             // Espera um pouco

  if (Serial2.available()) {
    String resposta = Serial2.readString(); // O pino 32 recebe o dado
    Serial.println("SUCESSO SERIAL2! A porta esta viva e comunicou: " + resposta);
  } else {
    Serial.println("ERRO SERIAL2! A porta esta morta, mesmo nos pinos bons.");
  }
  delay(2000);
}
