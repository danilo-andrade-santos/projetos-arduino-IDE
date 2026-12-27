# Bibliotecas em C++ (.h e .cpp)

Classes que escrevi para reaproveitar componentes. Cada pasta abre direto na Arduino IDE.

| Pasta | O que faz | Placa | Bibliotecas |
|---|---|---|---|
| [classes-de-sensores](classes-de-sensores/) | Contator, chaves com debounce, sensor de fumaça (MQ-2), LDR e tensão da rede (ZMPT101B). O `.ino` é um exemplo mínimo, adicionado na organização do repositório. | ESP32 | Nenhuma |
| [encoder-rotativo-classe](encoder-rotativo-classe/) | Encoder com interrupção e debounce do botão. O `.ino` é um exemplo mínimo, adicionado na organização. | ESP32 | RotaryEncoder |
| [fita-led-animacoes](fita-led-animacoes/) | Fita de 56 LEDs no pino 4: piscar, alternado, cobrinha, arco-íris e barra de nível. | Arduino/ESP32 | Adafruit NeoPixel |
| [painel-de-status-led](painel-de-status-led/) | Um LED por sensor, com cor e pisca individual. O exemplo roda o arco-íris no LED do GPIO 48. | ESP32-S3 | Adafruit NeoPixel |
| [buzzer-passivo-melodias](buzzer-passivo-melodias/) | Tema do Mario com notas, bip duplo e tom contínuo, sem `delay()`. Pino 5. | ESP32 | Nenhuma |
| [buzzer-ativo-ritmos](buzzer-ativo-ritmos/) | O ritmo do tema do Mario e bip duplo em buzzer ativo. Pino 5. | Arduino/ESP32 | Nenhuma |
| [oled-mensagens-e-emergencia](oled-mensagens-e-emergencia/) | Histórico de mensagens e tela de emergência em OLED SSD1306 (0x3C). | Arduino/ESP32 | Adafruit SSD1306, Adafruit GFX |
| [dois-displays-lcd](dois-displays-lcd/) | Dois LCDs I2C (0x27 e 0x26), com varredura do barramento em caso de erro. | Arduino/ESP32 | LiquidCrystal I2C |
| [led-botao-lcd-classes](led-botao-lcd-classes/) | Estudo de orientação a objetos: LED (pino 2), botão (pino 4) e LCD, cada um em sua classe. | ESP32 | LiquidCrystal I2C |
| [buzzer-primeira-classe](buzzer-primeira-classe/) | Uma das primeiras classes: buzzers nos pinos 14 e 4, contínuo ou bip sem `delay()`. | Arduino/ESP32 | Nenhuma |
