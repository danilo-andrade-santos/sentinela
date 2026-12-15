#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>
#include "info.h"

class SensorVL53L0X {
  public:
    SensorVL53L0X(uint8_t pinXshut);

    // Funções padronizadas
    void iniciar();
    void atualizar(uint16_t &distancia_mm);
    bool estaOperante();

  private:
    VL53L0X _sensor;
    int _status;
    unsigned long _tempoAnterior;
    int _intervalo;
    uint8_t _pinXshut; // Pino ligado ao XSHUT do módulo, usado para reset físico real do sensor
};