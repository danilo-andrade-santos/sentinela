#pragma once

#include <Arduino.h>

// Definições de hardware e da música
#define BUZZER_PINO_PADRAO         16    // GPIO do buzzer passivo
#define BUZZER_TEMPO_PADRAO        200   // Andamento (maior = mais rápido)
#define BUZZER_PAUSA_REPETICAO_MS  1500  // Silêncio entre uma repetição e outra
#define BUZZER_OITAVAS_PADRAO      2     // Sobe a música N oitavas (0 a 4) p/ chegar perto da ressonância

class BuzzerMusica {
  public:
    // Construtor com pino e andamento padrão
    // O parâmetro "canal" só é usado no core ESP32 2.x (no 3.x o canal é automático)
    BuzzerMusica(uint8_t pino = BUZZER_PINO_PADRAO,
                 uint16_t tempo = BUZZER_TEMPO_PADRAO,
                 uint8_t canal = 0);

    // Funções padronizadas
    bool iniciar();
    bool estaOperante();

    // Chamar a cada volta do loop (NÃO bloqueante)
    // tocar = true  -> toca a música em repetição
    // tocar = false -> silêncio (e a música volta ao início)
    void atualizar(bool tocar);

    // Silencia e reinicia a música
    void parar();

    // Sobe a música N oitavas (0 a 4). Cada oitava dobra a frequência.
    // Buzzer pequeno fica mais alto entre 2 e 4 kHz
    void definirOitavas(uint8_t oitavas);

    // Volume geral de 1 a 100 (%). Reduz a largura do pulso (duty), 100 = máximo
    void definirVolume(uint8_t percentual);

    // Equalizador: reduz o volume das notas perto da frequência de ressonância
    // freqRessonancia = onde o buzzer "grita" (Hz)
    // largura         = quão larga é a zona de atenuação (Hz)
    // atenuacao       = quanto reduzir no centro da zona, de 0 a 95 (%), 0 = desligado
    void definirEqualizacao(uint16_t freqRessonancia, uint16_t largura, uint8_t atenuacao);

    // Indica se a música está ativa no momento
    bool estaTocando();

  private:
    uint8_t  _pino;
    uint8_t  _canal;
    uint16_t _tempo;
    uint32_t _duracaoSemibreve;  // Duração de uma nota inteira (ms)
    int      _status;            // 0 = OK, 99 = Falha
    uint8_t  _oitavas;           // Quantas oitavas acima da melodia original
    uint8_t  _volume;            // Volume geral (1 a 100 %)
    uint16_t _eqFreq;            // Centro da zona de atenuação (Hz)
    uint16_t _eqLargura;         // Largura da zona de atenuação (Hz)
    uint8_t  _eqAtenuacao;       // Atenuação no centro (0 a 95 %), 0 = desligado

    bool     _tocando;           // Música ativa
    bool     _somAtivo;          // Buzzer emitindo som neste instante
    bool     _emPausa;           // Pausa entre repetições

    uint16_t _indiceNota;        // Nota atual da melodia
    uint32_t _inicioNota;        // millis() do início da nota atual
    uint32_t _duracaoNota;       // Duração da nota atual (ms)

    void     tocarNota(uint16_t indice);
    void     emitirTom(uint16_t frequencia);
    uint32_t calcularDuracao(int16_t divisor);
    float    calcularGanho(uint16_t frequencia);
};
