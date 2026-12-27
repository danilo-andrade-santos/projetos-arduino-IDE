#include <SPI.h>
#include <SD.h>

const int pinoCS = 4;
File meuArquivo; 

void setup() {
  Serial.begin(9600);
  
  if (!SD.begin(pinoCS)) {
    Serial.println("Falha na inicializacao!");
    return;
  }
  Serial.println("Cartao inicializado!");

  // --- AQUI COMEÇA A LEITURA ---

  // Abrimos o arquivo. Se omitirmos o FILE_WRITE, o padrão do Arduino é abrir para LEITURA (FILE_READ).
  // Mas colocar FILE_READ deixa o código mais fácil de entender.
  meuArquivo = SD.open("log.txt", FILE_READ);

  // Verificamos se o arquivo abriu com sucesso
  if (meuArquivo) {
    Serial.println("--- Lendo o conteudo de log.txt ---");
    
    // O comando 'while' cria um loop (um laço). 
    // Ele significa: ENQUANTO houver dados disponíveis no arquivo, faça o que está nas chaves.
    while (meuArquivo.available()) {
      
      // Lemos o caractere do arquivo e mandamos direto para o Monitor Serial
      Serial.write(meuArquivo.read());
      
    }
    
    // Fechamos a "gaveta" ao terminar de ler
    meuArquivo.close();
    
    Serial.println("\n--- Fim da Leitura ---");
    
  } else {
    // Se o arquivo não existir ou o nome estiver errado, ele avisa
    Serial.println("Erro ao abrir o arquivo log.txt. Sera que ele existe?");
  }
}

void loop() {
  // Vazio
}


/*

Você deve ter notado que eu usei Serial.write(meuArquivo.read()) em vez do nosso velho conhecido Serial.print.
Por que fiz isso? O comando .read() lê a informação no formato de máquina (código ASCII). 
Se a primeira letra do seu texto for um "T" (de Temperatura) e você usar Serial.print, o Arduino vai mostrar na tela o número 84 (que é o código da letra T para a máquina).
Quando usamos Serial.write, estamos dizendo: "Ei, Monitor Serial, traduza esse código de máquina e me mostre a letra de verdade". 
Assim, o seu texto aparece bonitinho e exato, linha por linha!

*/
