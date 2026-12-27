#include <Wire.h>
#include <LiquidCrystal_I2C.h>

int senha_usuario[3];
int senha_correta[3];

const int branco = 1, azul = 2, vermelho = 3, amarelo = 4;

LiquidCrystal_I2C lcd(0x27, 16, 2);

//--------------------------------------------------------------------------------------------------------------------------//

bool acertou_ou_errou(){
  for(int i=0; i < 3; i++){
    if (senha_usuario[i] != senha_correta[i]){
      return false;
    }
  }
  return true;
}

//--------------------------------------------------------------------------------------------------------------------------//

void comparador(){

  for(int i; i <=6; i++){
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("Avaliando Senha!");
    lcd.setCursor(0, 1);
    lcd.print(" ---Arduino---  ");
    delay(300);
    lcd.clear();
  }

  if (senha_usuario[0] == senha_correta[0]){
    
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("Primeiro Digito: ");
    lcd.setCursor(0, 1);
    delay(200);
    lcd.print("    CORRETO!!   ");
    reacao(1);
    delay(500);
    lcd.clear();


  } else {
    
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("Primeiro Digito: ");
    lcd.setCursor(0, 1);
    delay(200);
    lcd.print("     ERRADO!!   ");
    reacao(0);
    delay(500);
    lcd.clear();

  }
  
  if (senha_usuario[1] == senha_correta[1]){
      
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("Segundo Digito: ");
    lcd.setCursor(0, 1);
    delay(200);
    lcd.print("    CORRETO!!   ");
    reacao(1);
    delay(500);
    lcd.clear();

  } else {
    
      
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("Segundo Digito: ");
    lcd.setCursor(0, 1);
    delay(200);
    lcd.print("     ERRADO!!   ");
    reacao(0);
    delay(500);
    lcd.clear();

  }
    if (senha_usuario[2] == senha_correta[2]){
      
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("Terceiro Digito: ");
    lcd.setCursor(0, 1);
    delay(200);
    lcd.print("    CORRETO!!   ");
    reacao(1);
    delay(500);
    lcd.clear();

  } else {
      
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("Terceiro Digito: ");
    lcd.setCursor(0, 1);
    delay(200);
    lcd.print("     ERRADO!!   ");
    reacao(0);
    delay(500);
    lcd.clear();

  }
}

//--------------------------------------------------------------------------------------------------------------------------//

int botao_pressionado(){
  while (true){
    if (analogRead(A0) > 400){return branco;} // Branco
    if (analogRead(A1) > 400){return azul;} // Azul
    if (analogRead(A2) > 400){return vermelho;} // Vermelho
    if (analogRead(A3) > 400){return amarelo;} // Amarelo
  }
}
//--------------------------------------------------------------------------------------------------------------------------//

void armazenamento_array(){

  int i = 0;
  while (true){ // primeiro botão no array

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Primeiro Botao: ");

    int botao = botao_pressionado();
    if (branco == botao){
      senha_usuario[0] = 1;
      
      lcd.setCursor(0, 1);
      lcd.print("     Branco!    ");
      delay(1000);
      break;

    } else if (azul == botao){
      senha_usuario[0] = 2;
      
      lcd.setCursor(0, 1);
      lcd.print("      Azul!     ");
      delay(1000);
      break;  

    } else if (vermelho == botao){
      senha_usuario[0] = 3;
      
      lcd.setCursor(0, 1);
      lcd.print("    Vermelho!  ");
      delay(1000);
      break;

    } else if (amarelo == botao){
      senha_usuario[0] = 4;
      
      lcd.setCursor(0, 1);
      lcd.print("    Amarelo!    ");
      delay(1000);
      break;
    }
  }
  while (true){ // segundo botão no array

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Segundo Botao: ");

    int botao = botao_pressionado();
    if (branco == botao){
      senha_usuario[1] = 1;
      
      lcd.setCursor(0, 1);
      lcd.print("     Branco!    ");
      delay(1000);
      break;

    } else if (azul == botao){
      senha_usuario[1] = 2;
      
      lcd.setCursor(0, 1);
      lcd.print("      Azul!     ");
      delay(1000);
      break;  

    } else if (vermelho == botao){
      senha_usuario[1] = 3;
      
      lcd.setCursor(0, 1);
      lcd.print("    Vermelho!  ");
      delay(1000);
      break;

    } else if (amarelo == botao){
      senha_usuario[1] = 4;
      
      lcd.setCursor(0, 1);
      lcd.print("    Amarelo!    ");
      delay(1000);
      break;
    }
  }
  while (true){ // terceiro botão no array

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Terceiro Botao: ");

    int botao = botao_pressionado();
    if (branco == botao){
      senha_usuario[2] = 1;
      
      lcd.setCursor(0, 1);
      lcd.print("     Branco!    ");
      delay(1000);
      break;

    } else if (azul == botao){
      senha_usuario[2] = 2;
      
      lcd.setCursor(0, 1);
      lcd.print("      Azul!     ");
      delay(1000);
      break;  

    } else if (vermelho == botao){
      senha_usuario[2] = 3;
      
      lcd.setCursor(0, 1);
      lcd.print("    Vermelho!  ");
      delay(1000);
      break;

    } else if (amarelo == botao){
      senha_usuario[2] = 4;
      
      lcd.setCursor(0, 1);
      lcd.print("    Amarelo!    ");
      delay(1000);
      break;
    }
  }
  lcd.clear();
  return; // deve retornar a array senha_usuario
}

//--------------------------------------------------------------------------------------------------------------------------//

void reacao(int n){  //se for 0 é erro, se for 1 é acerto

  if (n == 0){
    digitalWrite(3,LOW);
    delay(450);
    digitalWrite(3,HIGH);
    delay(200);
    digitalWrite(3,LOW);
    delay(450);
    digitalWrite(3,HIGH);
  } else {
    digitalWrite(2,LOW);
    delay(1000);
    digitalWrite(2,HIGH);
  }

}

//--------------------------------------------------------------------------------------------------------------------------//

void boas_vindas(){

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Teste LCD I2C");
  lcd.setCursor(0, 1);
  lcd.print("Arduino");
  delay(2000);
  lcd.clear();
  for(int i=0; i <=6; i++){
    delay(200);
    lcd.setCursor(0, 0);
    lcd.print("JOGO: Senhas");
    lcd.setCursor(0, 1);
    lcd.print("---Arduino---");
    delay(300);
    lcd.clear();
  }
  delay(500);
  lcd.setCursor(0,0);
  lcd.print("REGRAS:");
  lcd.setCursor(0,1);
  lcd.print("Existem 4 cores ");
  delay(1500);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("REGRAS:");
  lcd.setCursor(0,1);
  lcd.print("  E 4 Botoes,   ");
  delay(1500);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("REGRAS:");
  lcd.setCursor(0,1);
  lcd.print(" A Senha Possui:");
  delay(100);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("REGRAS:");
  lcd.setCursor(0,1);
  lcd.print("   3 Digitos!   ");
  delay(1500);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("REGRAS:");
  lcd.setCursor(0,1);
  lcd.print("Tente Descobrir!");
  delay(1500);
  lcd.clear();

}

//--------------------------------------------------------------------------------------------------------------------------//

void setup() {
  
  senha_correta[0] = random(1,5);
  senha_correta[1] = random(1,5);
  senha_correta[2] = random(1,5);

  pinMode(2,OUTPUT);
  pinMode(3,OUTPUT);
  digitalWrite(3,HIGH);
  digitalWrite(2,HIGH);

  lcd.init();
  lcd.backlight();

  boas_vindas();

  while (true){

    armazenamento_array();

    comparador(); // + reacao dos bips

    if (acertou_ou_errou()){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("   Parabens!!!  ");
      lcd.setCursor(0, 1);
      lcd.print("  Voce Venceu!  ");
      reacao(1);
      reacao(1);
      delay(1000);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("  FIM DE JOGO!  ");
      delay(1000);
      lcd.clear();
      break;
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("      VISH!     ");
      lcd.setCursor(0, 1);
      lcd.print("  Voce Errou!  ");
      delay(500);
      reacao(0);
      delay(1000);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("TENTE NOVAMENTE! ");
      delay(1000);
      lcd.clear();
    }
  }
}

//--------------------------------------------------------------------------------------------------------------------------//

void loop() {
  // nada aqui
}
