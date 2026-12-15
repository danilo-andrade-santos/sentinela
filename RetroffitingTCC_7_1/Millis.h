#pragma once
#include <Arduino.h>

class Millis {
  public:
    Millis();

    // Funções de verificação e disparo (não-bloqueantes)
    bool sePassou(unsigned long intervalo);                 // Retorna 'true' a cada 'intervalo' ms
    bool dispararUmaVez(unsigned long intervalo);            // Dispara 'true' apenas UMA VEZ após o tempo informado
    void executar(void (*acao)(), unsigned long intervalo);  // Executa uma função periodicamente

    // Funções de medição e controle
    unsigned long tempoDecorrido();                         // Retorna o tempo em ms desde o último reset
    void reiniciar();                                       // Reseta a contagem para o tempo atual
    void pausar();                                          // Pausa o temporizador
    void retomar();                                         // Retoma o temporizador de onde parou
    bool estaAtivo();                                       // Verifica se está rodando ou pausado

  private:
    unsigned long _tempoAnterior;
    unsigned long _tempoPausado;
    bool _ativo;
    bool _jaDisparou;
};