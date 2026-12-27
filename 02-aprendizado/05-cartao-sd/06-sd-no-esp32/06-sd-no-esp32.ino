#include "FS.h"
#include "SD.h"
#include "SPI.h"

// Definimos o pino CS como o GPIO 5
#define PIN_CS 5

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando os testes do Cartao MicroSD...");

  // 1. Inicializa o cartão de memória no pino CS 5
  if (!SD.begin(PIN_CS)) {
    Serial.println("ERRO: Falha ao iniciar o cartao MicroSD!");
    Serial.println("Verifique os fios e se o cartao esta em FAT32.");
    return;
  }
  Serial.println("Cartao MicroSD detectado com sucesso!");

  // 2. CRIA E ESCREVE NO ARQUIVO
  Serial.println("Criando o arquivo /teste.txt...");
  
  // Abre o arquivo para escrita (FILE_WRITE). O '/' no inicio indica a raiz do cartao.
  File arquivoGravar = SD.open("/teste.txt", FILE_WRITE);

  if (arquivoGravar) {
    Serial.println("Escrevendo os dados dentro do arquivo...");
    
    // Escreve as linhas dentro do documento
    arquivoGravar.println("--- RELATORIO DO ESP32 ---");
    arquivoGravar.println("Ola! Se voce esta lendo isso no celular,");
    arquivoGravar.println("significa que o teste deu 100% certo! 🎉");
    arquivoGravar.println("--------------------------");
    
    // Importante: SEMPRE feche o arquivo para salvar os dados fisicamente!
    arquivoGravar.close();
    Serial.println("Arquivo gravado e fechado com sucesso!");
  } else {
    Serial.println("Erro ao abrir o arquivo para gravação!");
  }

  Serial.println("\n--- FIM DO TESTE ---");
  Serial.println("Agora voce ja pode desligar o ESP32, tirar o cartao e colocar no celular!");
}

void loop() {
  // Deixamos o loop vazio porque o teste so precisa rodar uma vez no setup
}
