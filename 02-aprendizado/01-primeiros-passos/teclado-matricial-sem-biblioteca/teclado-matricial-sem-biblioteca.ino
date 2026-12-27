#define l1 2
#define l2 3
#define l3 4
#define l4 5
#define c1 6
#define c2 7
#define c3 8

int l, c;

char Matriz[4][3] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

int linha(){
  if (digitalRead(l1) == LOW){
    delay(200);
    return 1;
  }
  if (digitalRead(l2) == LOW){
    delay(200);
    return 2;
  }
  if (digitalRead(l3) == LOW){
    delay(200);
    return 3;
  }
  if (digitalRead(l4) == LOW){
    delay(200);
    return 4;
  }
  return 0;
}

void setup() {
  
  Serial.begin(9600);
  
  pinMode(l1, INPUT_PULLUP);
  pinMode(l2, INPUT_PULLUP);
  pinMode(l3, INPUT_PULLUP);
  pinMode(l4, INPUT_PULLUP);
  pinMode(c1, OUTPUT);
  pinMode(c2, OUTPUT);
  pinMode(c3, OUTPUT);

  digitalWrite(c1, HIGH);
  digitalWrite(c2, HIGH);
  digitalWrite(c3, HIGH);

}

void loop() {

  if (l){
    
    char dig = Matriz[l - 1][c - 1];

    Serial.print("------- Você Digitou: ");
    Serial.print(dig);
    Serial.println(" -------\n");

    l = 0;
    c = 0;
    return;
  }

  digitalWrite(c1, LOW);
  l = linha();
  digitalWrite(c1, HIGH);

  if (l){
    c = 1;
    return;
  }

  digitalWrite(c2, LOW);
  l = linha();
  digitalWrite(c2, HIGH);

  if (l){
    c = 2;
    return;
  }

  digitalWrite(c3, LOW);
  l = linha();
  digitalWrite(c3, HIGH);

  if (l){
    c = 3;
    return;
  }
}
