# Termômetro NTC com barra de LEDs

**Placa:** ESP32-S3

Calcula a temperatura de um NTC de 50 kΩ pela equação de Steinhart-Hart e mostra o nível em 9 LEDs.

## Ligações
LEDs nos GPIO 1 a 9 · NTC em `A0` com resistor de 10 kΩ

## Bibliotecas
Nenhuma

## Observações
Em várias placas S3, `A0` é o próprio GPIO 1, usado por um LED. Se for o seu caso, mude um dos dois.
