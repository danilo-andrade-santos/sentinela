#pragma once
#include <Arduino.h>
#include <RTClib.h>
#include <Wire.h>
#include <string.h>
#include "info.h"

class RTC {
  public:
    RTC();
    
    // Funções principais
    void iniciar();
    void atualizar(String &variavelDataFormatada, String &variavelHoraFormatada, String &variavelDiaDaSemana, float &Temperatura);
    
    // Getters de informação
    String obterDataFormatada();
    String obterHoraFormatada();
    String obterDiaDaSemana();
    float obterTemperatura();
    
    // Funções de controle e validação
    bool ajustarDataHoraManual(int ano, int mes, int dia, int hora, int minuto, int segundo);
    bool estaOperante();
    bool dataValida(int ano, int mes, int dia, int hora, int minuto, int segundo);

  private:
    // "const" adicionado para evitar warnings de conversão de string no C++ moderno
    const char* _diasDaSemana[7] = {"Domingo", "Segunda", "Terca", "Quarta", "Quinta", "Sexta", "Sabado"};
    
    RTC_DS3231 rtc;
    int _status;
    unsigned long _tempoAnterior;
    unsigned long _intervalo;
};