#include "BuzzerAtivo.h"

// ---------------- Ajustes do tema do Mario ----------------
#define MARIO_TEMPO 200  // quanto maior, mais rápido (igual ao código original)

// ---------------- Ajustes do "bip bip" ----------------
#define BIPE_DURACAO_BIP    150   // tempo de cada bip (ms)
#define BIPE_PAUSA_CURTA    150   // pausa entre os dois bips (ms)
#define BIPE_PAUSA_LONGA    2000  // pausa entre cada "bip bip" (ms) - aumente para ficar menos irritante

// Melodia do Super Mario Bros (tema de Koji Kondo, adaptado do código de Robson Couto)
// Como o buzzer é ativo, ele só tem UM tom fixo: a nota some e fica só o ritmo.
// Cada item vem em pares: {1 = toca / 0 = pausa, duração}
// Duração: 4 = semínima, 8 = colcheia, etc. Negativo = nota pontuada (+50%)
const int8_t melodia[] = {
  1,8, 1,8, 0,8, 1,8, 0,8, 1,8, 1,8, //1
  1,4, 0,4, 1,8, 0,4,
  1,-4, 1,8, 0,4, 1,-4, // 3
  1,4, 1,4, 1,8, 1,4,
  1,-8, 1,-8, 1,-8, 1,4, 1,8, 1,8,
  0,8, 1,4,1,8, 1,8, 1,-4,
  1,-4, 1,8, 0,4, 1,-4, // repeats from 3
  1,4, 1,4, 1,8, 1,4,
  1,-8, 1,-8, 1,-8, 1,4, 1,8, 1,8,
  0,8, 1,4,1,8, 1,8, 1,-4,

  0,4, 1,8, 1,8, 1,8, 1,4, 1,8,//7
  0,8, 1,8, 1,8, 1,8, 0,8, 1,8, 1,8, 1,8,
  0,4, 1,4, 0,8, 1,-4,
  1,2, 0,2,

  0,4, 1,8, 1,8, 1,8, 1,4, 1,8,//repeats from 7
  0,8, 1,8, 1,8, 1,8, 0,8, 1,8, 1,8, 1,8,
  0,4, 1,4, 0,8, 1,-4,
  1,2, 0,2,

  1,8, 1,4, 1,8, 0,8, 1,8, 1,4,//11
  1,8, 1,4, 1,8, 1,2,

  1,8, 1,4, 1,8, 0,8, 1,8, 1,8, 1,8,//13
  0,1,
  1,8, 1,4, 1,8, 0,8, 1,8, 1,4,
  1,8, 1,4, 1,8, 1,2,
  1,8, 1,8, 0,8, 1,8, 0,8, 1,8, 1,4,
  1,4, 0,4, 1,4, 0,4,
  1,-4, 1,8, 0,4, 1,-4, // 19

  1,4, 1,4, 1,8, 1,4,
  1,-8, 1,-8, 1,-8, 1,4, 1,8, 1,8,
  0,8, 1,4, 1,8, 1,8, 1,-4,

  1,-4, 1,8, 0,4, 1,-4, // repeats from 19
  1,4, 1,4, 1,8, 1,4,
  1,-8, 1,-8, 1,-8, 1,4, 1,8, 1,8,
  0,8, 1,4, 1,8, 1,8, 1,-4,

  1,8, 1,4, 1,8, 0,4, 1,4,//23
  1,8, 1,4, 1,8, 1,2,
  1,-8, 1,-8, 1,-8, 1,-8, 1,-8, 1,-8,

  1,8, 1,4, 1,8, 1,2, //26
  1,8, 1,4, 1,8, 0,4, 1,4,
  1,8, 1,4, 1,8, 1,2,
  1,8, 1,4, 1,8, 1,-8, 1,-8, 1,-8,
  1,8, 1,4, 1,8, 1,2,

  1,8, 1,4, 1,8, 0,4, 1,4,//repeats from 23
  1,8, 1,4, 1,8, 1,2,
  1,-8, 1,-8, 1,-8, 1,-8, 1,-8, 1,-8,

  1,8, 1,4, 1,8, 1,2, //26
  1,8, 1,4, 1,8, 0,4, 1,4,
  1,8, 1,4, 1,8, 1,2,
  1,8, 1,4, 1,8, 1,-8, 1,-8, 1,-8,
  1,8, 1,4, 1,8, 1,2,
  1,8, 1,4, 1,8, 0,8, 1,8, 1,8, 1,8,
  0,1,

  1,8, 1,4, 1,8, 0,8, 1,8, 1,4, //33
  1,8, 1,4, 1,8, 1,2,
  1,8, 1,8, 0,8, 1,8, 0,8, 1,8, 1,4,
  1,4, 0,4, 1,4, 0,4,
  1,8, 1,4, 1,8, 0,4, 1,4,
  1,8, 1,4, 1,8, 1,2,
  1,-8, 1,-8, 1,-8, 1,-8, 1,-8, 1,-8,

  1,8, 1,4, 1,8, 1,2, //40
  1,8, 1,4, 1,8, 0,4, 1,4,
  1,8, 1,4, 1,8, 1,2,
  1,8, 1,4, 1,8, 1,-8, 1,-8, 1,-8,
  1,8, 1,4, 1,8, 1,2,

  //game over sound
  1,-4, 1,-4, 1,4, //45
  1,-8, 1,-8, 1,-8, 1,-8, 1,-8, 1,-8,
  1,8, 1,8, 1,-2
};

const uint16_t TOTAL_NOTAS = sizeof(melodia) / sizeof(melodia[0]) / 2;

// Duração de uma nota inteira em ms
const unsigned long NOTA_INTEIRA = (60000UL * 4) / MARIO_TEMPO;

// Duração de cada passo do bipe: {bip, pausa curta, bip, pausa longa}
const unsigned long passosBipe[4] = {
    BIPE_DURACAO_BIP,
    BIPE_PAUSA_CURTA,
    BIPE_DURACAO_BIP,
    BIPE_PAUSA_LONGA
};

BuzzerAtivo::BuzzerAtivo(uint8_t pino, bool ativoEmHigh) {
    _pino = pino;
    _ativoEmHigh = ativoEmHigh;
    _status = 0; // 0 = OK, 99 = Falha

    _modoAnterior = -1;
    _tempoAnterior = 0;
    _buzzerLigado = false;

    _indiceNota = 0;
    _duracaoNota = 0;
    _notaComSom = false;
    _musicaTerminada = false;

    _passoBipe = 0;
}

void BuzzerAtivo::iniciar() {
    pinMode(_pino, OUTPUT);
    desligar();
}

bool BuzzerAtivo::estaOperante() {
    return (_status != 99);
}

void BuzzerAtivo::ligar() {
    digitalWrite(_pino, _ativoEmHigh ? HIGH : LOW);
    _buzzerLigado = true;
}

void BuzzerAtivo::desligar() {
    digitalWrite(_pino, _ativoEmHigh ? LOW : HIGH);
    _buzzerLigado = false;
}

void BuzzerAtivo::atualizar(ModoBuzzer modo) {
    if (!estaOperante()) return;

    // Se mudou o modo, recomeça tudo do zero
    if ((int)modo != _modoAnterior) {
        _modoAnterior = (int)modo;
        desligar();

        _indiceNota = 0;
        _musicaTerminada = false;
        _passoBipe = 0;

        if (modo == BUZZER_MARIO) {
            iniciarNota();
        } else if (modo == BUZZER_BIPE) {
            ligar();
            _tempoAnterior = millis();
        }
        return;
    }

    switch (modo) {
        case BUZZER_DESLIGADO: break; // já está desligado
        case BUZZER_MARIO:     executarMario(); break;
        case BUZZER_BIPE:      executarBipe();  break;
        default:               desligar(); _status = 99; break;
    }
}

// Prepara e começa a tocar a nota atual
void BuzzerAtivo::iniciarNota() {
    _notaComSom = (melodia[_indiceNota * 2] == 1);
    int divisor = melodia[_indiceNota * 2 + 1];

    _duracaoNota = NOTA_INTEIRA / abs(divisor);
    if (divisor < 0) {
        _duracaoNota = _duracaoNota * 3 / 2; // nota pontuada: +50%
    }

    _tempoAnterior = millis();

    if (_notaComSom) {
        ligar();
    } else {
        desligar();
    }
}

void BuzzerAtivo::executarMario() {
    if (_musicaTerminada) return;

    unsigned long decorrido = millis() - _tempoAnterior;

    if (decorrido >= _duracaoNota) {
        // Passa para a próxima nota
        _indiceNota++;
        if (_indiceNota >= TOTAL_NOTAS) {
            desligar();
            _musicaTerminada = true; // toca uma vez só (para repetir, troque de modo e volte)
            return;
        }
        iniciarNota();
    } else if (_buzzerLigado && decorrido >= (_duracaoNota * 9) / 10) {
        // Toca só 90% da nota e deixa 10% de pausa (igual ao original)
        desligar();
    }
}

void BuzzerAtivo::executarBipe() {
    if (millis() - _tempoAnterior < passosBipe[_passoBipe]) return;

    _tempoAnterior = millis();
    _passoBipe = (_passoBipe + 1) % 4;

    // Passos 0 e 2 = bip ligado | passos 1 e 3 = pausa
    if (_passoBipe == 0 || _passoBipe == 2) {
        ligar();
    } else {
        desligar();
    }
}
