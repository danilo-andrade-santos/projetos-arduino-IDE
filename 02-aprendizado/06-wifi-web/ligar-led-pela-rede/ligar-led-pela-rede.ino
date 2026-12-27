#include <WiFi.h>          // Biblioteca Wi-Fi
#include <WebServer.h>     // Biblioteca de servidor web

// WiFi: coloque sua rede aqui
const char* ssid = "NOME_DA_SUA_REDE";
const char* password = "SENHA_DA_SUA_REDE";

// Cria servidor na porta 80 (web padrão)
WebServer server(80);

// Pino do LED
const int LED = 0;

void setup() {
  Serial.begin(115200);        // Monitor Serial
  pinMode(LED, OUTPUT);        // Define pino do LED como saída
  digitalWrite(LED, LOW);      // Começa com LED desligado

  // Conecta no Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // Mostra o IP para acessar no navegador
  Serial.println("");
  Serial.println("Conectado!");
  Serial.print("Acesse: http://");
  Serial.println(WiFi.localIP());

  // Página principal
  server.on("/", handleRoot);

  // Quando clicar em /ligar
  server.on("/ligar", []() {
    digitalWrite(LED, HIGH); // Liga LED
    server.sendHeader("Location", "/"); // Redireciona para /
    server.send(303); // Redirecionamento
  });

  // Quando clicar em /desligar
  server.on("/desligar", []() {
    digitalWrite(LED, LOW); // Desliga LED
    server.sendHeader("Location", "/");
    server.send(303);
  });

  // Inicia o servidor
  server.begin();
}

void loop() {
  server.handleClient(); // Mantém servidor rodando
}

// HTML da página principal
void handleRoot() {
  String html = "<html><body style='text-align:center; font-family:sans-serif;'>";
  html += "<h1>Controle do LED</h1>";
  html += "<p>Clique para controlar o LED no GPIO 0</p>";
  html += "<a href='/ligar'><button style='padding:20px; font-size:20px;'>Ligar LED</button></a>";
  html += "<a href='/desligar'><button style='padding:20px; font-size:20px; margin-left:20px;'>Desligar LED</button></a>";
  html += "</body></html>";

  server.send(200, "text/html", html); // Envia o HTML
}
