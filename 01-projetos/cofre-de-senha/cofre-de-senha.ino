const int senha_correta[3] = {0, 1, 0}, azul = 0, branco = 1, vermelho = 2; //senha correta é azul-branco-azul
int senha_digitada[3] = {-1,-1,-1}; // será a senha digitada pelo usuário

//A0 = botão azul, A1 = Botão branco, A2 = botão vermelho e a A5 = reset

void setup() {
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int i = 0;

  if (senha_digitada[0] < 0 || senha_digitada[1] < 0 || senha_digitada[2] < 0 || i < 3) {
    Serial.print("\n\tAguardando Senha...");
  }

  while (senha_digitada[0] < 0 || senha_digitada[1] < 0 || senha_digitada[2] < 0 || i < 3) {
    delay(10); // pequena espera
    int leituraA0 = analogRead(A0);
    int leituraA1 = analogRead(A1);
    int leituraA2 = analogRead(A2);
    int leituraA5 = analogRead(A5);

    // Debounce simples: só aceita se continuar alto por um tempo
    if (leituraA0 > 360) {
      delay(50); // debounce
      if (analogRead(A0) > 360) {
        senha_digitada[i] = azul;
        i++;
        while (analogRead(A0) > 360); // espera soltar
      }
    } else if (leituraA1 > 360) {
      delay(50);
      if (analogRead(A1) > 360) {
        senha_digitada[i] = branco;
        i++;
        while (analogRead(A1) > 360);
      }
    } else if (leituraA2 > 360) {
      delay(50);
      if (analogRead(A2) > 360) {
        senha_digitada[i] = vermelho;
        i++;
        while (analogRead(A2) > 360);
      }
    } else if (leituraA5 > 360) {
      delay(50);
      if (analogRead(A5) > 360) {
        senha_digitada[0] = -1;
        senha_digitada[1] = -1;
        senha_digitada[2] = -1;
        Serial.println("\n\t----Senha Reiniciada!!----\n");
        Serial.print("\n\tAguardando Senha...");
        while (analogRead(A5) > 360);
        i = 0;
      }
    } else {
      Serial.print(".");
    }
  }

  Serial.println("\n");
  Serial.println("\n\t----Senha Encontrada!!----\n");

  bool iguais = true;

  for (int i = 0; i < 3; i++) {
    if (senha_correta[i] != senha_digitada[i]) {
      iguais = false;
      break;
    }
  }

  if (iguais) {
    Serial.println("A Senha Esta Correta!\n");
    somAcerto();
  } else {
    Serial.println("A Senha Esta Incorreta!\n");
    somErro();
  }
}

void somAcerto() {
  tone(9, 1000, 100); delay(150);
  digitalWrite(11,HIGH); digitalWrite(12,LOW);
  tone(9, 1200, 100); delay(150);
  digitalWrite(11,LOW); digitalWrite(12,HIGH);
  tone(9, 1500, 100); delay(150);
  digitalWrite(11,HIGH); digitalWrite(12,LOW);
  delay(150);
  digitalWrite(11,LOW); digitalWrite(12,LOW);
  noTone(9);
}

void somErro() {
  tone(9, 600);
  digitalWrite(10, HIGH);
  delay(1000);
  digitalWrite(10, LOW);
  noTone(9);
}
