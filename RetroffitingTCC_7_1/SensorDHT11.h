#pragma once
#include <Arduino.h>
#include "DHT.h"
#include "info.h"

class SensorDHT11 {
  public:
    SensorDHT11(int pino);

    // Funções padronizadas
    void iniciar();
    void atualizar(float &variavelTemperatura, float &variavelUmidade);
    bool estaOperante();
    
    // Função de verificação de emergência
    bool emergencia(float variavelTemperatura, float variavelUmidade);

  private:
    DHT _dht;
    int _pino;
    int _status;
    int _falhasConsecutivas;
    
    unsigned long _tempoAnterior;
    unsigned long _intervalo;
};