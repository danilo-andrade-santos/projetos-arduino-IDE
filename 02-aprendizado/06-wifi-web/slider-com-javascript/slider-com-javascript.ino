#include <WiFi.h>
#include <WebServer.h>

// Defina o nome e a senha da rede que o ESP32 vai criar
// Dica: A senha precisa ter no mínimo 8 caracteres!
const char* nomeDaRede = "ESP32_Do_Zero";
const char* senhaDaRede = "12345678";

WebServer server(80);

int valorSlider = 0; 

// 1. Função normal para desenhar a página
void handleRoot() {
  String html = "<html><head><meta charset='UTF-8'><title>Controle ESP32</title>";
  // Um estilinho básico só para o slider não ficar colado no canto da tela
  html += "<style>body { font-family: Arial; text-align: center; margin-top: 50px; }</style>";
  html += "</head><body>";
  
  html += "<h1>Controle do ESP32</h1>";
  html += "<h3>Conectado direto no chip!</h3>";
  html += "<p>Valor atual: <span id='valor'>" + String(valorSlider) + "</span>%</p>";
  
  // O Slider
  html += "<input type='range' min='0' max='100' value='" + String(valorSlider) + "' ";
  html += "style='width: 300px;' oninput='enviarValor(this.value)'>"; 
  
  // JavaScript para enviar o dado sem recarregar a página
  html += "<script>";
  html += "function enviarValor(val) {";
  html += "  document.getElementById('valor').innerText = val;"; 
  html += "  fetch('/slider?val=' + val);"; 
  html += "}";
  html += "</script>";
  
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

// 2. Função normal que processa o valor do slider
void handleSlider() {
  if (server.hasArg("val")) {
    String resposta = server.arg("val");
    valorSlider = resposta.toInt(); 
    
    Serial.print("Slider alterado para: ");
    Serial.println(valorSlider);
  }
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  
  // O SEGREDO ESTÁ AQUI: 
  // Usamos 'WiFi.softAP' para criar a rede, em vez de 'WiFi.begin' para conectar.
  Serial.print("Criando a rede Wi-Fi... ");
  WiFi.softAP(nomeDaRede, senhaDaRede);

  // Por padrão, o IP do ESP32 nesse modo quase sempre será: 192.168.4.1
  Serial.println("Rede criada com sucesso!");
  Serial.print("IP do Servidor: ");
  Serial.println(WiFi.softAPIP()); 

  // Vincula as rotas às suas funções normais
  server.on("/", handleRoot);          
  server.on("/slider", handleSlider);  
  
  server.begin();
  Serial.println("Servidor Web iniciado.");
}

void loop() {
  server.handleClient(); // Fica escutando os comandos do site
}
