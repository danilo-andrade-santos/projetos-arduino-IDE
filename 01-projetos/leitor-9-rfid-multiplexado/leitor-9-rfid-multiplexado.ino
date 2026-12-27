#include <SPI.h>
#include <MFRC522.h>

// ---------- Pinos ----------
#define PIN_EN        33                    // EN/INH do CD4067 = SS (ativo em baixo)
const uint8_t PIN_S[4] = {25, 26, 27, 14};  // S0, S1, S2, S3
#define PIN_SCK       18
#define PIN_MISO      19
#define PIN_MOSI      23

#define NUM_LEITORES  9

// RST dos módulos fica fixo em 3,3 V, então não passamos pino de reset
MFRC522 rfid(PIN_EN, MFRC522::UNUSED_PIN);

void selecionaLeitor(uint8_t canal) {
  digitalWrite(PIN_EN, HIGH);                       // desconecta todos antes de trocar
  for (uint8_t i = 0; i < 4; i++) {
    digitalWrite(PIN_S[i], (canal >> i) & 0x01);
  }
  delayMicroseconds(10);                            // tempo de acomodação do mux
}

void setup() {
  Serial.begin(115200);
  delay(500);

  for (uint8_t i = 0; i < 4; i++) pinMode(PIN_S[i], OUTPUT);
  pinMode(PIN_EN, OUTPUT);
  digitalWrite(PIN_EN, HIGH);

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI);

  Serial.println("Iniciando leitores...");
  for (uint8_t i = 0; i < NUM_LEITORES; i++) {
    selecionaLeitor(i);
    rfid.PCD_Init();
    byte versao = rfid.PCD_ReadRegister(MFRC522::VersionReg);
    Serial.print("Leitor ");
    Serial.print(i);
    Serial.print(": versao 0x");
    Serial.print(versao, HEX);
    if (versao == 0x00 || versao == 0xFF) Serial.print("  <-- SEM RESPOSTA, confira a ligacao");
    Serial.println();
  }
  Serial.println("Pronto. Aproxime uma tag de qualquer leitor.");
}

void loop() {
  for (uint8_t i = 0; i < NUM_LEITORES; i++) {
    selecionaLeitor(i);

    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
      Serial.print("Leitor ");
      Serial.print(i);
      Serial.print(" -> ID: ");
      for (byte b = 0; b < rfid.uid.size; b++) {
        if (rfid.uid.uidByte[b] < 0x10) Serial.print("0");
        Serial.print(rfid.uid.uidByte[b], HEX);
        if (b < rfid.uid.size - 1) Serial.print(":");
      }
      Serial.println();

      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
    }
  }
  digitalWrite(PIN_EN, HIGH);   // deixa todos desselecionados entre varreduras
}
