#include "Buzzer.h"
#include "Botao.h"

Buzzer Buzzer1(14);
Buzzer Buzzer2(4);

void setup() {
  // put your setup code here, to run once:
  Buzzer1.iniciar();
  Buzzer2.iniciar();

}

void loop() {
  // put your main code here, to run repeatedly:
  Buzzer1.ligar(BIPBIP);

}
