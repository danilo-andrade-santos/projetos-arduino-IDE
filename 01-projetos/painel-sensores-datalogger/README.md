# Painel de sensores com menu e datalogger

**Placa:** Arduino Uno/Nano

IHM em LCD navegada por encoder rotativo (com interrupção). Mostra temperatura, umidade, luminosidade, fumaça e tempo ligado, envia os dados ao Serial Plotter e grava `dados.csv` no cartão SD.

## Ligações
DHT11 5 · Gás A1 · LDR A0 · Encoder CLK 3, DT 2, SW 4 · SD CS 10 · LCD I2C 0x27

## Bibliotecas
LiquidCrystal I2C, DHT sensor library, Adafruit Unified Sensor, SD

## Observações
Sem cartão SD o programa para na tela de erro. O uso de memória fica apertado no Uno (LCD, DHT e SD juntos).
