# 9 leitores RFID em um só ESP32

**Placa:** ESP32

Usa um multiplexador de 16 canais para selecionar o chip select de 9 módulos RC522. Testa cada leitor na inicialização e informa em qual deles a tag foi aproximada.

## Ligações
EN 33 · S0 a S3: 25, 26, 27, 14 · SCK 18, MISO 19, MOSI 23 · RST dos módulos em 3,3 V

## Bibliotecas
MFRC522
