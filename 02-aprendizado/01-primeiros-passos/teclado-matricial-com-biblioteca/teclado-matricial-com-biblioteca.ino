#include <Keypad.h> // 1. Inclui a biblioteca Keypad

// --- CONFIGURACAO DO TECLADO (4 Linhas x 3 Colunas) ---
const byte ROWS = 4; // Quatro linhas
const byte COLS = 3; // Tres colunas

// 2. Mapeamento das teclas (define o que cada intercessao representa)
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'} 
};

// 3. Define os pinos do Arduino conectados as LINHAS (R1, R2, R3, R4)
// Pinos digitais 2, 3, 4, 5
byte rowPins[ROWS] = {2, 3, 4, 5}; 

// 4. Define os pinos do Arduino conectados as COLUNAS (C1, C2, C3)
// Pinos digitais 6, 7, 8
byte colPins[COLS] = {6, 7, 8}; 

// 5. Cria o objeto keypad, que junta todas as configuracoes
Keypad customKeypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS); 

void setup() {
  Serial.begin(9600);
  Serial.println("Teclado Matricial 4x3 - Ativo (Pinos atualizados)");
  Serial.println("Pressione uma tecla para ver o resultado.");
}

void loop() {
  // 6. Tenta obter a tecla pressionada
  char customKey = customKeypad.getKey();

  // Se o valor de customKey nao for zero, uma tecla foi pressionada.
  if (customKey) {
    Serial.print("Tecla Pressionada: ");
    Serial.println(customKey);
  }
}
