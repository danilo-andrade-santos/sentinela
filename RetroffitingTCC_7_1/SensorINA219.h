#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_INA219.h>
#include "info.h"

class SensorINA219 {
  public:
    // Construtor com endereço I2C padrão (0x40)
    SensorINA219(uint8_t endereco = 0x40);

    // Funções padronizadas
    void iniciar();
    void atualizar(float &vTensaoBarramento, float &vTensaoShunt, float &vTensaoCarga, float &vCorrente, float &vPotencia);
    bool estaOperante();
    
    // Função extra mantida para debug rápido
    void imprimirLeituras();

  private:
    Adafruit_INA219 _sensor;
    uint8_t _endereco;
    
    int _status;
    unsigned long _tempoAnterior;
    int _intervalo;

    // Armazena os últimos valores lidos (útil para o imprimirLeituras)
    float _ultimaTensaoBarramento;
    float _ultimaTensaoShunt;
    float _ultimaTensaoCarga;
    float _ultimaCorrente;
    float _ultimaPotencia;
};