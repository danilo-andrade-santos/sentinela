#include "Botao.h"

Botao::Botao(uint8_t pino, bool ativoEmLow) {
    _pino = pino;
    _ativoEmLow = ativoEmLow;
    _status = 0; // 0 = OK, 99 = Falha

    _intervaloDebounce = 35; // 35ms para filtro de ruído elétrico
    _tempoUltimaMudanca = 0;
    
    _eventoClique = false;
    _eventoSolto = false;
    _tempoInicioPressionado = 0;
    _longoTempoDisparado = false;
}

void Botao::iniciar() {
    if (_ativoEmLow) {
        pinMode(_pino, INPUT_PULLUP);
    } else {
        pinMode(_pino, INPUT);
    }

    bool leituraInicial = digitalRead(_pino);
    _leituraAnterior = leituraInicial;
    _estadoDebounced = leituraInicial;
}

bool Botao::estaOperante() {
    return (_status != 99);
}

void Botao::atualizar() {
    if (_status == 99 || !estaOperante()) return;

    bool leituraAtual = digitalRead(_pino);
    unsigned long tempoAtual = millis();

    // Se a leitura mudou, reseta o cronômetro do debounce
    if (leituraAtual != _leituraAnterior) {
        _tempoUltimaMudanca = tempoAtual;
        _leituraAnterior = leituraAtual;
    }

    // Se o sinal ficou estável por mais de 35ms, confirma o novo estado
    if ((tempoAtual - _tempoUltimaMudanca) > _intervaloDebounce) {
        if (leituraAtual != _estadoDebounced) {
            _estadoDebounced = leituraAtual;

            bool pressionado = estaPressionado();

            if (pressionado) {
                _eventoClique = true;               // Dispara evento de Clique
                _tempoInicioPressionado = tempoAtual; // Marca o tempo de início do segurar
                _longoTempoDisparado = false;
            } else {
                _eventoSolto = true;                // Dispara evento de Soltar
            }
        }
    }
}

// Retorna true enquanto o botão estiver seguro
bool Botao::estaPressionado() {
    if (_ativoEmLow) {
        return (_estadoDebounced == LOW);
    } else {
        return (_estadoDebounced == HIGH);
    }
}

// Retorna true UMA VEZ quando o botão é pressionado
bool Botao::clique() {
    if (_eventoClique) {
        _eventoClique = false; // Consome o evento
        return true;
    }
    return false;
}

// Retorna true UMA VEZ quando o botão é solto
bool Botao::solto() {
    if (_eventoSolto) {
        _eventoSolto = false; // Consome o evento
        return true;
    }
    return false;
}

// Retorna true quando o botão for mantido segurado pelo tempo definido (em ms)
bool Botao::pressionadoPorLongoTempo(unsigned long ms) {
    if (estaPressionado() && !_longoTempoDisparado) {
        if (millis() - _tempoInicioPressionado >= ms) {
            _longoTempoDisparado = true; // Impede que fique disparando repetidamente
            return true;
        }
    }
    return false;
}