#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Definindo os pinos que escolhemos para o SDA e o RST
#define SS_PIN 10  // Pino SDA
#define RST_PIN 9  // Pino Reset

// Cria o objeto "rfid" informando os pinos
MFRC522 rfid(SS_PIN, RST_PIN);

String idLido;
int intIdLido;
int seg = 0;
int min = 0;
unsigned long millisPosterior = 0;
bool estado = true;

void setup() {

  lcd.init();
  lcd.backlight();

  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);
  pinMode(3, INPUT);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Teste LCD I2C");
  lcd.setCursor(0, 1);
  lcd.print("Arduino UNO");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Aproxime Sua Tag");
  lcd.setCursor(0, 1);
  lcd.print("Config. Banho");

  Serial.begin(9600); // Inicia o Monitor Serial no computador
  SPI.begin();        // Inicia o barramento de comunicação SPI
  rfid.PCD_Init();    // Liga e configura o módulo RFID

  Serial.println("Tudo pronto! Aproxime sua tag (cartão ou chaveiro)...");
}

void loop() {
  // 1. O módulo pergunta: "Tem alguma tag nova encostada aqui?"
  if (!rfid.PICC_IsNewCardPresent()) {
    return; // Se não tiver, ele para por aqui e recomeça o loop
  }

  // 2. Se tiver tag, ele diz: "Deixa eu ler o número de série dela!"
  if (!rfid.PICC_ReadCardSerial()) {
    return; // Se der erro na leitura, ele recomeça
  }

  // 3. Mostra o código único (UID) no Monitor Serial
  Serial.print("ID da sua tag: ");
  
  // O ID da tag vem em "pedaços" (bytes), esse 'for' junta tudo e imprime em formato Hexadecimal
  for (byte i = 0; i < rfid.uid.size; i++) {
    idLido += rfid.uid.uidByte[i];
  }

  Serial.print(idLido); // Pula uma linha

  if (idLido == "12969168137") {
    lcd.backlight();
    Serial.print(" Acesso: Pais");
    
    lcd.setCursor(0, 0);
    lcd.print("Acesso: Pais        ");
    lcd.setCursor(0, 1);
    lcd.print("Tempo: 2 Min      ");
    delay(3000);

    acessoPais();

  } else if (idLido == "181502627") {
    lcd.backlight();
    Serial.print(" Acesso: Filhos");

    lcd.setCursor(0, 0);
    lcd.print("Acesso: Filhos        ");
    lcd.setCursor(0, 1);
    lcd.print("Tempo: 1 Min      ");
    delay(3000);

    acessoFilhos();

  } else if (idLido == "92492463") {

    estado = !estado;

    if (estado){
      cancelar();
    } else {
      lcd.backlight();
      lcd.setCursor(0, 0);
      lcd.print("Aproxime Sua Tag   ");
      lcd.setCursor(0, 1);
      lcd.print("Config. Banho      ");
    }


  } else {
    Serial.print(" Acesso: Não Reconhecido");

    lcd.setCursor(0, 0);
    lcd.print("Acesso: Negado        ");
    lcd.setCursor(0, 1);
    lcd.print("Tempo: 0 Min      ");
    delay(1000);
    lcd.clear();

  }

  Serial.println(); // Pula uma linha
  idLido = "";

  // Dá uma pausa de 1 segundo para não floodar a tela lendo a mesma tag 1000 vezes por segundo
  delay(1000);
}

void acessoFilhos() {

  digitalWrite(2, LOW);
  seg = 0;
  min = 0;

  while (true){
    
    if (millis() >= millisPosterior) {
      millisPosterior = millis() + 1000;
      seg++;

      if ((int)(seg) >= 60){
        seg = 0;
        min++;
      }

      lcd.setCursor(0, 0);
      lcd.print(" Tempo Restante ");
      lcd.setCursor(0, 1);
      lcd.print("Tempo(1):");
  
      lcd.print(" ");
      lcd.print(min < 10 ? "0" : "");
      lcd.print(min);
      lcd.print(":");
      lcd.print(seg < 10 ? "0" : "");
      lcd.print(seg);
      lcd.print("    ");
      
    }


    if (min == 1) {
      min = 0;
      seg = 0;
      break;
    }

    if (digitalRead(3) == HIGH){
      break;
    }
  }

  digitalWrite(2, HIGH);
  lcd.setCursor(0, 0);
  lcd.print("Banho Finalizado");
  lcd.setCursor(0, 1);
  lcd.print("                 ");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("Aproxime Sua Tag    ");
  lcd.setCursor(0, 1);
  lcd.print("Config. Banho       ");

}

void acessoPais() {

  digitalWrite(2, LOW);
  seg = 0;
  min = 0;

  while (true){
    
    if (millis() >= millisPosterior) {
      millisPosterior = millis() + 1000;
      seg++;

      if ((int)(seg) >= 60){
        seg = 0;
        min++;
      }

      lcd.setCursor(0, 0);
      lcd.print(" Tempo Restante ");
      lcd.setCursor(0, 1);
      lcd.print("Tempo(2):");
  
      lcd.print(" ");
      lcd.print(min < 10 ? "0" : "");
      lcd.print(min);
      lcd.print(":");
      lcd.print(seg < 10 ? "0" : "");
      lcd.print(seg);
      lcd.print("    ");
      
    }


    if (min == 2) {
      min = 0;
      seg = 0;
      break;
    }

    if (digitalRead(3) == HIGH){
      lcd.setCursor(0, 0);
      lcd.print("Banho Cancelado    ");
      lcd.setCursor(0, 1);
      lcd.print("                  ");
      digitalWrite(2, HIGH);
      delay(700);
      break;
    }
  }

  digitalWrite(2, HIGH);
  lcd.setCursor(0, 0);
  lcd.print("Banho Finalizado");
  lcd.setCursor(0, 1);
  lcd.print("                 ");
  delay(1000);
  lcd.setCursor(0, 0);
  lcd.print("Aproxime Sua Tag  ");
  lcd.setCursor(0, 1);
  lcd.print("Config. Banho     ");

}

void cancelar() {

    lcd.backlight();
    Serial.print(" Acesso: Comando Cancelar");

    lcd.setCursor(0, 0);
    lcd.print("Comando Cancelar        ");
    lcd.setCursor(0, 1);
    lcd.print("                        ");
    delay(1000);

    lcd.clear();
    lcd.noBacklight();

}
