#pragma once

#include <Wire.h>
#include <Adafruit_ADXL345_U.h>
#include <Adafruit_Sensor.h>
#include "info.h"

class SensorADXL {
public:
  // Construtor
  SensorADXL(bool local);

  // Funções públicas
  bool iniciar();
  void atualizar(float &variavelX, float &variavelY, float &variavelZ);
  bool estaOperante();
  void calcular(float &picoAcel, float &rmsAcel, float &rmsVel, float &x, float &y, float &z);

private:
  // Variáveis privadas
  Adafruit_ADXL345_Unified _sensor;
  byte _endereco;
  int _status;
  unsigned long _tempoAnterior;
  unsigned long _tempoAnteriorLeitura; // CORREÇÃO: Movido de variável estática para atributo
  int _intervalo;
  int _contadorEmergencia;
  int _amostrasColetadas;
  bool _calibrado;
  float _offsetX;
  float _offsetY;
  float _offsetZ;
  int _amostrasCalibracao;
  unsigned long _tempoAnteriorConferir;
  int _intervaloConferir;
  float _picoAcelGlobal;
  float _somaAcelQuadGlobal;
  float _somaVelQuadGlobal;
  float _velAtualX;
  float _velAtualY;
  float _velAtualZ;

  // CORREÇÃO: Guardar último valor lido caso falhe a leitura
  float _ultimoX;
  float _ultimoY;
  float _ultimoZ;

  // Funções privadas
  void atualizarStatus(int resultado);
  void verificarOperacao();
};