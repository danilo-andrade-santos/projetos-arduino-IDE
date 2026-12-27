#include <SPI.h>
#include <SD.h>

const int pinoCS = 4;
File meuArquivo;

void setup() {
  Serial.begin(9600);
  
  if (!SD.begin(pinoCS)) {
    Serial.println("Falha no SD!");
    return;
  }

  // 1. CRIANDO A TABELA EXATAMENTE IGUAL À SUA FOTO
  if (!SD.exists("coluna.csv")) {
    meuArquivo = SD.open("coluna.csv", FILE_WRITE);
    if (meuArquivo) {
      meuArquivo.println(";Dados"); // Cabeçalho (Coluna 1 vazia; Coluna 2 Dados)
      meuArquivo.println("N1;150");  // Linha 1
      meuArquivo.println("N2;520");  // Linha 2
      meuArquivo.println("N3;1200"); // Linha 3
      meuArquivo.println("N4;2050"); // Linha 4
      meuArquivo.println("N5;5100"); // Linha 5
      meuArquivo.close();
      Serial.println("Tabela da foto criada!");
    }
  }

  // 2. LENDO OS DADOS DESVIANDO DO PERIGO
  meuArquivo = SD.open("coluna.csv", FILE_READ);

  if (meuArquivo) {
    Serial.println("\n--- INICIO DA LEITURA PROFISSIONAL ---");

    // Pula a primeira linha inteira (o cabeçalho ";Dados")
    meuArquivo.readStringUntil('\n');

    // Enquanto houver dados na tabela...
    while (meuArquivo.available()) {
      // Limpa o "N1;" da frente
      meuArquivo.readStringUntil(';');

      // --- A DEFESA CONTRA O GHOST ZERO ---
      // Dá uma espiadinha. Se o arquivo acabou na linha em branco do LibreOffice, sai do loop!
      if (meuArquivo.peek() == -1) {
        break; 
      }

      // Se não acabou, lê o número real normalmente
      int valorReal = meuArquivo.parseInt();
      
      Serial.print("Dado extraido com sucesso: ");
      Serial.println(valorReal);
    }

    meuArquivo.close();
    Serial.println("--- FIM DA LEITURA ---");
        
  } else {
    Serial.println("Erro ao abrir dados.csv");
  }
}

void loop() {
  // Vazio
}
