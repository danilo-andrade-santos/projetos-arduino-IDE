#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// --- Configurações de Pinos ---
#define DHTPIN 5
#define DHTTYPE DHT11
#define PIN_GAS A1
#define PIN_LDR A0

// Encoder Rotativo
#define ENCODER_CLK 3  // Interrupção 1
#define ENCODER_DT  2  // Interrupção 0
#define ENCODER_SW  4

// Pino padrão do SD Card no Arduino Uno/Nano (CS/SS)
const int chipSelect = 10; 

// --- Configuração de Sensibilidade do Gás/Fumaça ---
int limiarFumaca = 100; // Alterado para 100 conforme solicitado (Ultra sensível)

// --- Inicialização dos Componentes ---
LiquidCrystal_I2C lcd(0x27, 16, 2); 
DHT dht(DHTPIN, DHTTYPE);

// --- Variáveis Globais e de Controle ---
float temperatura = 0.0;
float umidade = 0.0;
int luminosidade = 0;
int nivelGas = 0;
bool temFumaca = false;

// Controle de tempo (millis)
unsigned long tempoAnteriorSD = 0;
const long intervaloSD = 1000; 

unsigned long tempoAnteriorSensores = 0;
const long intervaloSensores = 2000; 

unsigned long tempoAnteriorSerial = 0;
const long intervaloSerial = 500; // Envia dados para o Plotter a cada 500ms (Gráfico suave)

// Controle do Encoder e IHM
volatile int posicaoMenu = 0;
int totalOpcoes = 5; 
volatile bool noSubMenu = false;         
volatile bool precisaAtualizarTela = true; 

// Variáveis para debounce do botão e giro
unsigned long ultimoTempoBotao = 0;
const int debounceDelay = 200;

// Interrupção do Encoder
void lerEncoder() {
  static unsigned long ultimoTempoInterrupcao = 0;
  unsigned long tempoInterrupcao = millis();
  
  if (tempoInterrupcao - ultimoTempoInterrupcao > 15) {
    if (digitalRead(ENCODER_DT) != digitalRead(ENCODER_CLK)) {
      if (!noSubMenu) posicaoMenu++;
    } else {
      if (!noSubMenu) posicaoMenu--;
    }
    
    if (posicaoMenu < 0) posicaoMenu = totalOpcoes - 1;
    if (posicaoMenu >= totalOpcoes) posicaoMenu = 0;
    
    precisaAtualizarTela = true;
    ultimoTempoInterrupcao = tempoInterrupcao;
  }
}

void setup() {
  // Inicializa a Serial a 9600 bps para o Serial Plotter
  Serial.begin(9600);
  
  pinMode(ENCODER_CLK, INPUT_PULLUP);
  pinMode(ENCODER_DT, INPUT_PULLUP);
  pinMode(ENCODER_SW, INPUT_PULLUP);
  pinMode(PIN_GAS, INPUT);
  pinMode(PIN_LDR, INPUT);
  
  attachInterrupt(digitalPinToInterrupt(ENCODER_CLK), lerEncoder, RISING);
  
  dht.begin();
  lcd.init();
  lcd.backlight();
  
  // --- TELA DE INTRODUÇÃO ---
  lcd.setCursor(0, 0);
  lcd.print(F("Retrofitting    "));
  lcd.setCursor(0, 1);
  lcd.print(F("Torno ETEC 2026 "));
  delay(3000);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("SENSORES PAINEL "));
  lcd.setCursor(0, 1);
  lcd.print(F("DE CONTROLE     "));
  delay(3000);
  lcd.clear();
  
  // --- Inicialização do Cartão SD ---
  lcd.setCursor(0, 0);
  if (!SD.begin(chipSelect)) {
    lcd.print(F("Erro cartao SD! "));
    while (1); 
  }
  lcd.print(F("SD Inicializado!"));
  delay(1500);
  lcd.clear();
  
  if (!SD.exists("dados.csv")) {
    File meuArquivo = SD.open("dados.csv", FILE_WRITE);
    if (meuArquivo) {
      meuArquivo.println(F("Tempo(ms);Temperatura(C);Umidade(%);Luminosidade(%);Presenca_Fumaca"));
      meuArquivo.close();
    }
  }

  tempoAnteriorSD = millis(); 
  tempoAnteriorSensores = millis();
  tempoAnteriorSerial = millis();
  atualizarIHM();             
}

void loop() {
  unsigned long tempoAtual = millis();

  // --- LEITURA DOS SENSORES (A cada 2 segundos) ---
  if (tempoAtual - tempoAnteriorSensores >= intervaloSensores) {
    tempoAnteriorSensores = tempoAtual;
    
    temperatura = dht.readTemperature();
    umidade = dht.readHumidity();
    
    if (isnan(temperatura)) temperatura = 0.0;
    if (isnan(umidade)) umidade = 0.0;

    int leituraLDR = analogRead(PIN_LDR);
    luminosidade = map(leituraLDR, 0, 1023, 0, 100); 

    nivelGas = analogRead(PIN_GAS);
    temFumaca = (nivelGas > limiarFumaca); 
  }

  // --- ARDUINO SERIAL PLOTTER (Formatação com nomes exatos) ---
  if (tempoAtual - tempoAnteriorSerial >= intervaloSerial) {
    tempoAnteriorSerial = tempoAtual;
    
    // Formato padrão da IDE: Nome:Valor,Nome2:Valor2...
    Serial.print(F("Temperatura:"));
    Serial.print(temperatura, 1);
    Serial.print(F(",Umidade:"));
    Serial.print(umidade, 1);
    Serial.print(F(",Luminosidade:"));
    Serial.print(luminosidade);
    Serial.print(F(",Nivel_Fumaca:"));
    Serial.println(nivelGas); // Usa o valor analógico para desenhar o gráfico subindo
  }

  // --- GRAVAÇÃO NO CARTÃO SD ---
  if (tempoAtual - tempoAnteriorSD >= intervaloSD) {
    tempoAnteriorSD = tempoAtual;
    gravarDadosSD(tempoAtual);
  }

  // --- TRATAMENTO DO BOTÃO DO ENCODER ---
  if (digitalRead(ENCODER_SW) == LOW) {
    if (tempoAtual - ultimoTempoBotao > debounceDelay) {
      noSubMenu = !noSubMenu; 
      precisaAtualizarTela = true;
      ultimoTempoBotao = tempoAtual;
    }
  }

  // --- GERENCIADOR DA IHM ---
  if (precisaAtualizarTela) {
    atualizarIHM();
    precisaAtualizarTela = false;
  }
  
  static unsigned long ultimoTempoDadosTela = 0;
  if (noSubMenu && (tempoAtual - ultimoTempoDadosTela > 250)) {
     atualizarDadosSubMenu();
     ultimoTempoDadosTela = tempoAtual;
  }
}

// --- Função de Gravação no Cartão SD ---
void gravarDadosSD(unsigned long tempoMs) {
  File meuArquivo = SD.open("dados.csv", FILE_WRITE);
  if (meuArquivo) {
    meuArquivo.print(tempoMs);
    meuArquivo.print(F(";"));
    meuArquivo.print(temperatura, 1);
    meuArquivo.print(F(";"));
    meuArquivo.print(umidade, 1);
    meuArquivo.print(F(";"));
    meuArquivo.print(luminosidade);
    meuArquivo.print(F(";"));
    meuArquivo.println(temFumaca ? F("SIM") : F("NAO"));
    meuArquivo.close();
  }
}

// --- Desenho das Telas Principais ---
void atualizarIHM() {
  lcd.clear();
  
  if (!noSubMenu) {
    lcd.setCursor(0, 0);
    lcd.print(F("  Selecione:   "));
    
    lcd.setCursor(0, 1);
    switch (posicaoMenu) {
      case 0: lcd.print(F("< TEMPERATURA  >")); break;
      case 1: lcd.print(F("<   UMIDADE    >")); break;
      case 2: lcd.print(F("< LUMINOSIDADE >")); break;
      case 3: lcd.print(F("< DETECCAO GAS >")); break;
      case 4: lcd.print(F("< RUNTIME SIST >")); break;
    }
  } else {
    lcd.setCursor(0, 0);
    switch (posicaoMenu) {
      case 0: lcd.print(F("TEMPERATURA INT:")); break;
      case 1: lcd.print(F("UMIDADE INTERNA:")); break;
      case 2: lcd.print(F("LUMINOSIDADE:   ")); break;
      case 3: lcd.print(F("STATUS DO PAINEL")); break; // Voltado para o modo limpo normal
      case 4: lcd.print(F("TEMPO ATIVO(s): ")); break;
    }
    atualizarDadosSubMenu();
  }
}

// --- Atualização dos Dados em Tempo Real nos Submenus ---
void atualizarDadosSubMenu() {
  lcd.setCursor(0, 1);
  lcd.print(F("                ")); 
  lcd.setCursor(0, 1);
  
  switch (posicaoMenu) {
    case 0:
      lcd.print(temperatura, 1);
      lcd.print(F(" C"));
      break;
    case 1:
      lcd.print(umidade, 1);
      lcd.print(F(" % HR"));
      break;
    case 2:
      lcd.print(luminosidade);
      lcd.print(F(" %"));
      break;
    case 3:
      // Modo normal restaurado!
      if (temFumaca) {
        lcd.print(F("ALERT: FUMACA!!"));
      } else {
        lcd.print(F("Ar Limpo/Normal"));
      }
      break;
    case 4:
      lcd.print(millis() / 1000);
      lcd.print(F(" segundos"));
      break;
  }
}
