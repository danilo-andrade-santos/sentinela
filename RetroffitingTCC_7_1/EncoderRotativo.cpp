#include "EncoderRotativo.h"

// Inicializa o encoder no modo TWO03 (padrão para a maioria dos encoders de módulo)
EncoderRotativo::EncoderRotativo(int CLK, int DT, int SW)
  : _encoder(CLK, DT, RotaryEncoder::LatchMode::TWO03) {
    _CLK = CLK;
    _DT = DT;
    _SW = SW;
    _status = 0; // 0 = OK, 99 = Falha

    _tempoUltimoDebounce = 0;
    _ultimoEstadoBotao = HIGH;
    _estadoBotaoDebounced = HIGH;
}

void EncoderRotativo::iniciar(void (*funcaoISR)()) {
    // Configura os pinos com pull-ups internos do microcontrolador
    pinMode(_CLK, INPUT_PULLUP);
    pinMode(_DT, INPUT_PULLUP);
    pinMode(_SW, INPUT_PULLUP);

    // Registra a função de interrupção externa para os pinos de pulso do encoder
    if (funcaoISR != nullptr) {
        attachInterrupt(digitalPinToInterrupt(_CLK), funcaoISR, CHANGE);
        attachInterrupt(digitalPinToInterrupt(_DT), funcaoISR, CHANGE);
    }
}

// Função executada direto na RAM (IRAM) para velocidade máxima na interrupção
void IRAM_ATTR EncoderRotativo::checarMovimentoEncoder() {
    _encoder.tick();
}

bool EncoderRotativo::estaOperante() {
    return (_status != 99);
}

// Leitura do botão com filtro de ruído elétrico (Debounce Não Bloqueante)
bool EncoderRotativo::click() {
    bool estadoLeitura = digitalRead(_SW);

    // Se houver alteração de sinal no pino, reseta o cronômetro de filtro
    if (estadoLeitura != _ultimoEstadoBotao) {
        _tempoUltimoDebounce = millis();
        _ultimoEstadoBotao = estadoLeitura;
    }

    // Se o sinal se mantiver estável por mais de 35ms, confirma a alteração real
    if ((millis() - _tempoUltimoDebounce) > 35) {
        if (estadoLeitura != _estadoBotaoDebounced) {
            _estadoBotaoDebounced = estadoLeitura;

            // Retorna true apenas na borda de descida (momento em que o botão é pressionado)
            if (_estadoBotaoDebounced == LOW) {
                return true;
            }
        }
    }

    return false;
}

void EncoderRotativo::atualizar(int &posicao, bool &botaoPressionado) {
    // Se o componente estiver marcado com falha, zera os retornos e aborta
    if (_status == 99 || !estaOperante()) {
        posicao = 0;
        botaoPressionado = false;
        return;
    }

    // Atualiza as variáveis recebidas por referência
    posicao = _encoder.getPosition();
    botaoPressionado = click();
}






