#include <Arduino.h>
#include <U8g2lib.h>
#include <math.h>   
#include <string.h> 

// Inicialização do display ST7920
U8G2_ST7920_128X64_F_SW_SPI u8g2(U8G2_R0, /*clock=*/12, /*data=*/11, /*cs=*/14, /*reset=*/U8X8_PIN_NONE);

/* =====================================================================
   CONFIGURAÇÃO DAS TELAS (0 a 8)
   Altere a variável "tela" para navegar entre os modos de exibição.
   ===================================================================== */
int tela = 7;

// tela 2, com certeza, apresenta 4 valores certinho, só achei q faltou centralizar.
// tela 6, o basico da comparação, valor grande, lado a lado. 2 valores
// tela 7, eu gostei  da ideia de 2 barras verticais, da pra fazer ficar bonito. 2 valores

unsigned long tempoAnterior = 0, tempoAtual = 0;
unsigned long tempoAnteriorMenu = 0;
unsigned long tempoAnteriorQualquer = 0;
int intervalo = 50; // Tempo entre leituras (~50 FPS)
bool piscarMensagem = true;
int contador = 0;

// Variáveis de leitura dos DOIS sensores de hardware
int valorADC1 = 0;
int valorADC2 = 0;

static int valorMinimo1 = 4095;
static int valorMaximo1 = 0;

// Buffers de texto globais alimentados pelo loop()
char strAtual1[10], strAtual2[10], strMin1[10], strMax1[10];
char strTensao1[10];   
char strPercent1[6];   
char strMedia1[10];    
char strIntervalo[8]; 

// Média móvel simples (ADC 1)
int bufferMedia1[16];
int idxMedia1 = 0;
long somaMedia1 = 0;

// DOIS Históricos independentes
#define GRAFICO_X0 16
#define GRAFICO_LARGURA (128 - GRAFICO_X0)
int historico1[GRAFICO_LARGURA];
int historico2[GRAFICO_LARGURA];

// =====================================================================
// FUNÇÃO AUXILIAR - CABEÇALHO
// =====================================================================
void desenhaCabecalho(const char *titulo, const char *infoDireita) {
  u8g2.setDrawColor(1);
  u8g2.drawBox(0, 0, 128, 13);
  u8g2.setDrawColor(0);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(3, 10, titulo);
  if (infoDireita != nullptr && infoDireita[0] != '\0') {
    int w = u8g2.getStrWidth(infoDireita);
    u8g2.drawStr(125 - w, 10, infoDireita);
  }
  u8g2.setDrawColor(1);
}

// =====================================================================
// TELAS DE EXIBIÇÃO (0 a 8)
// =====================================================================

// ----------------- TELA 0: OSCILOSCÓPIO -----------------
void tela0(const int* hist, const char* infoInt) {
  desenhaCabecalho("OSCILOSCOPIO", infoInt);
  u8g2.drawVLine(GRAFICO_X0 - 1, 14, 49);

  u8g2.setFont(u8g2_font_4x6_tf);
  for (int y = 16; y <= 60; y += 11) {
    for (int x = 127; x >= GRAFICO_X0; x -= 16) {
      u8g2.drawPixel(x, y);
    }
  }
  u8g2.drawStr(3, 19, "100"); 
  u8g2.drawStr(7, 41, "50");  
  u8g2.drawStr(11, 63, "0");  

  for (int i = 0; i < GRAFICO_LARGURA - 1; i++) {
    int y1 = map(hist[i], 0, 4095, 60, 16);
    int y2 = map(hist[i + 1], 0, 4095, 60, 16);
    u8g2.drawLine(GRAFICO_X0 + i, y1, GRAFICO_X0 + i + 1, y2);
  }
}

// ----------------- TELA 1: DASHBOARD METRIC SPLIT -----------------
void tela1(const char* strVal, const char* strMin, const char* strMax, int valor, bool piscar) {
  u8g2.setDrawColor(1);
  u8g2.drawBox(0, 0, 128, 13);
  u8g2.setDrawColor(0);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(4, 10, "SYSTEM DASHBOARD");
  if (piscar) u8g2.drawDisc(108, 7, 2); 
  u8g2.setDrawColor(1);

  u8g2.drawVLine(66, 13, 51); 
  u8g2.drawHLine(66, 38, 62); 

  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(4, 26, "VALOR REAL");
  u8g2.setFont(u8g2_font_10x20_tn);
  u8g2.drawStr(4, 52, strVal);

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(72, 23, "MIN:");
  u8g2.drawStr(96, 25, strMin);
  u8g2.drawStr(72, 48, "MAX:");
  u8g2.drawStr(96, 50, strMax);

  u8g2.drawFrame(4, 57, 58, 6);
  int barraLargura = map(valor, 0, 4095, 0, 54);
  u8g2.drawBox(6, 59, barraLargura, 2);
}

// ----------------- TELA 2: 4 VALORES -----------------
void tela2(const char* strVal, const char* strTensao, const char* strPercent, const char* strMedia) {
  desenhaCabecalho("4 VALORES", "");
  u8g2.drawVLine(64, 13, 51);
  u8g2.drawHLine(0, 38, 128);

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(4, 24, "ADC");
  u8g2.drawStr(70, 24, "TENSAO");
  u8g2.drawStr(4, 49, "NIVEL");
  u8g2.drawStr(70, 49, "MEDIA");

  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(4, 35, strVal);
  u8g2.drawStr(70, 35, strTensao);
  u8g2.drawStr(4, 61, strPercent);
  u8g2.drawStr(70, 61, strMedia);
}

// ----------------- TELA 3: PANORAMA -----------------
void tela3(const int* hist, int localMin, int localMax, const char* strVal, const char* strMaxL, const char* strMinL, const char* strPercent, int valor) {
  desenhaCabecalho("PANORAMA", strVal);

  u8g2.drawFrame(4, 15, 76, 31);
  int delta = localMax - localMin;
  
  int lastY = (delta == 0) ? 30 : map(hist[0], localMin, localMax, 43, 17);
  for (int i = 1; i < 75; i++) {
    int idx = (long)i * (GRAFICO_LARGURA - 1) / 74;
    int y = (delta == 0) ? 30 : map(hist[idx], localMin, localMax, 43, 17);
    u8g2.drawLine(5 + (i - 1), lastY, 5 + i, y);
    lastY = y;
  }

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(84, 25, "MAX");
  u8g2.drawStr(106, 25, strMaxL);
  u8g2.drawStr(84, 41, "MIN");
  u8g2.drawStr(106, 41, strMinL);

  u8g2.drawFrame(4, 48, 120, 8);
  int bl = map(valor, 0, 4095, 0, 116);
  u8g2.drawBox(6, 50, bl, 4);
  u8g2.setFont(u8g2_font_4x6_tf);
  u8g2.drawStr(4, 62, strPercent);
}

// ----------------- TELA 4: MONITOR DUPLO -----------------
void tela4(const int* hist1, const int* hist2, int min1, int max1, int min2, int max2, const char* strVal1, const char* strVal2) {
  desenhaCabecalho("MONITOR DUPLO", "");

  int delta1 = max1 - min1;
  int delta2 = max2 - min2;

  // Gráfico Esquerdo
  u8g2.drawFrame(4, 15, 56, 30);
  int lastY1 = (delta1 == 0) ? 29 : map(hist1[0], min1, max1, 42, 17);
  for (int i = 1; i < 54; i++) {
    int idx = (long)i * (GRAFICO_LARGURA - 1) / 53;
    int y = (delta1 == 0) ? 29 : map(hist1[idx], min1, max1, 42, 17);
    u8g2.drawLine(5 + (i - 1), lastY1, 5 + i, y);
    lastY1 = y;
  }

  // Gráfico Direito
  u8g2.drawFrame(68, 15, 56, 30);
  int lastY2 = (delta2 == 0) ? 29 : map(hist2[0], min2, max2, 42, 17);
  for (int i = 1; i < 54; i++) {
    int idx = (long)i * (GRAFICO_LARGURA - 1) / 53;
    int y = (delta2 == 0) ? 29 : map(hist2[idx], min2, max2, 42, 17);
    u8g2.drawLine(69 + (i - 1), lastY2, 69 + i, y);
    lastY2 = y;
  }

  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(4, 58, "A1:");
  u8g2.drawStr(24, 58, strVal1);
  u8g2.drawStr(68, 58, "A2:");
  u8g2.drawStr(88, 58, strVal2);
}

// ----------------- TELA 5: BARRAS HORIZONTAIS COMPARAÇÃO -----------------
void tela5(const char* titulo, const char* rotulo1, const char* valorTexto1, int prop1, const char* rotulo2, const char* valorTexto2, int prop2) {
  desenhaCabecalho(titulo, "");
  
  // Bloco 1 (Superior)
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(4, 21, rotulo1);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(4, 32, valorTexto1);
  u8g2.drawFrame(4, 34, 120, 5);
  int larg1 = (116 * prop1) / 100;
  if (larg1 > 0) u8g2.drawBox(6, 35, larg1, 3);

  // Bloco 2 (Inferior)
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(4, 46, rotulo2);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(4, 57, valorTexto2);
  u8g2.drawFrame(4, 59, 120, 5);
  int larg2 = (116 * prop2) / 100;
  if (larg2 > 0) u8g2.drawBox(6, 60, larg2, 3);
}

// ----------------- TELA 6: LADO A LADO -----------------
void tela6(const char* titulo, const char* rotulo1, const char* valorTexto1, const char* rotulo2, const char* valorTexto2) {
  desenhaCabecalho(titulo, "");
  u8g2.drawVLine(64, 13, 51);

  // Esquerda
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(4, 26, rotulo1);
  u8g2.setFont(u8g2_font_10x20_tn);
  u8g2.drawStr(4, 52, valorTexto1);

  // Direita
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(68, 26, rotulo2);
  u8g2.setFont(u8g2_font_10x20_tn);
  u8g2.drawStr(68, 52, valorTexto2);
}

// ----------------- TELA 7: BARRAS VERTICAIS -----------------
void tela7(const char* titulo, const char* rotulo1, const char* valorTexto1, int prop1, const char* rotulo2, const char* valorTexto2, int prop2) {
  desenhaCabecalho(titulo, "");
  
  // Barra 1
  u8g2.drawFrame(4, 18, 12, 44);
  int altura1 = (40 * prop1) / 100;
  if (altura1 > 0) u8g2.drawBox(6, 60 - altura1, 8, altura1);

  // Barra 2
  u8g2.drawFrame(112, 18, 12, 44);
  int altura2 = (40 * prop2) / 100;
  if (altura2 > 0) u8g2.drawBox(114, 60 - altura2, 8, altura2);

  // Textos
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(22, 26, rotulo1);
  u8g2.drawStr(22, 48, rotulo2);
  
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(22, 38, valorTexto1);
  u8g2.drawStr(22, 60, valorTexto2);
}

// ----------------- TELA 8: COMPARAÇÃO VERSUS -----------------
void tela8(const char* titulo, const char* rotulo1, const char* valorTexto1, const char* rotulo2, const char* valorTexto2) {
  desenhaCabecalho(titulo, "");
  
  // Top-Left
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(4, 25, rotulo1);
  u8g2.setFont(u8g2_font_7x14_tf);
  u8g2.drawStr(4, 38, valorTexto1);

  // Bottom-Right
  u8g2.setFont(u8g2_font_5x7_tf);
  int wRot2 = u8g2.getStrWidth(rotulo2);
  u8g2.drawStr(124 - wRot2, 48, rotulo2);
  u8g2.setFont(u8g2_font_7x14_tf);
  int wVal2 = u8g2.getStrWidth(valorTexto2);
  u8g2.drawStr(124 - wVal2, 61, valorTexto2);

  // Diagonal
  u8g2.drawLine(40, 62, 88, 15);
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(60, 42, "VS");
}


// =====================================================================

void setup() {
  u8g2.begin();
  Serial.begin(115200);
  
  pinMode(4, INPUT);  
  pinMode(34, INPUT); 

  for (int i = 0; i < GRAFICO_LARGURA; i++) {
    historico1[i] = 2048;
    historico2[i] = 2048;
  }
  for (int i = 0; i < 16; i++) bufferMedia1[i] = 0;

  sprintf(strIntervalo, "%dms", intervalo);
}

void loop() {
  tempoAtual = millis();

  if (tempoAtual - tempoAnteriorQualquer >= 5000) {
    tempoAnteriorQualquer = tempoAtual;
    contador++;
  }

  if (tempoAtual - tempoAnteriorMenu >= 500) {
    tempoAnteriorMenu = tempoAtual;
    piscarMensagem = !piscarMensagem;
  }

  if (tempoAtual - tempoAnterior >= (unsigned long)intervalo) {
    tempoAnterior = tempoAtual;

    // 1. LEITURA DE HARDWARE
    valorADC1 = analogRead(4);
    valorADC2 = analogRead(34);

    if (valorADC1 < valorMinimo1) valorMinimo1 = valorADC1;
    if (valorADC1 > valorMaximo1) valorMaximo1 = valorADC1;

    // 2. ATUALIZAÇÃO DOS HISTÓRICOS
    for (int i = 0; i < GRAFICO_LARGURA - 1; i++) {
      historico1[i] = historico1[i + 1];
      historico2[i] = historico2[i + 1];
    }
    historico1[GRAFICO_LARGURA - 1] = valorADC1;
    historico2[GRAFICO_LARGURA - 1] = valorADC2;

    // 3. CÁLCULOS
    float tensao1 = valorADC1 * (3.3f / 4095.0f);
    int percentual1 = map(valorADC1, 0, 4095, 0, 100);

    somaMedia1 -= bufferMedia1[idxMedia1];
    bufferMedia1[idxMedia1] = valorADC1;
    somaMedia1 += valorADC1;
    idxMedia1 = (idxMedia1 + 1) % 16;
    int media1 = somaMedia1 / 16;

    // 4. FORMATAÇÃO DE STRINGS BÁSICAS
    itoa(valorADC1, strAtual1, 10);
    itoa(valorADC2, strAtual2, 10);
    itoa(valorMinimo1, strMin1, 10);
    itoa(valorMaximo1, strMax1, 10);
    itoa(media1, strMedia1, 10);
    itoa(percentual1, strPercent1, 10);
    strcat(strPercent1, "%");
    dtostrf(tensao1, 4, 2, strTensao1);
    strcat(strTensao1, "V");

    // 5. CÁLCULO DE JANELAS DINÂMICAS PARA GRÁFICOS (Telas 3 e 4)
    int localMin6 = 4095, localMax6 = 0;
    int min7_1 = 4095, max7_1 = 0;
    int min7_2 = 4095, max7_2 = 0;
    char strMaxL6[10], strMinL6[10];

    if (tela == 3) {
      for (int i = 0; i < GRAFICO_LARGURA; i++) {
        if (historico1[i] < localMin6) localMin6 = historico1[i];
        if (historico1[i] > localMax6) localMax6 = historico1[i];
      }
      itoa(localMax6, strMaxL6, 10);
      itoa(localMin6, strMinL6, 10);
    }
    
    if (tela == 4) {
      for (int i = 0; i < GRAFICO_LARGURA; i++) {
        if (historico1[i] < min7_1) min7_1 = historico1[i];
        if (historico1[i] > max7_1) max7_1 = historico1[i];
        if (historico2[i] < min7_2) min7_2 = historico2[i];
        if (historico2[i] > max7_2) max7_2 = historico2[i];
      }
    }

    // 6. VALORES DE EXEMPLO PARA AS TELAS EDITÁVEIS
    int rpm          = map(valorADC1, 0, 4095, 0, 3000);      
    float correnteA  = map(valorADC1, 0, 4095, 0, 100) / 10.0f;  
    int potReal      = map(valorADC1, 0, 4095, 0, 1500);      
    int potAparente  = map(valorADC2, 0, 4095, 0, 1800);      
    int tempPainel   = map(valorADC1, 0, 4095, 20, 80);       

    char strRPM[12], strCorrente[12];
    char strPotReal[12], strPotAparente[12], strTempPainel[12];

    sprintf(strRPM, "%d RPM", rpm);
    dtostrf(correnteA, 4, 1, strCorrente); strcat(strCorrente, "A");
    sprintf(strPotReal, "%dW", potReal);
    sprintf(strPotAparente, "%dVA", potAparente);
    sprintf(strTempPainel, "%dC", tempPainel);

    int propRPM         = map(rpm, 0, 3000, 0, 100);
    int propCorrente    = map((int)(correnteA * 10), 0, 100, 0, 100);
    int propPotReal     = map(potReal, 0, 1500, 0, 100);
    int propPotAparente = map(potAparente, 0, 1800, 0, 100);

    // 7. RENDERIZAÇÃO DO DISPLAY
    u8g2.clearBuffer();

    switch (tela) {
      case 0: // Osciloscópio
        tela0(historico1, strIntervalo); 
        break;
      case 1: // Dashboard Split
        tela1(strAtual1, strMin1, strMax1, valorADC1, piscarMensagem); 
        break;
      case 2: // 4 Valores
        tela2(strAtual1, strTensao1, strPercent1, strMedia1); 
        break;
      case 3: // Panorama
        tela3(historico1, localMin6, localMax6, strAtual1, strMaxL6, strMinL6, strPercent1, valorADC1); 
        break;
      case 4: // Monitor Duplo
        tela4(historico1, historico2, min7_1, max7_1, min7_2, max7_2, strAtual1, strAtual2); 
        break;
        
      case 5: // Barras Horizontais (Editável)
        tela5("ESTRESSE APARENTE", "POT. REAL", strPotReal, propPotReal, "POT. APARENTE", strPotAparente, propPotAparente);
        break;
      case 6: // Lado a Lado (Editável)
        tela6("LADO A LADO", "POTENCIA W", strPotReal, "POTENCIA VA", strPotAparente);
        break;
      case 7: // Barras Verticais (Editável)
        tela7("BARRAS VERTICAIS", "ROTACAO RPM", strRPM, propRPM, "CORRENTE A", strCorrente, propCorrente);
        break;
      case 8: // Versus (Editável)
        tela8("COMPARACAO VERSUS", "TEMP. PAINEL", strTempPainel, "ESFORCO MOTOR", strRPM);
        break;
    }

    u8g2.sendBuffer(); 
  }
}
