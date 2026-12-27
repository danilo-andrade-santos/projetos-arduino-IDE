int r = 0;

void setup() {
Serial.begin(9600);
}

void loop() {
delay(100
);
float i = analogRead(A5);
Serial.print("---");
Serial.print(i);
Serial.print("---");

  if (i>500.00){
    r++;
  }
  Serial.print("---");
  Serial.print(r);
  Serial.print("---");

  for (int j = 7; j >= 0; j--) {
      Serial.print(bitRead(r, j));
  }
  Serial.println("---");

if (bitRead(r,0)==1){
  pinMode(2,OUTPUT);
  digitalWrite(2,HIGH);
}else if ((bitRead(r,0)==0)){
  pinMode(2,OUTPUT);
  digitalWrite(2,LOW);
}

if (bitRead(r,1)==1){
  pinMode(3,OUTPUT);
  digitalWrite(3,HIGH);
}else if ((bitRead(r,1)==0)){
  pinMode(3,OUTPUT);
  digitalWrite(3,LOW);
}

if (bitRead(r,2)==1){
  pinMode(4,OUTPUT);
  digitalWrite(4,HIGH);
}else if ((bitRead(r,2)==0)){
  pinMode(4,OUTPUT);
  digitalWrite(4,LOW);
}

if (bitRead(r,3)==1){
  pinMode(5,OUTPUT);
  digitalWrite(5,HIGH);
}else if ((bitRead(r,3)==0)){
  pinMode(5,OUTPUT);
  digitalWrite(5,LOW);
}

if (bitRead(r,4)==1){
  pinMode(6,OUTPUT);
  digitalWrite(6,HIGH);
}else if ((bitRead(r,4)==0)){
  pinMode(6,OUTPUT);
  digitalWrite(6,LOW);
}

if (bitRead(r,5)==1){
  pinMode(7,OUTPUT);
  digitalWrite(7,HIGH);
}else if ((bitRead(r,5)==0)){
  pinMode(7,OUTPUT);
  digitalWrite(7,LOW);
}
}
