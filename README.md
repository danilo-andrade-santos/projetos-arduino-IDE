# projetos-arduino-IDE

Meu repertório em C++ com **Arduino, ESP32 e ESP32-S3**, escrito na Arduino IDE: dos primeiros LEDs até um braço robótico controlado por Bluetooth, servidores web, cartão SD, displays e bibliotecas próprias.

## Destaques
- [Braço robótico com controle de PS5](01-projetos/braco-robotico-ps5/)
- [Painel de sensores com datalogger](01-projetos/painel-sensores-datalogger/)
- [Telas para display gráfico](01-projetos/telas-display-grafico/)
- [9 leitores RFID multiplexados](01-projetos/leitor-9-rfid-multiplexado/)
- [Bibliotecas em C++](01-projetos/bibliotecas/)

## Organização
| Pasta | Conteúdo |
|---|---|
| [01-projetos](01-projetos/) | Projetos funcionais, estudos avançados e bibliotecas |
| [02-aprendizado](02-aprendizado/) | Exercícios por tema |

## Como compilar
1. Baixe o repositório e abra o arquivo `.ino` da pasta desejada na Arduino IDE (os arquivos `.h` e `.cpp` abrem juntos).
2. Instale o pacote da placa indicada: para ESP32, `esp32` da Espressif; para o braço robótico, `esp32_bluepad32`.
3. Instale as bibliotecas citadas no README pelo Gerenciador de Bibliotecas.
4. Selecione a placa e a porta e envie.

Bibliotecas de terceiros não estão incluídas no repositório.

## Créditos
A adaptação da melodia nos exemplos de buzzer parte do trabalho de Robson Couto; o tema do Super Mario Bros é de Koji Kondo.
