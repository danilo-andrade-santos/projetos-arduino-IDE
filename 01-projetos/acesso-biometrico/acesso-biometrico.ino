#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

// Configura a comunicação serial nos pinos 2 (RX) e 3 (TX)
// O TX do sensor vai no pino 2 do Arduino. O RX do sensor vai no pino 3.
SoftwareSerial mySerial(2, 3);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void setup() {
  Serial.begin(9600);
  while (!Serial); // Aguarda a abertura do monitor serial
  delay(1000);
  
  // Configura o LED interno do Arduino como Saída
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW); // Garante que começa apagado

  Serial.println("\n\nInicializando Sensor de Digital...");

  // Taxa de transmissão padrão do DY50 / AS608 é 57600
  finger.begin(57600);
  
  if (finger.verifyPassword()) {
    Serial.println("Sensor de digital encontrado com sucesso!");
  } else {
    Serial.println("ERRO: Sensor não encontrado. Verifique a fiação.");
    while (1) { delay(1); }
  }

  // Exibe informações do sensor no monitor serial
  finger.getParameters();
  Serial.print("Capacidade de armazenamento: "); Serial.println(finger.capacity);
}

void loop() {
  getFingerprintID();
  delay(50); // Pequena pausa entre as leituras
}

// Função que faz a leitura e validação da digital
int getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK)  return p; // Nenhum dedo encostado ou erro de leitura

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return p; // Erro ao converter a imagem

  p = finger.fingerFastSearch();
  if (p == FINGERPRINT_OK) {
    // DIGITAL ENCONTRADA COM SUCESSO!
    Serial.print("Digital Encontrada! ID #"); Serial.print(finger.fingerID);
    Serial.print(" com precisão de "); Serial.println(finger.confidence);
    
    // Liga o LED interno do Arduino
    digitalWrite(LED_BUILTIN, HIGH);
    Serial.println("LED Aceso! Acesso Liberado.");
    
    delay(3000); // Mantém o LED aceso por 3 segundos
    
    digitalWrite(LED_BUILTIN, LOW); // Apaga o LED
    Serial.println("LED Apagado. Aguardando próximo dedo...");
    
    return finger.fingerID;
  } else if (p == FINGERPRINT_NOTFOUND) {
    // DIGITAL INVÁLIDA / NÃO CADASTRADA
    Serial.println("Digital NÃO cadastrada! Acesso negado.");
    return p;
  } else {
    Serial.println("Erro ao procurar no banco de dados.");
    return p;
  }
}
