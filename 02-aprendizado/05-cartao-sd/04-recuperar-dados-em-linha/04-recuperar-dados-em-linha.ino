#include <SPI.h>
#include <SD.h>

const int pinoCS = 4;
File meuArquivo;

// Criamos as variáveis começando zeradas para provar que o Arduino vai preenchê-las com o SD
int N1 = 0;
int N2 = 0;
int N3 = 0;

void setup() {
  Serial.begin(9600);
  
  if (!SD.begin(pinoCS)) {
    Serial.println("Falha na inicializacao do SD!");
    return;
  }
  Serial.println("SD Inicializado com sucesso.");

  // 1. SE O ARQUIVO NÃO EXISTIR, VAMOS CRIAR OS VALORES PADRÃO (SIMULANDO SAÍDA DE FÁBRICA)
  if (!SD.exists("config.csv")) {
    Serial.println("Arquivo config.csv nao encontrado. Criando padroes...");
    
    meuArquivo = SD.open("config.csv", FILE_WRITE);
    if (meuArquivo) {
      meuArquivo.println("Val1;Val2;Val3"); // Cabeçalho (Evite usar números aqui)
      meuArquivo.println("10;25;50");       // Nossos valores N1, N2 e N3
      meuArquivo.close();
      Serial.println("Valores padrao gravados!");
    }
  }

  // 2. AGORA VAMOS LER O ARQUIVO E ABSTELES AS VARIÁVEIS DO ARDUINO
  Serial.println("Abrindo config.csv para ler as configuracoes...");
  meuArquivo = SD.open("config.csv", FILE_READ);

  if (meuArquivo) {
    
    // PULO DO GATO 1: Ler e descartar a primeira linha (o cabeçalho "Val1;Val2;Val3")
    // Fazemos isso para o Arduino não tentar transformar as letras do título em números.
    meuArquivo.readStringUntil('\n');

    // PULO DO GATO 2: A função parseInt() procura o próximo número válido no texto
    N1 = meuArquivo.parseInt(); // Encontra o 10 e para no ';'
    N2 = meuArquivo.parseInt(); // Pula o ';', encontra o 25 e para no ';'
    N3 = meuArquivo.parseInt(); // Pula o ';', encontra o 50 e para no fim da linha

    meuArquivo.close(); // Fecha o arquivo de leitura
    
    Serial.println("Configuracoes carregadas com sucesso!");
    
  } else {
    Serial.println("Erro ao abrir o arquivo para leitura!");
  }

  // 3. MOSTRANDO AS VARIÁVEIS NA TELA PARA PROVAR QUE DEU CERTO
  Serial.println("\n--- VALORES ATUAIS NA MEMORIA DO ARDUINO ---");
  Serial.print("Variavel N1 = "); Serial.println(N1);
  Serial.print("Variavel N2 = "); Serial.println(N2);
  Serial.print("Variavel N3 = "); Serial.println(N3);
  Serial.println("--------------------------------------------");
}

void loop() {
  // O setup já fez toda a mágica ao ligar!
}
