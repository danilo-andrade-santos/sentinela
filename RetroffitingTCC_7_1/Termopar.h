#pragma once
#include <Arduino.h>
#include <max6675.h>
#include "info.h"

class Termopar {
  public:
    Termopar(int clk, int cs, int so);
    
    // Funções principais
    void iniciar();
    bool atualizar(float &temperatura);
    
    // Funções de verificação e leitura
    float lerCelsius();
    bool emergencia();
    
  private:
    MAX6675 _sensor; // Objeto interno da biblioteca
    
    int _clk;
    int _cs;
    int _so;
    
    unsigned long _tempoUltimaLeitura;
    unsigned long _intervaloLeitura; 
    int _status;
};