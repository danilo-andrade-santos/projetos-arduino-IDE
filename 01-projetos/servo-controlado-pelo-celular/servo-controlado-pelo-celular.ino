#include <WiFi.h>          // Biblioteca do Wi-Fi
#include <WebServer.h>     // Biblioteca do Servidor Web
#include <ESP32Servo.h>    // Biblioteca ESPECIAL de Servo para o ESP32

WebServer server(80);      // Inicia o servidor na porta padrão 80
Servo meuServo;            // Cria o objeto do nosso motor servo

const int pinoServo = 18;  // Define que o fio de sinal do servo vai no pino 18
int anguloServo = 90;      // O servo vai começar exatamente no meio (90 graus)

// -------------------------------------------------------------------------
// FUNÇÃO 1: Cria e entrega o site "Cyberpunk Tech" super lindão
// -------------------------------------------------------------------------
void handleRoot() {
  
  // Aqui começa a montagem do site. Usamos o CSS (Estilo) para deixar ele tecnológico.
  String html = "<html><head><meta charset='UTF-8'><title>Painel CyberServo</title>";
  
  // O bloco <style> é onde a mágica das cores e do visual acontece:
  html += "<style>";
  html += "  body { background-color: #0f172a; color: #00f2fe; font-family: 'Segoe UI', sans-serif; text-align: center; padding-top: 50px; }";
  html += "  h1 { color: #4facfe; text-shadow: 0 0 15px #4facfe; font-size: 2.5rem; margin-bottom: 10px; }";
  html += "  p { color: #94a3b8; font-size: 1.2rem; }";
  html += "  .container { background: #1e293b; display: inline-block; padding: 30px; border-radius: 20px; box-shadow: 0 10px 30px rgba(0,0,0,0.5); border: 1px solid #4facfe; }";
  
  // Estilizando o Slider para ele ficar moderno e neon:
  html += "  input[type=range] { -webkit-appearance: none; width: 300px; background: #334155; height: 12px; border-radius: 6px; outline: none; }";
  html += "  input[type=range]::-webkit-slider-thumb { -webkit-appearance: none; width: 25px; height: 25px; border-radius: 50%; background: #00f2fe; cursor: pointer; box-shadow: 0 0 10px #00f2fe; }";
  html += "</style>";
  
  html += "</head><body>";
  
  // Corpo da página (o que aparece na tela)
  html += "<div class='container'>";
  html += "  <h1>CYBER SERVO CONTROL</h1>";
  html += "  <p>Arraste para mover o motor em tempo real</p>";
  
  // O Slider configurado para ir de 0 a 180 graus (limite do servo)
  // O comando fetch envia o valor atual (this.value) para a rota "/servo" de forma invisível
  html += "  <input type='range' min='0' max='180' value='" + String(anguloServo) + "' oninput='fetch(\"/servo?graus=\" + this.value)'>";
  
  html += "</div>";
  html += "</body></html>";
  
  // Envia o site lindo para o celular do usuário
  server.send(200, "text/html", html);
}

// -------------------------------------------------------------------------
// FUNÇÃO 2: Recebe o comando do slider e gira o Servo de verdade
// -------------------------------------------------------------------------
void handleServo() {
  
  // Checa se o celular mandou o parâmetro chamado "graus"
  if (server.hasArg("graus")) {
    
    String textoGraus = server.arg("graus"); // Pega o valor como texto (ex: "120")
    anguloServo = textoGraus.toInt();         // Transforma em número inteiro matemático (120)
    
    // COMANDO MÁGICO: Diz para o motor girar até o ângulo que veio do slider!
    meuServo.write(anguloServo); 
    
    // Mostra no monitor do computador para checagem
    Serial.print("Girando servo para: ");
    Serial.print(anguloServo);
    Serial.println(" graus.");
  }
  
  // Responde com OK para o celular fechar a conexão em segundo plano
  server.send(200, "text/plain", "OK");
}

// -------------------------------------------------------------------------
// CONFIGURAÇÃO (Roda quando liga o ESP32)
// -------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  // Configurações do Servo Motor específicas para o ESP32:
  ESP32PWM::allocateTimer(0); // O ESP32 precisa organizar os "timers" internos dele para o motor
  meuServo.setPeriodHertz(50); // Frequência padrão de funcionamento de servos (50Hz)
  meuServo.attach(pinoServo, 500, 2400); // Prende o servo no pino 18 e ajusta os limites do motor
  
  meuServo.write(anguloServo); // Coloca o servo na posição inicial (90 graus)

  // Cria a rede Wi-Fi própria do ESP32
  WiFi.softAP("Painel_CyberServo", "87654321");
  Serial.println("Rede Wi-Fi criada!");
  Serial.print("Acesse o IP: ");
  Serial.println(WiFi.softAPIP()); // Mostra o IP (geralmente 192.168.4.1)

  // Vincula os links do navegador às funções normais do C++
  server.on("/", handleRoot);
  server.on("/servo", handleServo);

  server.begin(); // Liga o servidor de páginas
  Serial.println("Servidor pronto para receber conexões.");
}

// -------------------------------------------------------------------------
// LOOP REPETITIVO
// -------------------------------------------------------------------------
void loop() {
  server.handleClient(); // Fica cuidando do site e dos movimentos do slider
}
