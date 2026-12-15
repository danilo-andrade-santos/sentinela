#include "BuzzerMusica.h"
#include "driver/gpio.h"

// ---------------------------------------------------------------
// Notas e melodia (Super Mario Bros - Overworld, Koji Kondo)
// Arranjo para Arduino: Robson Couto, 2019
// ---------------------------------------------------------------
namespace {

  // Frequências (Hz) das notas usadas na música
  constexpr int16_t PAUSA = 0;
  constexpr int16_t N_C4  = 262;
  constexpr int16_t N_D4  = 294;
  constexpr int16_t N_E4  = 330;
  constexpr int16_t N_G4  = 392;
  constexpr int16_t N_GS4 = 415;
  constexpr int16_t N_A4  = 440;
  constexpr int16_t N_AS4 = 466;
  constexpr int16_t N_B4  = 494;
  constexpr int16_t N_C5  = 523;
  constexpr int16_t N_D5  = 587;
  constexpr int16_t N_DS5 = 622;
  constexpr int16_t N_E5  = 659;
  constexpr int16_t N_F5  = 698;
  constexpr int16_t N_FS5 = 740;
  constexpr int16_t N_G5  = 784;
  constexpr int16_t N_A5  = 880;

  // Pares: nota, duração
  // 4 = semínima, 8 = colcheia, 2 = mínima, 1 = semibreve
  // Número NEGATIVO = nota pontuada (ex.: -4 = semínima pontuada)
  const int16_t MELODIA[] = {

    N_E5,8, N_E5,8, PAUSA,8, N_E5,8, PAUSA,8, N_C5,8, N_E5,8,
    N_G5,4, PAUSA,4, N_G4,8, PAUSA,4,
    N_C5,-4, N_G4,8, PAUSA,4, N_E4,-4,
    N_A4,4, N_B4,4, N_AS4,8, N_A4,4,
    N_G4,-8, N_E5,-8, N_G5,-8, N_A5,4, N_F5,8, N_G5,8,
    PAUSA,8, N_E5,4, N_C5,8, N_D5,8, N_B4,-4,
    N_C5,-4, N_G4,8, PAUSA,4, N_E4,-4,
    N_A4,4, N_B4,4, N_AS4,8, N_A4,4,
    N_G4,-8, N_E5,-8, N_G5,-8, N_A5,4, N_F5,8, N_G5,8,
    PAUSA,8, N_E5,4, N_C5,8, N_D5,8, N_B4,-4,

    PAUSA,4, N_G5,8, N_FS5,8, N_F5,8, N_DS5,4, N_E5,8,
    PAUSA,8, N_GS4,8, N_A4,8, N_C4,8, PAUSA,8, N_A4,8, N_C5,8, N_D5,8,
    PAUSA,4, N_DS5,4, PAUSA,8, N_D5,-4,
    N_C5,2, PAUSA,2,

    PAUSA,4, N_G5,8, N_FS5,8, N_F5,8, N_DS5,4, N_E5,8,
    PAUSA,8, N_GS4,8, N_A4,8, N_C4,8, PAUSA,8, N_A4,8, N_C5,8, N_D5,8,
    PAUSA,4, N_DS5,4, PAUSA,8, N_D5,-4,
    N_C5,2, PAUSA,2,

    N_C5,8, N_C5,4, N_C5,8, PAUSA,8, N_C5,8, N_D5,4,
    N_E5,8, N_C5,4, N_A4,8, N_G4,2,

    N_C5,8, N_C5,4, N_C5,8, PAUSA,8, N_C5,8, N_D5,8, N_E5,8,
    PAUSA,1,
    N_C5,8, N_C5,4, N_C5,8, PAUSA,8, N_C5,8, N_D5,4,
    N_E5,8, N_C5,4, N_A4,8, N_G4,2,
    N_E5,8, N_E5,8, PAUSA,8, N_E5,8, PAUSA,8, N_C5,8, N_E5,4,
    N_G5,4, PAUSA,4, N_G4,4, PAUSA,4,
    N_C5,-4, N_G4,8, PAUSA,4, N_E4,-4,

    N_A4,4, N_B4,4, N_AS4,8, N_A4,4,
    N_G4,-8, N_E5,-8, N_G5,-8, N_A5,4, N_F5,8, N_G5,8,
    PAUSA,8, N_E5,4, N_C5,8, N_D5,8, N_B4,-4,

    N_C5,-4, N_G4,8, PAUSA,4, N_E4,-4,
    N_A4,4, N_B4,4, N_AS4,8, N_A4,4,
    N_G4,-8, N_E5,-8, N_G5,-8, N_A5,4, N_F5,8, N_G5,8,
    PAUSA,8, N_E5,4, N_C5,8, N_D5,8, N_B4,-4,

    N_E5,8, N_C5,4, N_G4,8, PAUSA,4, N_GS4,4,
    N_A4,8, N_F5,4, N_F5,8, N_A4,2,
    N_D5,-8, N_A5,-8, N_A5,-8, N_A5,-8, N_G5,-8, N_F5,-8,

    N_E5,8, N_C5,4, N_A4,8, N_G4,2,
    N_E5,8, N_C5,4, N_G4,8, PAUSA,4, N_GS4,4,
    N_A4,8, N_F5,4, N_F5,8, N_A4,2,
    N_B4,8, N_F5,4, N_F5,8, N_F5,-8, N_E5,-8, N_D5,-8,
    N_C5,8, N_E4,4, N_E4,8, N_C4,2,

    N_E5,8, N_C5,4, N_G4,8, PAUSA,4, N_GS4,4,
    N_A4,8, N_F5,4, N_F5,8, N_A4,2,
    N_D5,-8, N_A5,-8, N_A5,-8, N_A5,-8, N_G5,-8, N_F5,-8,

    N_E5,8, N_C5,4, N_A4,8, N_G4,2,
    N_E5,8, N_C5,4, N_G4,8, PAUSA,4, N_GS4,4,
    N_A4,8, N_F5,4, N_F5,8, N_A4,2,
    N_B4,8, N_F5,4, N_F5,8, N_F5,-8, N_E5,-8, N_D5,-8,
    N_C5,8, N_E4,4, N_E4,8, N_C4,2,
    N_C5,8, N_C5,4, N_C5,8, PAUSA,8, N_C5,8, N_D5,8, N_E5,8,
    PAUSA,1,

    N_C5,8, N_C5,4, N_C5,8, PAUSA,8, N_C5,8, N_D5,4,
    N_E5,8, N_C5,4, N_A4,8, N_G4,2,
    N_E5,8, N_E5,8, PAUSA,8, N_E5,8, PAUSA,8, N_C5,8, N_E5,4,
    N_G5,4, PAUSA,4, N_G4,4, PAUSA,4,
    N_E5,8, N_C5,4, N_G4,8, PAUSA,4, N_GS4,4,
    N_A4,8, N_F5,4, N_F5,8, N_A4,2,
    N_D5,-8, N_A5,-8, N_A5,-8, N_A5,-8, N_G5,-8, N_F5,-8,

    N_E5,8, N_C5,4, N_A4,8, N_G4,2,
    N_E5,8, N_C5,4, N_G4,8, PAUSA,4, N_GS4,4,
    N_A4,8, N_F5,4, N_F5,8, N_A4,2,
    N_B4,8, N_F5,4, N_F5,8, N_F5,-8, N_E5,-8, N_D5,-8,
    N_C5,8, N_E4,4, N_E4,8, N_C4,2,

    // Som de game over
    N_C5,-4, N_G4,-4, N_E4,4,
    N_A4,-8, N_B4,-8, N_A4,-8, N_GS4,-8, N_AS4,-8, N_GS4,-8,
    N_G4,8, N_D4,8, N_E4,-2
  };

  // Cada nota ocupa 2 valores (frequência e duração)
  constexpr uint16_t TOTAL_NOTAS = sizeof(MELODIA) / sizeof(MELODIA[0]) / 2;
}

// ---------------------------------------------------------------
// Construtor
// ---------------------------------------------------------------
BuzzerMusica::BuzzerMusica(uint8_t pino, uint16_t tempo, uint8_t canal)
  : _pino(pino),
    _canal(canal),
    _tempo(tempo) {

    if (_tempo == 0) _tempo = BUZZER_TEMPO_PADRAO; // Evita divisão por zero

    _status = 0; // 0 = OK, 99 = Falha
    _oitavas = BUZZER_OITAVAS_PADRAO;
    _volume = 100;
    _eqFreq = 0;
    _eqLargura = 0;
    _eqAtenuacao = 0; // Equalizador desligado por padrão
    _duracaoSemibreve = (60000UL * 4UL) / _tempo;

    _tocando     = false;
    _somAtivo    = false;
    _emPausa     = false;
    _indiceNota  = 0;
    _inicioNota  = 0;
    _duracaoNota = 0;
    // SEM configurar hardware aqui, isso fica para o iniciar()
}

// ---------------------------------------------------------------
// Inicialização do canal PWM (LEDC) no pino do buzzer
// ---------------------------------------------------------------
bool BuzzerMusica::iniciar() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
    // Core ESP32 3.x: o canal é escolhido automaticamente
    if (!ledcAttach(_pino, 2000, 8)) {
        _status = 99; // Marca falha ao configurar o PWM
        return false;
    }
#else
    // Core ESP32 2.x: canal definido manualmente
    if (ledcSetup(_canal, 2000, 8) == 0) {
        _status = 99;
        return false;
    }
    ledcAttachPin(_pino, _canal);
#endif

    // Força máxima do pino (~40 mA): mais corrente no buzzer = mais volume
    gpio_set_drive_capability((gpio_num_t)_pino, GPIO_DRIVE_CAP_3);

    _status = 0;
    parar(); // Garante buzzer em silêncio
    return true;
}

// Define quantas oitavas acima a música será tocada (0 a 4)
void BuzzerMusica::definirOitavas(uint8_t oitavas) {
    if (oitavas > 4) oitavas = 4;  // 880 Hz << 4 = 14080 Hz (cabe em uint16_t)
    _oitavas = oitavas;
}

// Volume geral (1 a 100 %)
void BuzzerMusica::definirVolume(uint8_t percentual) {
    if (percentual < 1) percentual = 1;
    if (percentual > 100) percentual = 100;
    _volume = percentual;
}

// Configura a zona de atenuação ao redor da ressonância
void BuzzerMusica::definirEqualizacao(uint16_t freqRessonancia, uint16_t largura, uint8_t atenuacao) {
    if (atenuacao > 95) atenuacao = 95;
    _eqFreq = freqRessonancia;
    _eqLargura = largura;
    _eqAtenuacao = atenuacao;
}

bool BuzzerMusica::estaOperante() {
    return (_status != 99);
}

bool BuzzerMusica::estaTocando() {
    return _tocando;
}

// ---------------------------------------------------------------
// Atualização (chamar a cada volta do loop, sem delay)
// ---------------------------------------------------------------
void BuzzerMusica::atualizar(bool tocar) {
    if (!estaOperante()) return;

    // Critério falso: silencia e volta a música para o início
    if (!tocar) {
        if (_tocando) parar();
        return;
    }

    uint32_t agora = millis();

    // Critério acabou de ficar verdadeiro: começa pela primeira nota
    if (!_tocando) {
        _tocando = true;
        _emPausa = false;
        _indiceNota = 0;
        tocarNota(0);
        return;
    }

    uint32_t decorrido = agora - _inicioNota;

    // Pausa entre uma repetição e outra
    if (_emPausa) {
        if (decorrido >= BUZZER_PAUSA_REPETICAO_MS) {
            _emPausa = false;
            _indiceNota = 0;
            tocarNota(0);
        }
        return;
    }

    // Toca a nota por 90% do tempo e deixa 10% de silêncio (separa as notas)
    if (_somAtivo && decorrido >= (_duracaoNota * 9UL) / 10UL) {
        emitirTom(0);
        _somAtivo = false;
    }

    // Fim da nota: avança para a próxima
    if (decorrido >= _duracaoNota) {
        _indiceNota++;

        if (_indiceNota >= TOTAL_NOTAS) {
            // Fim da música: silêncio e pausa antes de repetir
            emitirTom(0);
            _somAtivo = false;
            _emPausa = true;
            _inicioNota = agora;
        } else {
            tocarNota(_indiceNota);
        }
    }
}

// ---------------------------------------------------------------
// Silencia o buzzer e reinicia a música
// ---------------------------------------------------------------
void BuzzerMusica::parar() {
    emitirTom(0);
    _tocando    = false;
    _somAtivo   = false;
    _emPausa    = false;
    _indiceNota = 0;
}

// ---------------------------------------------------------------
// Funções internas
// ---------------------------------------------------------------

// Começa a tocar a nota do índice informado
void BuzzerMusica::tocarNota(uint16_t indice) {
    int16_t frequencia = MELODIA[indice * 2];
    int16_t divisor    = MELODIA[indice * 2 + 1];

    _duracaoNota = calcularDuracao(divisor);
    _inicioNota  = millis();
    _somAtivo    = (frequencia > 0);

    emitirTom((uint16_t)frequencia);
}

// Gera a frequência no buzzer (0 = silêncio)
void BuzzerMusica::emitirTom(uint16_t frequencia) {
    // Cada oitava acima dobra a frequência (0 continua 0 = silêncio)
    uint16_t freqFinal = frequencia << _oitavas;

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
    ledcWriteTone(_pino, freqFinal);
#else
    ledcWriteTone(_canal, freqFinal);
#endif

    if (freqFinal == 0) return;

    // Controle de volume pelo duty: o ledcWriteTone() usa 10 bits e 50% (512),
    // que é o máximo de volume. Reduzindo o duty, a nota fica mais baixa.
    float ganho = calcularGanho(freqFinal) * (_volume / 100.0f);
    uint32_t duty = (uint32_t)(512.0f * ganho);
    if (duty < 1) duty = 1;

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
    ledcWrite(_pino, duty);
#else
    ledcWrite(_canal, duty);
#endif
}

// Calcula o ganho (0 a 1) da nota: cai perto da frequência de ressonância
float BuzzerMusica::calcularGanho(uint16_t frequencia) {
    if (_eqAtenuacao == 0 || _eqLargura == 0) return 1.0f;

    float distancia = ((float)frequencia - (float)_eqFreq) / (float)_eqLargura;
    float atenuacao = (_eqAtenuacao / 100.0f) * expf(-distancia * distancia);
    return 1.0f - atenuacao;
}

// Converte o divisor da melodia em milissegundos
uint32_t BuzzerMusica::calcularDuracao(int16_t divisor) {
    if (divisor > 0) {
        return _duracaoSemibreve / divisor;
    } else if (divisor < 0) {
        // Nota pontuada: dura 50% a mais
        return ((_duracaoSemibreve / (uint32_t)(-divisor)) * 3UL) / 2UL;
    }
    return _duracaoSemibreve / 4; // Proteção contra divisor zero
}
