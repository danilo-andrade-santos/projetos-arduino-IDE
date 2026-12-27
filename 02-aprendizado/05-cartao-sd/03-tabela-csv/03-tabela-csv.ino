#include <SPI.h>
#include <SD.h>

const int pinoCS = 4;
File meuArquivo;

int contador = 0;          // Nosso contador que vai subir de 1 em 1
unsigned long tempoAnterior = 0; // Guarda o último momento em que gravamos algo
const long intervalo = 2000;     // Tempo de espera entre as gravações (2000ms = 2 segundos)

void setup() {
  Serial.begin(9600);
  
  if (!SD.begin(pinoCS)) {
    Serial.println("Falha na inicializacao!");
    return;
  }
  Serial.println("Cartao inicializado!");

  // --- CRIANDO O CABEÇALHO DA TABELA ---
  // Abrimos o arquivo .csv. Se ele não existir, o Arduino cria.
  meuArquivo = SD.open("dados.csv", FILE_WRITE);
  
  if (meuArquivo) {
    // Se o arquivo estiver em branco (novo), escrevemos os títulos das colunas
    // Nota: Se o arquivo já existir, ele só vai adicionar no final.
    Serial.println("Criando cabecalho da tabela...");
    
    // --- CRIANDO O CABEÇALHO DA TABELA ---
    // A função SD.exists checa se o arquivo "dados.csv" JÁ EXISTE no cartão.
    // Colocamos o ponto de exclamação (!) antes para dizer: "Se o arquivo NÃO existir..."
  
    if (!SD.exists("dados.csv")) {
      
      // Como ele não existe, abrimos e criamos os títulos!
      meuArquivo = SD.open("dados.csv", FILE_WRITE);
      meuArquivo.println("Tempo(ms);Contador"); 
      meuArquivo.close();
      Serial.println("Arquivo novo! Cabecalho criado.");
      
    } else {
      // Se ele já existe, não fazemos nada! Assim evitamos duplicar os títulos.
      Serial.println("O arquivo ja existe. Continuando as gravacoes...");
    }
  } else {
    Serial.println("Erro ao criar o arquivo dados.csv");
  }
}

void loop() {
  // Pegamos o tempo atual do Arduino desde que ele foi ligado
  unsigned long tempoAtual = millis();

  // "Se o tempo atual menos o tempo da última gravação for maior ou igual a 2 segundos..."
  if (tempoAtual - tempoAnterior >= intervalo) {
    // Atualizamos o tempo anterior para o momento atual
    tempoAnterior = tempoAtual;
    
    // Aumentamos o contador em +1
    contador++; 

    // Abrimos o arquivo para adicionar os dados da simulação
    meuArquivo = SD.open("dados.csv", FILE_WRITE);

    if (meuArquivo) {
      Serial.print("Gravando linha ");
      Serial.println(contador);

      // --- ESCRITA EM FORMATO DE TABELA ---
      // 1. Escrevemos o valor do tempo (repare que usamos .print SEM o 'ln')
      meuArquivo.print(tempoAtual);
      
      // 2. Colocamos a VÍRGULA que separa a primeira coluna da segunda
      meuArquivo.print(",");
      
      // 3. Escrevemos o contador e usamos .println (COM 'ln') para pular para a próxima linha da tabela
      meuArquivo.println(contador);

      // Fechamos o arquivo para salvar fisicamente no cartão
      meuArquivo.close(); 
      
    } else {
      Serial.println("Erro ao abrir dados.csv durante o loop");
    }
  }
}
