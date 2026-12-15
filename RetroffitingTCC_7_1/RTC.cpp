#include "RTC.h"

RTC::RTC(){
  _status = 0; // 0 = OK, 99 = Falha
  _tempoAnterior = 0;
  _intervalo = 50; // Atualiza a cada 50ms
}

void RTC::iniciar(){
  bool ok = false;

  // Tenta algumas vezes com pequeno intervalo, pois logo após o boot
  // o RTC/barramento pode ainda estar estabilizando
  for (uint8_t tentativa = 0; tentativa < 5 && !ok; tentativa++) {
    ok = rtc.begin();
    if (!ok) delay(50);
  }

  if (!ok) {
    _status = 99; // Só marca como falho depois de esgotar as tentativas
    return;
  }

  _status = 0; // Garante que não fica travado de alguma falha anterior

  if (rtc.lostPower()) {
    if (Serial) {
      rtc.adjust(DateTime(__DATE__, __TIME__));
    } else {
      ajustarDataHoraManual(2008, 7, 11, 1, 23, 3);
    }
  }
}

String RTC::obterDataFormatada(){
  if (_status != 99){
    DateTime agora = rtc.now();
    char buffer[11]; 
    sprintf(buffer, "%02d/%02d/%04d", agora.day(), agora.month(), agora.year());
    return String(buffer);
  } else {
    return "00/00/0000"; // Retorno padrão em caso de falha
  }
}

String RTC::obterHoraFormatada(){
  if (_status != 99){
    DateTime agora = rtc.now();
    char buffer[9]; 
    sprintf(buffer, "%02d:%02d:%02d", agora.hour(), agora.minute(), agora.second());
    return String(buffer);
  } else {
    return "00:00:00"; // Retorno padrão em caso de falha
  }
}

String RTC::obterDiaDaSemana(){
  if (_status != 99){
    DateTime agora = rtc.now();
    return String(_diasDaSemana[agora.dayOfTheWeek()]);
  } else {
    return "Nao Encontrado"; // Retorno padrão em caso de falha
  }
}

float RTC::obterTemperatura(){
  if (_status != 99){
    float temp = rtc.getTemperature();
    return temp; 
  } else {
    return 0.0; // Retorno padrão em caso de falha
  }
}

bool RTC::ajustarDataHoraManual(int ano, int mes, int dia, int hora, int minuto, int segundo){
  if (_status != 99){
    if (dataValida(ano, mes, dia, hora, minuto, segundo)) {
      rtc.adjust(DateTime(ano, mes, dia, hora, minuto, segundo));
      return true;
    }
  }
  return false;
}

bool RTC::estaOperante(){
  if (_status != 99){
    // Testa a comunicação I2C no endereço padrão do DS3231 (0x68)
    Wire.beginTransmission(0x68);
    byte erro = Wire.endTransmission();
    
    if (erro == 0) {
      return true;  // RTC está online e operante!
    }
  }
  _status = 99; // Se falhar na comunicação, isola o componente permanentemente
  return false; 
}

void RTC::atualizar(String &variavelDataFormatada, String &variavelHoraFormatada, String &variavelDiaDaSemana, float &Temperatura){
  unsigned long tempoAtual = millis();

  // Controle de tempo não bloqueante
  if (tempoAtual - _tempoAnterior >= _intervalo){
    
    // Se estiver em falha, apenas zera as variáveis e aborta a leitura
    if (_status == 99) {
      variavelDataFormatada = "00/00/0000";
      variavelHoraFormatada = "00:00:00";
      variavelDiaDaSemana = "Nao Encontrado";
      Temperatura = 0.0;
      info.statusRTC = 0;
      return;
    }
    info.statusRTC = 1;
    
    // Verifica se o módulo continua respondendo
    estaOperante();
    
    // Atualiza as variáveis globais
    variavelDataFormatada = obterDataFormatada();
    variavelHoraFormatada = obterHoraFormatada();
    variavelDiaDaSemana = obterDiaDaSemana();
    Temperatura = obterTemperatura();
    
    _tempoAnterior = tempoAtual;
  }
}

// Retorna true se a data (dia/mes/ano/hora) for valida, false caso contrario
bool RTC::dataValida(int ano, int mes, int dia, int hora, int minuto, int segundo) {
  if (hora < 0 || hora > 23) return false;
  if (minuto < 0 || minuto > 59) return false;
  if (segundo < 0 || segundo > 59) return false;
  if (ano < 2000 || ano > 2099) return false;
  if (mes < 1 || mes > 12) return false;
  if (dia < 1) return false;

  // Quantidade de dias em cada mes (janeiro = indice 0)
  const uint8_t diasPorMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  uint8_t limiteDias = diasPorMes[mes - 1];

  // Regra para Fevereiro em ano bissexto
  if (mes == 2 && (((ano % 4 == 0) && (ano % 100 != 0)) || (ano % 400 == 0))) {
    limiteDias = 29;
  }

  if (dia > limiteDias) return false;

  return true;
}










