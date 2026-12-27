#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);          // LCD de 16 colunas, 2 linhas
  lcd.clear();               // Limpa a tela
  lcd.setCursor(0, 0);       // Coluna 0, linha 0
  lcd.print("Hello, World!"); // Escreve a primeira linha
  delay(2000);               // Espera 2 segundos
}

void loop() {
  // Exemplo simples: contador que atualiza na segunda linha
  static unsigned long contador = 0;

  lcd.setCursor(0, 1);      // Linha 1 (segunda linha)
  lcd.print("Contador: ");  
  lcd.print(contador);      // Mostra o valor
  lcd.print("   ");         // Apaga dígitos extras

  contador++;               // Incrementa
  delay(1000);              // Atualiza a cada 1 segundo
}
