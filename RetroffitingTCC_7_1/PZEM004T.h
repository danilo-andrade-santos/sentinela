#pragma once
#include <Arduino.h>
#include <PZEM004Tv30.h>
#include "info.h"

class PZEM004T {
  public:
    // Construtor: adicionado parâmetro para a HardwareSerial (padrão Serial2 no ESP32)
    PZEM004T(int RX, int TX, HardwareSerial& portaSerial = Serial2);

    // Funções padronizadas
    void iniciar();
    void atualizar(float &tensao, float &corrente, float &potencia, float &consumo, float &frequencia, float &fp);
    bool estaOperante();

  private:
    PZEM004Tv30 _pzem;
    int _status;
    
    unsigned long _tempoAnterior;
    unsigned long _intervalo;
};