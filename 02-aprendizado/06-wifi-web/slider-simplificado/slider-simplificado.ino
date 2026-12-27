#include <WiFi.h>          // Inclui a biblioteca para controlar o Wi-Fi do chip
#include <WebServer.h>     // Inclui a biblioteca para criar o servidor de site

WebServer server(80);      // Cria o servidor na Porta 80 (80 é a porta padrão da internet)
int valorSlider = 0;       // Nossa variável global que vai guardar o número (0 a 100)

// -------------------------------------------------------------------------
// FUNÇÃO 1: Entrega o site quando você digita o IP no celular
// -------------------------------------------------------------------------
void handleRoot() {
  // Criamos um texto (String) contendo apenas o comando do Slider.
  // Note que o 'fetch' (comando que envia dados) agora roda direto dentro do input!
  String html = "<input type='range' min='0' max='100' oninput='fetch(\"/slider?val=\" + this.value)'>";

  // server.send envia o site pro celular. Parâmetros:
  // 1º parâmetro (200): Código HTTP que significa "Sucesso! Deu tudo certo".
  // 2º parâmetro ("text/html"): Avisa o navegador que esse texto deve ser desenhado como um site.
  // 3º parâmetro (html): O texto da nossa variável ali de cima que tem o slider.
  server.send(200, "text/html", html);
}

// -------------------------------------------------------------------------
// FUNÇÃO 2: Roda quando o celular avisa que o slider se moveu
// -------------------------------------------------------------------------
void handleSlider() {
  
  // server.hasArg("val") -> Pergunta ao servidor: "Existe o parâmetro 'val' no link que recebemos?"
  if (server.hasArg("val")) {
    
    // server.arg("val") -> Pega o texto que veio colado no 'val=' (ex: chega como texto "72")
    String textoDoCelular = server.arg("val");
    
    // .toInt() -> Transforma o texto "72" no número matemático 72
    valorSlider = textoDoCelular.toInt();
    
    // Imprime o número puro no Monitor Serial do seu computador
    Serial.print("Variavel atualizada para: ");
    Serial.println(valorSlider);
  }

  // Responde o celular com "OK" (texto puro) só para ele não ficar esperando infinitamente
  server.send(200, "text/plain", "OK");
}

// -------------------------------------------------------------------------
// CONFIGURAÇÃO INICIAL (Roda uma vez quando o ESP32 liga)
// -------------------------------------------------------------------------
void setup() {
  Serial.begin(115200); // Abre o canal de comunicação com o monitor serial do PC

  // WiFi.softAP cria a rede sem fio. Parâmetros:
  // 1º parâmetro: Nome da rede Wi-Fi que vai aparecer no seu celular
  // 2º parâmetro: Senha dessa rede (mínimo 8 dígitos)
  WiFi.softAP("RedeDoESP32", "12345678");

  // server.on configura as "rotas" (os endereços do site). Parâmetros:
  // 1º parâmetro: O caminho/link que o navegador vai tentar acessar
  // 2º parâmetro: A função normal que o ESP32 deve rodar quando esse caminho for acessado
  server.on("/", handleRoot);         // Se acessar o IP puro (ex: 192.168.4.1), roda handleRoot
  server.on("/slider", handleSlider); // Se o celular acessar /slider, roda handleSlider

  server.begin(); // Liga o servidor de verdade. A partir daqui ele fica "ouvindo" a rede
}

// -------------------------------------------------------------------------
// REPETIÇÃO EM LOOP (Roda milhares de vezes por segundo)
// -------------------------------------------------------------------------
void loop() {
  // server.handleClient() monitora se algum celular conectou ou mandou dados.
  // Se você esquecer de colocar isso aqui, o servidor simplesmente fica congelado.
  server.handleClient(); 
}
