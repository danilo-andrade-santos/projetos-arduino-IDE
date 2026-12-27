# Garra mecânica: servidor web (protótipo)

**Placa:** ESP32

O ESP32 cria a rede `Garra_Mecanica_2026` (senha `SENAI2026`), serve páginas a partir do cartão microSD e expõe `/comando` (botões) e `/status` (JSON). Os ângulos e estados são **simulados**, e os servos ainda não são acionados.

## Ligações
Cartão SD com CS no GPIO 5

## Bibliotecas
WiFi, WebServer, SD (todas do pacote ESP32)

## Observações
A página de controle (`/controle.html` no cartão) não está neste repositório.

## Autores
- Alex Valença Tomaz
- Danilo Andrade Santos
- Felipe Souza Nogueira
- Guilherme Cardoso Simões
- Gustavo Benicio da Silva Sousa
