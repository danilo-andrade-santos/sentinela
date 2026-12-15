#include "Millis.h"

Millis::Millis() {
    _tempoAnterior = millis();
    _tempoPausado = 0;
    _ativo = true;
    _jaDisparou = false;
}

// Retorna 'true' periodicamente quando atinge o intervalo e reseta automaticamente a contagem
bool Millis::sePassou(unsigned long intervalo) {
    if (!_ativo) return false;

    unsigned long tempoAtual = millis();
    if (tempoAtual - _tempoAnterior >= intervalo) {
        _tempoAnterior = tempoAtual;
        return true;
    }
    return false;
}

// Dispara 'true' apenas UMA VEZ após decorrido o intervalo (ideal para timeouts e alarmes)
bool Millis::dispararUmaVez(unsigned long intervalo) {
    if (!_ativo || _jaDisparou) return false;

    if (millis() - _tempoAnterior >= intervalo) {
        _jaDisparou = true;
        return true;
    }
    return false;
}

// Executa uma função passada por parâmetro a cada intervalo
void Millis::executar(void (*acao)(), unsigned long intervalo) {
    if (sePassou(intervalo) && acao != nullptr) {
        acao();
    }
}

// Retorna o tempo decorrido em milissegundos desde a última reinicialização
unsigned long Millis::tempoDecorrido() {
    if (!_ativo) {
        return _tempoPausado - _tempoAnterior;
    }
    return millis() - _tempoAnterior;
}

// Reseta o ponto zero do temporizador para o instante atual
void Millis::reiniciar() {
    _tempoAnterior = millis();
    _jaDisparou = false;
    _ativo = true;
}

// Pausa a contagem do tempo mantendo a medição atual congelada
void Millis::pausar() {
    if (_ativo) {
        _tempoPausado = millis();
        _ativo = false;
    }
}

// Retoma a contagem exatamente de onde parou sem dar saltos no tempo
void Millis::retomar() {
    if (!_ativo) {
        _tempoAnterior += (millis() - _tempoPausado);
        _ativo = true;
    }
}

// Retorna true se o temporizador estiver rodando
bool Millis::estaAtivo() {
    return _ativo;
}

















