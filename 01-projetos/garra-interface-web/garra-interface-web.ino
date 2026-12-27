#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <SD.h>

// Pino CS (Chip Select) do seu módulo Micro SD.
// Padrão do ESP32 é o pino 5. Altere se o seu hardware usar outro!
const int PIN_CS_SD = 5; 

WebServer server(80);

// ==============================================================================
// VARIÁVEIS DE CONTROLE E SIMULAÇÃO
// ==============================================================================
bool site_base_avanca = false; bool site_base_recua = false;
bool site_ombro_avanca = false; bool site_ombro_recua = false;
bool site_cotovelo_avanca = false; bool site_cotovelo_recua = false;
bool site_pulsov_avanca = false; bool site_pulsov_recua = false;
bool site_pulsoh_avanca = false; bool site_pulsoh_recua = false;
bool site_garra_avanca = false; bool site_garra_recua = false;

bool site_btn_gravar = false; bool site_btn_executar = false;
bool site_btn_apagar = false; bool site_btn_emergencia = false;

int display_angBase = 90; int display_angOmbro = 90; int display_angCotovelo = 90;
int display_angPulsoV = 90; int display_angPulsoH = 90; int display_angGarra = 90;

String display_modoTexto = "Manual"; 
String display_estadoTexto = "OK";   
int display_passosGravados = 0;      

unsigned long cronometro1Segundo = 0;
unsigned long cronometro3Segundos = 0;
int contadorSimulacao = 0;

// ==============================================================================
// FUNÇÃO DINÂMICA: PROCURA E LE MAIS DE UM ARQUIVO NO SD
// ==============================================================================
void lerArquivoDoSD(String caminho) {
  Serial.print("[REQUISIÇÃO] Navegador pediu: "); Serial.println(caminho);

  // Se o usuário digitar apenas "192.168.4.1", assume que ele quer o controle.html
  if (caminho == "/") {
    caminho = "/controle.html"; 
  }

  // Verifica se o arquivo realmente existe no cartão SD
  if (SD.exists(caminho)) {
    File file = SD.open(caminho, FILE_READ);
    
    // Define o tipo de arquivo automaticamente para o navegador entender
    String tipoConteudo = "text/html";
    if (caminho.endsWith(".css")) tipoConteudo = "text/css";
    else if (caminho.endsWith(".js"))  tipoConteudo = "application/javascript";
    else if (caminho.endsWith(".png")) tipoConteudo = "image/png";
    else if (caminho.endsWith(".jpg")) tipoConteudo = "image/jpeg";

    // Envia o arquivo do SD para o celular/PC
    server.streamFile(file, tipoConteudo);
    file.close();
    Serial.print("[SUCESSO] Enviado: "); Serial.println(caminho);
    return;
  }

  // Se não achar o arquivo de jeito nenhum no SD, dá o erro 404
  Serial.print("[ERRO 404] Arquivo nao existe no SD: "); Serial.println(caminho);
  server.send(404, "text/plain", "Erro 404: O arquivo '" + caminho + "' nao foi encontrado no cartao SD.");
}

// ==============================================================================
// ROTAS DE COMANDO E STATUS
// ==============================================================================
void handleComandoWeb() {
  if (server.hasArg("botao") && server.hasArg("estado")) {
    String botao = server.arg("botao");
    bool estado = (server.arg("estado") == "true");

    Serial.print(">>> [SITE] Botao: "); Serial.print(botao);
    Serial.print(" | Acao: "); Serial.println(estado ? "PRESSIONADO" : "SOLTO");

    if (botao == "base_avanca") site_base_avanca = estado;
    else if (botao == "base_recua") site_base_recua = estado;
    else if (botao == "btn_gravar") site_btn_gravar = estado;
    else if (botao == "btn_executar") site_btn_executar = estado;
    else if (botao == "btn_emergencia") site_btn_emergencia = estado;

    server.send(200, "text/plain", "OK");
  }
}

void handleStatusWeb() {
  String json = "{";
  json += "\"angBase\":" + String(display_angBase) + ",";
  json += "\"angOmbro\":" + String(display_angOmbro) + ",";
  json += "\"angCotovelo\":" + String(display_angCotovelo) + ",";
  json += "\"angPulsoV\":" + String(display_angPulsoV) + ",";
  json += "\"angPulsoH\":" + String(display_angPulsoH) + ",";
  json += "\"angGarra\":" + String(display_angGarra) + ",";
  json += "\"modoTexto\":\"" + display_modoTexto + "\",";
  json += "\"estadoTexto\":\"" + display_estadoTexto + "\",";
  json += "\"passosGravados\":" + String(display_passosGravados);
  json += "}";
  server.send(200, "application/json", json);
}

// ==============================================================================
// SETUP E LOOP
// ==============================================================================
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // 1. INICIALIZA O CARTÃO MICRO SD
  Serial.println("\n--- Iniciando Leitor de Cartao SD ---");
  if (!SD.begin(PIN_CS_SD)) {
    Serial.println("[CRITICO] Falha ao iniciar o Cartao SD! Verifique os pinos ou se o cartao esta inserido.");
  } else {
    Serial.println("Cartao Micro SD iniciado com sucesso!");
  }

  // 2. CONFIGURA O WI-FI
  Serial.println("--- Iniciando Rede Wi-Fi ---");
  WiFi.mode(WIFI_AP);
  WiFi.softAP("Garra_Mecanica_2026", "SENAI2026"); 
  
  delay(500);
  Serial.print("Nome da Rede: "); Serial.println(WiFi.softAPSSID());
  Serial.print("IP do Servidor: "); Serial.println(WiFi.softAPIP());

  // 3. ASSOCIA AS ROTAS FIXAS
  server.on("/comando", handleComandoWeb);
  server.on("/status", handleStatusWeb);

  // O PULO DO GATO: Se não for rota de comando/status, joga pro SD procurar
  server.onNotFound([]() {
    lerArquivoDoSD(server.uri());
  });

  server.begin();
  Serial.println("Servidor pronto e aguardando conexoes!");
}

void loop() {
  server.handleClient(); 

  unsigned long tempoAtual = millis();

  // SIMULADOR 1: Atualiza ângulos a cada 1 segundo
  if (tempoAtual - cronometro1Segundo >= 1000) {
    cronometro1Segundo = tempoAtual;
    display_angBase++;
    if (display_angBase > 180) display_angBase = 0;
    
    display_angOmbro = display_angBase;
    display_angCotovelo = display_angBase;
    display_angPulsoV = display_angBase;
    display_angPulsoH = display_angBase;
    display_angGarra = display_angBase;
  }

  // SIMULADOR 2: Alterna os estados a cada 3 segundos
  if (tempoAtual - cronometro3Segundos >= 3000) {
    cronometro3Segundos = tempoAtual;
    contadorSimulacao++;

    if (contadorSimulacao % 3 == 0) {
      display_estadoTexto = "OK"; display_modoTexto = "Manual"; display_passosGravados = 0;
    } 
    else if (contadorSimulacao % 3 == 1) {
      display_estadoTexto = "GRAVANDO..."; display_modoTexto = "Programacao"; display_passosGravados = 7;
    } 
    else {
      display_estadoTexto = "EMERGENCIA!"; display_modoTexto = "BLOQUEADO"; display_passosGravados = 77;
    }
  }
}
