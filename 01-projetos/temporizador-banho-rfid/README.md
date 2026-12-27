# Temporizador de banho com RFID

**Placa:** Arduino Uno

Cada tag libera um tempo de banho (pais: 2 min; filhos: 1 min), com contagem regressiva no LCD, botão de cancelar e tag de comando.

## Ligações
RC522: SS 10, RST 9 · Saída (ativa em LOW) 2 · Botão 3 · LCD I2C 0x27

## Bibliotecas
MFRC522, LiquidCrystal I2C

## Observações
Os códigos das tags estão fixos no `loop()`: leia os das suas no Monitor Serial e substitua.
