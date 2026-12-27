#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define ENDERECO_I2C 0x3C
#define LARGURA_TELA 128
#define ALTURA_TELA 64
#define MAX_CARACTERES 20   // tamanho maximo de uma linha na fonte padrao (tamanho 1)
#define MARGEM_BORDA 4       // espaco entre a borda da tela e o texto (era 2, +3px)
#define TOTAL_LINHAS 7       // com a borda, sobram 7 linhas de 8px pra nao colar nela

Adafruit_SSD1306 display(LARGURA_TELA, ALTURA_TELA, &Wire, -1);

bool displayOK = false;                 // true se o display foi encontrado e inicializado
String bufferMensagens[TOTAL_LINHAS];   // "historico" da funcao mostrarMensagem()
                                         // NAO e apagado pela tela de emergencia, so muda
                                         // quando mostrarMensagem() e chamada de novo

// ---- prototipos com valor padrao aqui em cima, pra nao dar conflito com o
//      auto-prototype que o proprio Arduino IDE gera ----
String limitarTexto(String texto);
void mostrarMensagem(String mensagem);
void telaEmergencia(String mensagemAcima = "", String mensagemPropria = "");

bool testeConcluido = false;

void setup() {
  Serial.begin(115200);

  // ---- 1) confere se o display esta operante antes de usa-lo ----
  displayOK = display.begin(SSD1306_SWITCHCAPVCC, ENDERECO_I2C);

  if (!displayOK) {
    Serial.println("ERRO: display OLED nao respondeu no endereco I2C. Verifique fiacao e endereco.");
    return; // sem display, nao ha o que configurar
  }

  Serial.println("Display OLED encontrado e inicializado com sucesso.");
  display.setTextWrap(false); // texto nunca quebra linha sozinho (a gente controla isso via limitarTexto)
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.display();
}

void loop() {
  if (testeConcluido) return; // o teste roda so uma vez

  Serial.println("===== INICIO DO TESTE =====");

  Serial.println("[1] mostrarMensagem() varias vezes seguidas - depois da 7a, a mais antiga comeca a ser apagada da tela");
  for (int i = 1; i <= 10; i++) {
    mostrarMensagem("Mensagem numero " + String(i));
    delay(900);
  }

  Serial.println("[2] mostrarMensagem() com texto gigante - corta no caractere 20 e termina com ponto");
  mostrarMensagem("Este texto e propositalmente enorme so para testar o corte automatico");
  delay(2500);

  Serial.println("[3] telaEmergencia() sem parametros - tela padrao, cores invertidas, centralizada");
  telaEmergencia();
  delay(3000);

  Serial.println("[4] telaEmergencia() so com mensagem de cima - aparece acima do texto padrao EMERGENCIA");
  telaEmergencia("SUPERAQUECIMENTO");
  delay(3000);

  Serial.println("[5] telaEmergencia() so com mensagem propria - substitui o texto padrao (sem linha de cima)");
  telaEmergencia("", "FALHA NO MOTOR");
  delay(3000);

  Serial.println("[6] mostrarMensagem() de novo - volta pra lista, com o historico de antes preservado embaixo");
  mostrarMensagem("Voltando ao normal");
  delay(3000);

  Serial.println("===== TESTE CONCLUIDO =====");
  testeConcluido = true;
}

// ===========================================================================
// FUNCAO 1: mostrarMensagem()
// Mostra uma mensagem em uma unica linha. Cada nova chamada empurra as
// mensagens anteriores uma linha para baixo e a mensagem nova fica no topo.
// O historico so muda quando essa funcao e chamada de novo - uma tela de
// emergencia no meio do caminho NAO apaga nem altera esse historico.
// ===========================================================================
void mostrarMensagem(String mensagem) {
  if (!displayOK) return;

  mensagem = limitarTexto(mensagem);

  for (int i = TOTAL_LINHAS - 1; i > 0; i--) {
    bufferMensagens[i] = bufferMensagens[i - 1];
  }
  bufferMensagens[0] = mensagem;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.drawRect(0, 0, LARGURA_TELA, ALTURA_TELA, SSD1306_WHITE); // borda nas extremidades
  for (int i = 0; i < TOTAL_LINHAS; i++) {
    display.setCursor(MARGEM_BORDA, MARGEM_BORDA + i * 8);
    display.print(bufferMensagens[i]);
  }
  display.display();
}

// ===========================================================================
// FUNCAO 2: telaEmergencia()
// Tela cheia com as cores invertidas (fundo branco, texto preto), tudo
// centralizado (os "!" voce mesmo inclui no texto se quiser).
//   - telaEmergencia()                        -> so o texto padrao "EMERGENCIA"
//   - telaEmergencia("mensagem")               -> essa mensagem ACIMA do texto padrao
//   - telaEmergencia("", "mensagem propria")   -> substitui o texto padrao inteiro
//   - se os dois parametros forem passados, mensagemAcima manda e mensagemPropria
//     e ignorada (um anula o outro)
// ===========================================================================
void telaEmergencia(String mensagemAcima, String mensagemPropria) {
  if (!displayOK) return;

  mensagemAcima = limitarTexto(mensagemAcima);
  mensagemPropria = limitarTexto(mensagemPropria);

  String linhaCima = "";
  String linhaPrincipal = "EMERGENCIA";

  if (mensagemAcima != "") {
    linhaCima = mensagemAcima;
    linhaPrincipal = "EMERGENCIA";
  } else if (mensagemPropria != "") {
    linhaPrincipal = mensagemPropria;
  }

  display.fillScreen(SSD1306_WHITE);   // inverte as cores da tela inteira
  display.setTextColor(SSD1306_BLACK);
  display.setTextSize(1);
  display.drawRect(0, 0, LARGURA_TELA, ALTURA_TELA, SSD1306_BLACK); // borda nas extremidades

  int16_t x1, y1;
  uint16_t largura, altura;

  if (linhaCima != "") {
    display.getTextBounds(linhaCima, 0, 0, &x1, &y1, &largura, &altura);
    display.setCursor((LARGURA_TELA - largura) / 2, 22);
    display.print(linhaCima);

    display.getTextBounds(linhaPrincipal, 0, 0, &x1, &y1, &largura, &altura);
    display.setCursor((LARGURA_TELA - largura) / 2, 34);
    display.print(linhaPrincipal);
  } else {
    display.getTextBounds(linhaPrincipal, 0, 0, &x1, &y1, &largura, &altura);
    display.setCursor((LARGURA_TELA - largura) / 2, 28);
    display.print(linhaPrincipal);
  }

  display.display();
}

// ===========================================================================
// FUNCAO 3: limitarTexto()
// Corta o texto em 20 caracteres. Se passar disso, o caractere 20 vira "."
// e o resto e ignorado.
// ===========================================================================
String limitarTexto(String texto) {
  if (texto.length() > MAX_CARACTERES) {
    texto = texto.substring(0, MAX_CARACTERES - 1) + ".";
  }
  return texto;
}
