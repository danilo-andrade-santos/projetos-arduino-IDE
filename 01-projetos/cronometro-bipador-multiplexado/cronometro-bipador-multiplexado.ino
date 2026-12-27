
// ---> 1 segundo = 0
// ---> 2 segundo = 1
// ---> 3 segundo = 2
// ---> 4 segundo = 3
// ---> 5 segundo = 4
// ---> 6 segundo = 5
// ---> 7 segundo = 6
// ---> 8 segundo = 7
// ---> 9 segundo = 8
// ---> 10 segundo = 9

//--------------------------------------------------------------------------------------------------------------------------------------------------------------------

//D - 5, C- 4, B - 3, A - 2;

void conversor(int numero, int digito){
  
  if (digito == 1){
    digitalWrite(9,LOW);
    digitalWrite(8,HIGH);
  } else if (digito == 2){
    digitalWrite(9,HIGH);
    digitalWrite(8,LOW);
  }

  for (int i = 3; i >= 0; i--){
    if (bitRead(numero,i) == 1){
      digitalWrite(i+2,HIGH);
    } else {
      digitalWrite(i+2,LOW);
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

void bip(int bips){
  static unsigned long momento = 0, tempoLed = 500/bips; // Basicamente periodo que o led fica desligado ou ligado


  if (momento == 0){ // Se Não Tiver começado ainda
    momento = millis(); // Grava o Millis() do Momento
  }

  unsigned long momento_reset = momento + 60000; // 10 Segundos após o inicio

  if (millis() < momento + 1000){
  //----------------------------------------- // Operação Liga Desliga
    static unsigned long momento_led = 0;

    if (momento_led == 0){ // Se Não Tiver começado ainda
      momento_led = millis(); // Grava o Millis() do Momento do led
    }

    if (momento_led + tempoLed > millis()){  
      digitalWrite(13,HIGH);
    } else {
      digitalWrite(13,LOW);
    }

    if (millis() > momento_led + (2 * tempoLed)){
      momento_led = 0;
    }
  
  //-----------------------------------------
  } else if (millis() > momento_reset){ 
    momento = 0;

  } else {
    digitalWrite(13,LOW);
  }

}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

int numero_da_vez_uni(){
  static unsigned long momento = 0;

  if (momento == 0){
    momento = millis();
  }

  if (millis() > momento + 10000){
    momento = 0;
  } 

  if (millis() > momento + 9000){
    return 9;
  } else if (millis() > momento + 8000){
    return 8;
  } else if (millis() > momento + 7000){
    return 7;
  } else if (millis() > momento + 6000){
    return 6;
  } else if (millis() > momento + 5000){
    return 5;
  } else if (millis() > momento + 4000){
    return 4;
  } else if (millis() > momento + 3000){
    return 3;
  } else if (millis() > momento + 2000){
    return 2;
  } else if (millis() > momento + 1000){
    return 1;
  } else if (millis() > momento){
    return 0;

  }
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

int numero_da_vez_dez(){
  static unsigned long momento = 0;

  if (momento == 0){
    momento = millis();
  }

  if (millis() > momento + 60000){
    momento = 0;
  } 

  if (millis() > momento + 50000){
    return 5;
  } else if (millis() > momento + 40000){
    return 4;
  } else if (millis() > momento + 30000){
    return 3;
  } else if (millis() > momento + 20000){
    return 2;
  } else if (millis() > momento + 10000){
    return 1;
  } else if (millis() > momento){
    return 0;

  }
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

void setup() {
  // put your setup code here, to run once:
  for (int i = 2; i <= 5; i++){pinMode(i,OUTPUT);} // D-C-B-A
  pinMode(13,OUTPUT); // bip
  pinMode(9,OUTPUT);
  pinMode(8,OUTPUT);
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

void loop() { //  Os delays de 4 ms criam um problema no time do négocio

  bip(1);
  conversor(numero_da_vez_uni(), 2);
  delay(4);              // mantém a unidade visível por 4 ms
  conversor(numero_da_vez_dez(), 1);
  delay(4);              // mantém a dezena visível por 4 ms

}
