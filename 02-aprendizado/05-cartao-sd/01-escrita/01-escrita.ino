#include <SPI.h>
#include <SD.h>

const int pinoCS = 4;
File meuArquivo; // Criamos a variável que vai representar o nosso arquivo de texto

void setup() {
  Serial.begin(9600);
  
  if (!SD.begin(pinoCS)) {
    Serial.println("Falha na inicializacao!");
    return;
  }
  Serial.println("Cartao inicializado!");

  // --- AQUI COMEÇA A GRAVAÇÃO ---

  // Abrimos o arquivo em modo de ESCRITA (FILE_WRITE)
  // Se "log.txt" não existir no cartão, o Arduino cria ele na hora!
  meuArquivo = SD.open("log.txt", FILE_WRITE);

  // Verificamos se o arquivo abriu com sucesso
  if (meuArquivo) {
    Serial.println("Escrevendo no log.txt...");
    
    // Escrevemos a informação dentro do arquivo
    meuArquivo.println("Temperatura: 25 graus.");
    meuArquivo.println("Umidade: 60%.");
    
    // Fechamos a "gaveta" para salvar fisicamente no cartão
    meuArquivo.close();
    
    Serial.println("Escrita concluida e salva com sucesso!");
  } else {
    // Se deu erro ao abrir o arquivo (ex: nome inválido), ele avisa
    Serial.println("Erro ao abrir o arquivo log.txt");
  }
}

void loop() {
  // Vazio por enquanto
}
