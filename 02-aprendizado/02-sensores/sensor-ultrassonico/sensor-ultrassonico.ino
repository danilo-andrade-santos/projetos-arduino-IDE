const int triggerPin = 9; // Pino do Trigger
const int echoPin = 10;   // Pino do Echo

void setup() {
  Serial.begin(9600);
  pinMode(triggerPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // Envia pulso de 10 microssegundos no trigger
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  // Mede o tempo do pulso no echo (tempo em microssegundos)
  long duration = pulseIn(echoPin, HIGH);

  // Calcula a distância em centímetros
  float distance = (duration * 0.034) / 2;

  // Mostra no Monitor Serial
  Serial.print("Distancia: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500); // Atualiza a cada meio segundo
}
