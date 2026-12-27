#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

String nome[10] = {"vazio"};
float tamanho[10] = {0};
float valor[10] = {0};
int quantidade[10] = {0};

const int RED_PIN = 9;
const int GREEN_PIN = 10;
const int BLUE_PIN = 11;

//---------------------------------------------------------------------------------------------------------------

void manual(){ // citar que o cadastro só suporta até 10 produtos diferentes

}

//---------------------------------------------------------------------------------------------------------------

// informações do produto: nome, tamanho (m³), valor, quantidade

float cadastro(float total_disponivel){ 

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Direita = Cadas.");
  lcd.setCursor(0, 1);
  lcd.print("Esquerda = Reti.");
  delay(1500);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Deseja Cadastrar");
  lcd.setCursor(0, 1);
  lcd.print("  Ou Retirar ?  ");

  while (true){
    int b = botao_pressionado();

    if (b == 0) {
      // Nenhum botão pressionado dentro do timeout, sai da função
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Nenhum botao");
      lcd.setCursor(0,1);
      lcd.print("detectado");
      delay(1500);
      return 999; // ou outro código que faça sentido para cancelar
  }

    if (b == 7){ // direita = sim
      float p = cadastro_positivo(total_disponivel);
      if (p == 999){
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Acabou o Espaco!");
        lcd.setCursor(0, 1);
        lcd.print("10/10 produtos! ");
        delay(2000);
        lcd.clear();
        return 999;
      } else if (p == 333){
        return 999;
      } else {
        return p; // novo total_disponivel
      }
    } else if (b == 8){ // esquerda = nao
      float n = cadastro_negativo(total_disponivel);
      return n;
    } else if (b == 6){ // branco = cancelar
      return 999;
    } else {
      // Mostra mensagem uma vez só, evita limpar tela a cada iteração
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Pressione Um");
      lcd.setCursor(0, 1);
      lcd.print("Botao Valido!");
      delay(1000);

      // Reexibe mensagem original, mas SEM chamar botao_pressionado de novo aqui,
      // pois no começo do while já tem essa chamada.
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Direita = Cadas.");
      lcd.setCursor(0, 1);
      lcd.print("Esquerda = Reti.");
      delay(1500);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Deseja Cadastrar");
      lcd.setCursor(0, 1);
      lcd.print("  Ou Retirar ?  ");
    }
  }
}


//---------------------------------------------------------------------------------------------------------------

int posicao_disponivel(){ // retornara a posição disponivel no array para inserir o próximo item cadastrado

  int i = 0;

  while (i <= 10){
    
    if (nome[i].equals("vazio") && tamanho[i] == 0 && valor[i] == 0 && quantidade[i] == 0){
      return i;
    }

    i++;
  }

  return 999; // sinal de que não existe mais espaço

}

//---------------------------------------------------------------------------------------------------------------

float cadastro_positivo(float total_disponivel){

  int pd = posicao_disponivel();

  if (pd == 999){
    return 999;
  }

  // informações do produto
  nome[pd] = coletor_nome();
  tamanho[pd] = coletor_tamanho(total_disponivel);
  valor[pd] = coletor_valor();
  quantidade[pd] = coletor_quantidade(total_disponivel,tamanho[pd]);

  if (tamanho[pd] == 999){
    nome[pd] = "vazio";
    tamanho[pd] = 0;
    valor[pd] = 0;
    quantidade[pd] = 0;
    return 333;
  }

  total_disponivel = total_disponivel - (tamanho[pd]*quantidade[pd]);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Cadastro OK!");
  lcd.setCursor(0, 1);
  lcd.print("Valores Validos!");
  delay(1500);
  lcd.clear();
  return total_disponivel;
  
}

//---------------------------------------------------------------------------------------------------------------

String coletor_nome(){

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Nome-PROD:      ");

  String texto = auxiliar_nome();

  lcd.setCursor(0, 1);
  lcd.print(texto);
  delay(1000);
  lcd.clear();
  return texto;

}

//---------------------------------------------------------------------------------------------------------------

float coletor_tamanho(float total){ // feito pelo potenciometro

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Tamanho do PROD:");

  while(true){

    float valor = auxiliar_armazenamento();

    lcd.setCursor(0, 1);
    lcd.print("Recebido: "); lcd.print(valor); lcd.print(" m^3");
    delay(1000);
    lcd.clear();

    if (valor > total){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Tamanho Excedente!");
      lcd.setCursor(0, 1);
      lcd.print("Nao Cabe No EST.");
      delay(1000);
      lcd.clear();
      return 999;
    } else {
      return valor;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------

int tamanho_poten(long int lim){

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Potenciometro:");

  while(true){

    int i = analogRead(A0);
    float mp = ((float)i / 1023.0) * lim;
    lcd.setCursor(0, 1);
    lcd.print("Valor: "); lcd.print(mp);

    if (digitalRead(7) == LOW){
      
      setColor(255, 255, 255);
      delay(500);
      setColor(0,0,0);
      int mp_arredondado = round(mp);
      return mp_arredondado;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------

float coletor_valor(){
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Valor/Preco(RS):");

  float valor = auxiliar_armazenamento();

  lcd.setCursor(0, 1);
  lcd.print("Unidade: "); lcd.print(valor);
  delay(1000);
  lcd.clear();
  return valor;

}

//---------------------------------------------------------------------------------------------------------------

int coletor_quantidade(float total_disponivel, float tamanho_produto){ // tenho que trazer esses valores e fazer eles virem comigo

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Quantidade:");

  float lim = total_disponivel/tamanho_produto;

  int valor = round(tamanho_poten(lim));

  lcd.setCursor(0, 1);
  lcd.print("Recebido: "); lcd.print(valor);
  delay(1000);
  lcd.clear();
  return valor;

}

//---------------------------------------------------------------------------------------------------------------

int cadastro_negativo(int total_disponivel){ // no final precisa reorganizar a lista, encobrindo buracos abertos
  
}

//---------------------------------------------------------------------------------------------------------------

void adicionar(){

}

//---------------------------------------------------------------------------------------------------------------

void retirar(){

}

//---------------------------------------------------------------------------------------------------------------

void visualizar(){

}

//---------------------------------------------------------------------------------------------------------------

void funcao_principal(String nome, float total){

  static int i = 0;

  if (i == 0){ 
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Iniciando Proj.");
    lcd.setCursor(0, 1);
    lcd.print("Abrindo MENU");
    delay(333);
    lcd.print(".");
    delay(333);
    lcd.print(".");
    delay(333);
    lcd.print(".");
    lcd.clear();
    i = 999;
  }

/*

Regra dos Botões:

1 - amarelo - Botão de Regras
2 - azul - Vizualizar Estoque {
  2.1 - ciano - esquerda (pino 13)
  2.2 - rosa - direita (pino 12)
}
3 - verde - Adicionar ao Estoque
4 - vermelho - Retirar do Estoque
5 - roxo - Modo de Cadastro de Produto
6 - branco - botão de OK!/Confirmação


*/

  while (true){

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Defina A Funcao:");

    int b = botao_pressionado();

    switch (b){
      case 1:
        lcd.setCursor(0, 1);
        lcd.print("--> Manual");
        delay(1000);
        lcd.clear();
        manual(); // a função desejada 1 - amarelo - Botão de Regras
        break;
      case 2:
        lcd.setCursor(0, 1);
        lcd.print("Visualizar ARM.");
        delay(1000);
        lcd.clear();
        visualizar();// a função desejada 2 - azul - Vizualizar Estoque { 2.1 - ciano - esquerda (pino 13) 2.2 - rosa - direita (pino 12) }
        break;
      case 3:
        lcd.setCursor(0, 1);
        lcd.print(nome); lcd.print("(+)");
        delay(1000);
        lcd.clear();
        adicionar();// a função desejada 3 - verde - Adicionar ao Estoque
        break;
      case 4:
        lcd.setCursor(0, 1);
        lcd.print(nome); lcd.print("(-)");
        delay(1000);
        lcd.clear();
        retirar();// a função desejada 4 - vermelho - Retirar do Estoque
        break;
      case 5:
        lcd.setCursor(0, 1);
        lcd.print("Modo De Cadastro");
        delay(1000);
        lcd.clear();
        float total_disponivel = total;
        total_disponivel = cadastro(total_disponivel);// a função desejada 5 - roxo - Modo de Cadastro de Produto
        if (total_disponivel == 999){ // se der erro no cadastro, retorna meu valor antigo
          total_disponivel = total;
          break;
        }
        break;
      case 6:
        lcd.setCursor(0, 1);
        lcd.print("-->Indisponivel");
        delay(1000);
        lcd.clear();
        // a função desejada 6 - branco - botão de OK!/Confirmação
        break;
      case 7: // pino 12
        lcd.setCursor(0, 1);
        lcd.print("-->Indisponivel");
        delay(1000);
        lcd.clear();
        // a função desejada (direita)
        break;
      case 8: // pino 13
        lcd.setCursor(0, 1);
        lcd.print("-->Indisponivel");
        delay(1000);
        lcd.clear();
        // a função desejada (esquerda)
        break;
      default:
        lcd.setCursor(0, 1);
        lcd.print("Nenhum conhecido");
        delay(1000);
        lcd.clear();
        break;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------

float informacao_armazenamento(){

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ARM-Max:     m^3");

  float valor = auxiliar_armazenamento();

  lcd.setCursor(0, 1);
  lcd.print("Recebido: "); lcd.print(valor);
  delay(1000);
  lcd.clear();
  return valor;

}

//---------------------------------------------------------------------------------------------------------------

float auxiliar_armazenamento(){

    while (true){
      if (Serial.available() > 0) {
      String texto = Serial.readStringUntil('\n');
      texto.trim();  // Remove espaços e quebras de linha
      float valor = texto.toFloat();
      Serial.print("Recebido: "); Serial.println(valor);
      return valor;
    }
  }

}

//---------------------------------------------------------------------------------------------------------------

String informacao_nome(){

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Nome-ARM:       ");

  String texto = auxiliar_nome();

  lcd.setCursor(0, 1);
  lcd.print(texto);
  delay(1000);
  lcd.clear();
  return texto;

}

//---------------------------------------------------------------------------------------------------------------

String auxiliar_nome(){

  while (true){
    if (Serial.available() > 0) {
    String texto = Serial.readStringUntil('\n');
    texto.trim();  // Remove espaços e quebras de linha
    Serial.println("Recebido: " + texto);
    return texto;
    }
  }

}

//---------------------------------------------------------------------------------------------------------------

void boas_vindas(){

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("     PROJETO:   ");
  lcd.setCursor(0, 1);
  lcd.print("   Arduino UNO  ");
  delay(1000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("----CONTROLE----");
  lcd.setCursor(0, 1);
  lcd.print("---DE ESTOQUE---");
  delay(2000);
  lcd.clear();

}

//---------------------------------------------------------------------------------------------------------------


/*

Regra dos Botões:

1 - amarelo - Botão de Regras
2 - azul - Vizualizar Estoque {
  2.1 - ciano - esquerda (pino 13)
  2.2 - rosa - direita (pino 12)
}
3 - verde - Adicionar ao Estoque
4 - vermelho - Retirar do Estoque
5 - roxo - Modo de Cadastro de Produto
6 - branco - botão de OK!/Confirmação


*/

//---------------------------------------------------------------------------------------------------------------

int botao_pressionado() {
  unsigned long startTime = millis();
  while (true) {
    // Timeout de 10 segundos para evitar travamento
    if (millis() - startTime > 10000) {
      return 0; // Nenhum botão pressionado dentro do tempo
    }

    if (digitalRead(2) == LOW){ 
      setColor(255,255,0);
      delay(500);
      setColor(0,0,0);
      return 1;
    }
    if (digitalRead(3) == LOW){ 
      setColor(0,0,255);
      delay(500);
      setColor(0,0,0);
      return 2;
    }
    if (digitalRead(4) == LOW){ 
      setColor(0,255,0);
      delay(500);
      setColor(0,0,0);
      return 3;
    }
    if (digitalRead(5) == LOW){ 
      setColor(255,0,0);
      delay(500);
      setColor(0,0,0);
      return 4;
    }
    if (digitalRead(6) == LOW){ 
      setColor(255, 0, 255);
      delay(500);
      setColor(0,0,0);
      return 5;
    }
    if (digitalRead(7) == LOW){ 
      setColor(255, 255, 255);
      delay(500);
      setColor(0,0,0);
      return 6;
    }
    if (digitalRead(12) == LOW){ 
      setColor(0, 255, 255);
      delay(500);
      setColor(0,0,0);
      return 7;
    }
    if (digitalRead(13) == LOW){ 
      setColor(255, 20, 147);
      delay(500);
      setColor(0,0,0);
      return 8;
    }
    delay(10);
  }
}


//---------------------------------------------------------------------------------------------------------------

void setColor(int r, int g, int b) {

  analogWrite(RED_PIN, 255 - r);     // Inversão para anodo comum
  analogWrite(GREEN_PIN, 255 - g);
  analogWrite(BLUE_PIN, 255 - b);

}

//---------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------

void setup() {

  Serial.begin(9600);

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);

  digitalWrite(9,HIGH);
  digitalWrite(10,HIGH);
  digitalWrite(11,HIGH);

  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  pinMode(5, INPUT_PULLUP);
  pinMode(6, INPUT_PULLUP);
  pinMode(7, INPUT_PULLUP);

  // botões direita e esquerda:

  pinMode(12, INPUT_PULLUP); // DIREITA
  pinMode(13, INPUT_PULLUP); // ESQUERDA

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Teste LCD I2C");
  lcd.setCursor(0, 1);
  lcd.print("Arduino UNO");
  delay(2000);
  lcd.clear();

  boas_vindas();
  manual();
  String nome = informacao_nome();
  float armazenamento = informacao_armazenamento();

  funcao_principal(nome, armazenamento);

}

//---------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------

void loop() {
  // nada aqui
}

//---------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------
