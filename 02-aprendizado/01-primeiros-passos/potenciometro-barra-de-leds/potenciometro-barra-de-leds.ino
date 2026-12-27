void acao(int num_led,int leitura){
  if ((num_led) * 4095.0/10.0 <= leitura) {
    digitalWrite(num_led,HIGH);
  }else{
    digitalWrite(num_led,LOW);
  }
}

void setup(){
  for (int i = 1; i < 11; i++) {
    pinMode(i,OUTPUT);
  }
}
void loop(){
  int leitura = analogRead(A0);
  for (int i = 1; i <= 10; i++){
    acao(i, leitura);
  }
}
