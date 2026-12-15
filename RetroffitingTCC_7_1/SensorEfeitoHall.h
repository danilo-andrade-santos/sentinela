#pragma once
#include <Arduino.h>
#include "info.h"

class SensorEfeitoHall {
  public:
    SensorEfeitoHall(int pino);
    
    // Funções padronizadas
    void iniciar();
    void atualizar(int &variavelRPM);
    bool estaOperante();

  private:
    int _pino;
    int _status;
    
    unsigned long _tempoAnterior;
    unsigned long _intervalo;
    
    // Variáveis para a contagem de RPM
    int _voltas;
    int _contatoEixo;
    int _contatoEixoAnterior;
};