#include "PiscaLed.h"
#include "Botao.h"
#include "DisplayLCD.h"

// 1. CRIANDO OS OBJETOS (Definindo os pinos do ESP32)
PiscaLed meuLed(2, 500);          // LED no pino 2, piscando a cada 500ms
Botao meuBotao(4);                // Botão no pino 4
DisplayLCD meuVisor(0x27, 16, 2); // LCD no endereço 0x27, 16 colunas, 2 linhas

// Variável para evitar que o LCD atualize a mesma mensagem milhares de vezes por segundo
bool estadoAnteriorBotao = false; 

void setup() {
  // 2. INICIANDO OS OBJETOS
  meuLed.iniciar();
  meuBotao.iniciar();
  meuVisor.iniciar();

  meuVisor.mostrarMensagem("Sistema Pronto", "Aperte o botao");
}

void loop() {
  // 3. ATUALIZANDO O LED (Ele pisca sozinho no fundo graças ao millis)
  meuLed.atualizar();

  // 4. LENDO O BOTÃO E ATUALIZANDO O LCD
  bool estadoAtualBotao = meuBotao.foiPressionado();

  // Só atualiza o LCD se o estado do botão MUDAR (de solto para apertado e vice-versa)
  if (estadoAtualBotao != estadoAnteriorBotao) {
    
    if (estadoAtualBotao == true) {
      meuVisor.mostrarMensagem("Botao ATIVADO", "Acao executada!");
    } else {
      meuVisor.mostrarMensagem("Botao SOLTO", "Aguardando...");
    }
    
    // Atualiza a memória de segurança
    estadoAnteriorBotao = estadoAtualBotao; 
  }
}
