  int const buzzer = 3, led_verde = 4, led_azul = 5, led_vermelho = 6, b = 7, c = 8, d = 9, a = 10;
  int i=0,j=1,k=1,n=0,l=0,num=0,q,p;
  unsigned long t,t1,t2,t3;

void setup() {
  Serial.begin(115200);
  Serial.println("Comunicação Serial Estabelecida!!");
  pinMode(3, OUTPUT);   // buzzer
  pinMode(4, OUTPUT);   // led_verde
  pinMode(5, OUTPUT);   // led_azul
  pinMode(6, OUTPUT);   // led_vermelho
  pinMode(7, OUTPUT);   // b
  pinMode(8, OUTPUT);   // c
  pinMode(9, OUTPUT);   // d
  pinMode(10, OUTPUT);  // a

    t = millis() + 3000; 
    t1 = t + 10000;
    t2 = t1 + 3000;
    t3 = t2 + 10000;
}

void loop() {



  if (n == 0){
    t = millis() + 3000; 
    t1 = t + 10000;
    t2 = t1 + 3000;
    t3 = t2 + 10000;
    n = 1;
  }

  if (i == 0){
    if (t <= millis()){
      digitalWrite(led_verde,HIGH);
      digitalWrite(led_vermelho,LOW);
      digitalWrite(led_azul,LOW);
      i = 1;
      j = 0;
      q = 0;
      p = 1;
    }
  }
  if (j == 0){
    if (t1 <= millis()){
      digitalWrite(led_azul,HIGH);
      digitalWrite(led_verde,LOW);
      digitalWrite(led_vermelho,LOW);
      j = 1;
      k = 0;
    }
  }
  if (k == 0){
    if (t2 <= millis()){
      digitalWrite(led_vermelho,HIGH);
      digitalWrite(led_verde,LOW);
      digitalWrite(led_azul,LOW);
      k = 1;
      l = 0;
      p = 0;
      q = 1;
    }
  }
  if (l == 0){
    if (t3 <= millis()){
      digitalWrite(led_vermelho,LOW);
      digitalWrite(led_verde,LOW);
      digitalWrite(led_azul,HIGH);
      n = 0;
      i = 0;
    }
  }
    if(t3-9000 <= millis() && p == 0){
      num = 9;
    }
    if(t1-9000 <= millis() && q == 0){
      num = 9;
    }

    if(t3-8000 <= millis() && p == 0){
      num = 8;
    }
    if(t1-8000 <= millis() && q == 0){
      num = 8;
    }

    if(t3-7000 <= millis() && p == 0){
      num = 7;
    }
    if(t1-7000 <= millis() && q == 0){
      num = 7;
    }

    if(t3-6000 <= millis() && p == 0){
      num = 6;
    }
    if(t1-6000 <= millis() && q == 0){
      num = 6;
    }

    if(t3-5000 <= millis() && p == 0){
      num = 5;
    }
    if(t1-5000 <= millis() && q == 0){
      num = 5;
    }

    if(t3-4000 <= millis() && p == 0){
      num = 4;
    }
    if(t1-4000 <= millis() && q == 0){
      num = 4;
    }

    if(t3-3000 <= millis() && p == 0){
      num = 3;
    }
    if(t1-3000 <= millis() && q == 0){
      num = 3;
    }

    if(t3-2000 <= millis() && p == 0){
      num = 2;
    }
    if(t1-2000 <= millis() && q == 0){
      num = 2;
    }

    if(t3-1000 <= millis() && p == 0){
      num = 1;
    }
    if(t1-1000 <= millis() && q == 0){
      num = 1;
    }

    if(t3 <= millis() && p == 0){
      num = 0;
    }
    if(t1 <= millis() && q == 0){
      num = 0;
    }

    if (bitRead(num,3) == 0){
      digitalWrite(d,LOW);
    }else{
      digitalWrite(d,HIGH);
    }

    if (bitRead(num,2) == 0){
      digitalWrite(c,LOW);
    }else{
      digitalWrite(c,HIGH);
    }

    if (bitRead(num,1) == 0){
      digitalWrite(b,LOW);
    }else{
      digitalWrite(b,HIGH);
    }
    
    if (bitRead(num,0) == 0){
      digitalWrite(a,LOW);
    }else{
      digitalWrite(a,HIGH);
    }
}
