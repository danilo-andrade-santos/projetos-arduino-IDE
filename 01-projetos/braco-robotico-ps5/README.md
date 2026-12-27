# Braço robótico controlado por controle de PS5

**Placa:** ESP32

Controla 7 servos por Bluetooth com o DualSense, grava até 8 posições e reproduz a sequência junta por junta, com movimento suave.

**Controles:** analógico esquerdo move base e ombro; analógico direito move cotovelo e pulso vertical; R1/R2 giram o pulso; L1/L2 abrem e fecham a garra. **X** inicia a gravação e salva cada posição, **círculo** reproduz e **triângulo** volta ao modo manual.

## Ligações
Base 4 · Ombro 13 e 14 · Cotovelo 18 · Pulso vertical 19 · Pulso horizontal 23 · Garra 25

## Bibliotecas
Bluepad32 (pacote de placas `esp32_bluepad32`), ServoEasing, ESP32Servo

## Observações
Os servos precisam de fonte externa, com GND em comum com o ESP32. O código esquece os pareamentos a cada inicialização.

## Autores
- Alex Valença Tomaz
- Danilo Andrade Santos
- Felipe Souza Nogueira
- Guilherme Cardoso Simões
- Gustavo Benicio da Silva Sousa
