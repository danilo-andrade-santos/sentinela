#pragma once
#include <Arduino.h>

class Botao {
  public:
    // Construtor: pino e se o acionamento é em LOW (padrão) ou HIGH
    Botao(uint8_t pino, bool ativoEmLow = true);

    // Funções padronizadas
    void iniciar();
    void atualizar();
    bool estaOperante();

    // Funções de evento e utilidade
    bool estaPressionado();                             // Retorna 'true' ENQUANTO mantido pressionado
    bool clique();                                      // Retorna 'true' UMA VEZ ao apertar
    bool solto();                                       // Retorna 'true' UMA VEZ ao soltar
    bool pressionadoPorLongoTempo(unsigned long ms = 2000); // Retorna 'true' se segurar por X ms

  private:
    uint8_t _pino;
    bool _ativoEmLow;
    int _status;

    // Estados do Debounce
    bool _estadoDebounced;
    bool _leituraAnterior;
    unsigned long _tempoUltimaMudanca;
    unsigned long _intervaloDebounce;

    // Marcadores de Evento
    bool _eventoClique;
    bool _eventoSolto;
    
    // Controle de Pressionar por Longo Tempo
    unsigned long _tempoInicioPressionado;
    bool _longoTempoDisparado;
};