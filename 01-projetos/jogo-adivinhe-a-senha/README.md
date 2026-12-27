# Jogo: adivinhe a senha

**Placa:** Arduino Uno

Jogo com 4 cores e senha de 3 dígitos. O LCD explica as regras e diz quais posições você acertou.

## Ligações
Botões A0 a A3 (pull-down) · Sinalizadores 2 e 3 · LCD I2C 0x27

## Bibliotecas
LiquidCrystal I2C

## Observações
Sem `randomSeed()`, a senha se repete a cada vez que a placa é ligada.
