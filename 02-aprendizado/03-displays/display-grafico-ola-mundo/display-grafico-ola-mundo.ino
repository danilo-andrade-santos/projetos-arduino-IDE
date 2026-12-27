/*ESQUEMA DE LIGAÇÃO DOS PINOS (Baseado na serigrafia da placa do LCD):
   
   1. GRUPO DE ENERGIA (GND):
      - GND (LCD) ---> GND do ESP32  <- (Fazer ponte soldando junto com PSB e BLK)
      - PSB (LCD) ---> GND do ESP32  <- (Garante o modo serial de poucos fios)
      - BLK (LCD) ---> GND do ESP32  <- (Negativo do Led de fundo)
      
   2. GRUPO DE ENERGIA (5V):
      - VDD (LCD) ---> 5V / VIN do ESP32 <- (Fazer ponte soldando junto com BLA)
      - BLA (LCD) ---> 5V / VIN do ESP32 <- (Positivo do Led de fundo - luz azul)
      
   3. LINHAS DE SINAL (Conectadas direto no ESP32):
      - RS  (LCD) ---> GPIO 5  do ESP32 (Função: CS - Chip Select)
      - R/W (LCD) ---> GPIO 23 do ESP32 (Função: SID - MOSI / Dados)
      - E   (LCD) ---> GPIO 18 do ESP32 (Função: SCLK - Clock / Ritmo)
      
   4. PINOS NÃO UTILIZADOS (Deixar totalmente vazios/desconectados):
      - V0 (Contraste), NC, RDT/RST (Reset) e VOUT.*/

#include <Arduino.h>
#include <U8g2lib.h>

char meuTexto[10];

// Configuração do seu display
U8G2_ST7920_128X64_F_SW_SPI u8g2(U8G2_R0, /*clock=*/ 18, /*data=*/ 23, /*cs=*/ 5, /*reset=*/ U8X8_PIN_NONE);

void setup() {
  u8g2.begin(); // Liga o display
}

void loop() {
  u8g2.clearBuffer(); // 1. Limpa a "lousa" antes de desenhar o novo quadro

  // --- TEXTO 1: Título Grande ---
  u8g2.setFont(u8g2_font_ncenB14_tr);   // Avisa a tela: "Vou usar a fonte GRANDE agora"
  u8g2.drawStr(15, 20, "Ola Mundo!");   // Escreve na posição X=15, Y=20

  // --- TEXTO 2: Subtítulo Menor ---
  u8g2.setFont(u8g2_font_profont12_tr); // Avisa a tela: "Vou usar a fonte MÉDIA agora"
  u8g2.drawStr(10, 40, "Testando textos..."); // Escreve na posição X=10, Y=40

  // --- TEXTO 3: Efeito Pisca-Pisca (Criatividade!) ---
  // A função millis() conta o tempo. Essa continha faz o texto aparecer só em segundos pares.
  if ((millis() / 1000) % 2 == 0) { 
    u8g2.setFont(u8g2_font_5x7_tr);     // Avisa a tela: "Vou usar a fonte PIXEL ART (pequena)"
    u8g2.drawStr(35, 60, ">> ESP32 <<"); // Escreve na posição X=35, Y=60
  }

  u8g2.sendBuffer(); // 2. Envia as informações da "lousa" para a tela física
}
