# Coleção de telas para display gráfico 128x64

**Placa:** ESP32-S3

9 layouts alimentados por duas entradas analógicas: osciloscópio, dashboard, quatro valores, panorama, monitor duplo, barras e comparação. Troque a variável `tela` (0 a 8).

## Ligações
ST7920: clock 12, data 11, CS 14 · Entradas 4 e 34

## Bibliotecas
U8g2

## Observações
No ESP32-S3 o GPIO 34 não tem ADC: troque a segunda entrada por um pino entre 1 e 20 (por exemplo, o 5).
