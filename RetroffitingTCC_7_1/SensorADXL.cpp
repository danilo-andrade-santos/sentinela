/*
  ╔══════════════════════════════════════════════════════════════════════════════╗
  ║                    GUIA DE USO - SensorADXL.h                               ║
  ╚══════════════════════════════════════════════════════════════════════════════╝

  📌 INSTANCIAÇÃO:
  ─────────────────────────────────────────────────────────────────────────────
  SensorADXL sensor(0);    // Sensor no endereço I2C 0x53
  // OU
  SensorADXL sensor(1);    // Sensor no endereço I2C 0x1D

  
  📌 INICIALIZAÇÃO (setup):
  ─────────────────────────────────────────────────────────────────────────────
  int statusSensor = 0;
  
  if (sensor.iniciar(statusSensor)) {
    Serial.println("✅ Sensor iniciado com sucesso!");
  } else {
    Serial.println("❌ Falha ao iniciar sensor");
    // O sensor automaticamente vai retornar _status = 99 e parar de funcionar
  }

  
  📌 NO LOOP (loop):
  ─────────────────────────────────────────────────────────────────────────────
  
  // 1️⃣ LEITURA RÁPIDA (a cada 5ms):
  float aceleracaoX, aceleracaoY, aceleracaoZ;
  sensor.atualizar(aceleracaoX, aceleracaoY, aceleracaoZ);
  
  Serial.print("X: "); Serial.print(aceleracaoX);
  Serial.print(" | Y: "); Serial.print(aceleracaoY);
  Serial.print(" | Z: "); Serial.println(aceleracaoZ);

  
  // 2️⃣ CÁLCULOS (a cada 500ms aproximadamente - 100 amostras de 5ms):
  float picoAcelacao, rmsAcelacao, rmsVelocidade;
  
  if (sensor.calcular(picoAcelacao, rmsAcelacao, rmsVelocidade)) {
    // Retorna true quando coleta 100 amostras
    Serial.print("Pico de Aceleração: "); Serial.println(picoAcelacao);
    Serial.print("RMS Aceleração: "); Serial.println(rmsAcelacao);
    Serial.print("RMS Velocidade: "); Serial.println(rmsVelocidade);
  }

  
  // 3️⃣ VERIFICAR EMERGÊNCIA:
  if (sensor.emergencia()) {
    Serial.println("🚨 EMERGÊNCIA DETECTADA!");
    // Faça algo urgente aqui
  }

  
  // 4️⃣ VERIFICAR SE SENSOR ESTÁ VIVO (opcional):
  if (!sensor.estaOperante()) {
    Serial.println("⚠️ Sensor desconectado ou com falha!");
    // O sensor já foi colocado em _status = 99 automaticamente
    // Ele vai retornar zeros até reconectar
  }


  ╔══════════════════════════════════════════════════════════════════════════════╗
  ║                         FLUXO AUTOMÁTICO                                     ║
  ╚══════════════════════════════════════════════════════════════════════════════╝

  SensorADXL GERENCIA AUTOMATICAMENTE:
  
  ✅ Leitura contínua de dados (a cada 5ms)
  ✅ Verificação de conexão (a cada 250ms)
  ✅ Calibração automática (primeiras 50 amostras)
  ✅ Detecção de falhas (transforma erros em _status = 99)
  ✅ Cálculo de pico, RMS aceleração e RMS velocidade
  ✅ Detecção de emergência baseada em limiares

  VOCÊ SÓ PRECISA CHAMAR:
  
  1. sensor.atualizar()  → Para ler dados brutos
  2. sensor.calcular()   → Para processar e obter métricas
  3. sensor.emergencia() → Para verificar se há alerta
*/

#include "SensorADXL.h"

SensorADXL::SensorADXL(bool local)
  : _sensor(local) {
  _endereco = local == 0 ? 0x53 : 0x1D;
  _status = 0;
  _tempoAnterior = 0;
  _tempoAnteriorLeitura = 0; // Inicializando o novo atributo
  _intervalo = 5;
  _contadorEmergencia = 0;
  _amostrasColetadas = 0;
  _calibrado = false;  
  _offsetX = 0;
  _offsetY = 0;
  _offsetZ = 0;  
  _amostrasCalibracao = 0;
  _tempoAnteriorConferir = 0;
  _intervaloConferir = 250;
  _picoAcelGlobal = 0;
  _somaAcelQuadGlobal = 0;
  _somaVelQuadGlobal = 0;
  _velAtualX = 0;
  _velAtualY = 0;
  _velAtualZ = 0;
  _ultimoX = 0.0;
  _ultimoY = 0.0;
  _ultimoZ = 0.0;
}

bool SensorADXL::iniciar() {
  if (_sensor.begin(_endereco)) {
    _sensor.setRange(ADXL345_RANGE_8_G);
    atualizarStatus(0);  // Status OK
    return true;
  } else {
    atualizarStatus(99);  // Status ERRO
    return false;
  }
}

void SensorADXL::atualizarStatus(int resultado) {
  _status = (resultado == 0) ? 0 : 99;
}

void SensorADXL::verificarOperacao() {
  unsigned long tempoAtual = millis();
  
  if (tempoAtual - _tempoAnteriorConferir >= _intervaloConferir) {
    _tempoAnteriorConferir = tempoAtual;
    
    // NOTA: setTimeOut pode não compilar em placas Arduino AVR clássicas.
    #if defined(ESP8266) || defined(ESP32)
      Wire.setTimeOut(50);
    #endif
    
    Wire.beginTransmission(_endereco);
    int resultado = Wire.endTransmission();
    atualizarStatus(resultado);
  }
}

void SensorADXL::atualizar(float &variavelX, float &variavelY, float &variavelZ) {
  // Verifica operação do sensor a cada 250ms
  verificarOperacao();

  // Se sensor falhou, retorna os últimos valores (ou zeros)
  if (_status == 99) {
    variavelX = 0.0;
    variavelY = 0.0;
    variavelZ = 0.0;
    if (_endereco == 0x53) {
      info.statusADXL_Torno = 0;
    } else {
      info.statusADXL_Painel = 0;
    }
    return;
  }

  unsigned long tempoAtual = millis();

  // Leitura normal do sensor a cada 5ms - Usando o atributo da instância!
  if (tempoAtual - _tempoAnteriorLeitura >= _intervalo) {
    _tempoAnteriorLeitura = tempoAtual;

    if (_endereco == 0x53) {
      info.statusADXL_Torno = 1;
    } else {
      info.statusADXL_Painel = 1;
    }

    sensors_event_t evento;
    _sensor.getEvent(&evento);
    _ultimoX = evento.acceleration.x;
    _ultimoY = evento.acceleration.y;
    _ultimoZ = evento.acceleration.z;
  }

  // SEMPRE atribui um valor válido às referências, evitando lixo de memória
  variavelX = _ultimoX;
  variavelY = _ultimoY;
  variavelZ = _ultimoZ;
}

bool SensorADXL::estaOperante() {
  return (_status == 0);
}

void SensorADXL::calcular(float &picoAcel, float &rmsAcel, float &rmsVel, float &x, float &y, float &z) {
  if (_status == 99) {
    picoAcel = 0.0;
    rmsAcel = 0.0;
    rmsVel = 0.0;
    x = 0.0;
    y = 0.0;
    z = 0.0;
    return;
  }

  unsigned long tempoAtual = millis();

  if (tempoAtual - _tempoAnterior >= _intervalo) {
    _tempoAnterior = tempoAtual;

    atualizar(x, y, z);

    if (!_calibrado) {
      _offsetX += x;
      _offsetY += y;
      _offsetZ += z;
      _amostrasCalibracao++;
      if (_amostrasCalibracao >= 50) {
        _offsetX /= 50.0;
        _offsetY /= 50.0;
        _offsetZ /= 50.0;
        _calibrado = true;
      }
      return;
    }

    float acelRealX = x - _offsetX;
    float acelRealY = y - _offsetY;
    float acelRealZ = z - _offsetZ;
    float dt = _intervalo / 1000.0;

    // Filtro de banda morta (ajusta ruídos mínimos)
    if (abs(acelRealX) < 0.05) acelRealX = 0;
    if (abs(acelRealY) < 0.05) acelRealY = 0;
    if (abs(acelRealZ) < 0.05) acelRealZ = 0;

    float acelGlobalAtual = sqrt((acelRealX * acelRealX) + (acelRealY * acelRealY) + (acelRealZ * acelRealZ));

    if (acelGlobalAtual > _picoAcelGlobal) _picoAcelGlobal = acelGlobalAtual;
    _somaAcelQuadGlobal += (acelGlobalAtual * acelGlobalAtual);

    // Integração com fator de esquecimento (leaky integrator) para evitar drift
    _velAtualX = (_velAtualX + (acelRealX * dt)) * 0.95;
    _velAtualY = (_velAtualY + (acelRealY * dt)) * 0.95;
    _velAtualZ = (_velAtualZ + (acelRealZ * dt)) * 0.95;

    float velGlobal_mms = sqrt((_velAtualX * _velAtualX) + (_velAtualY * _velAtualY) + (_velAtualZ * _velAtualZ)) * 1000.0;
    _somaVelQuadGlobal += (velGlobal_mms * velGlobal_mms);

    _amostrasColetadas++;

    if (_amostrasColetadas >= 100) {
      picoAcel = _picoAcelGlobal;                  
      rmsAcel = sqrt(_somaAcelQuadGlobal / 100.0);  
      rmsVel = sqrt(_somaVelQuadGlobal / 100.0);    

      // Reset para a próxima janela
      _amostrasColetadas = 0;
      _somaAcelQuadGlobal = 0;
      _somaVelQuadGlobal = 0;
      _velAtualX = 0;
      _velAtualY = 0;
      _velAtualZ = 0;
      _picoAcelGlobal = 0;
    }
  }
}


/* Exemplo de Código:

SensorADXL sensor(0);

  void setup() {
    Serial.begin(115200);
    Wire.begin();
    
    int status = 0;
    if (!sensor.iniciar(status)) {
      Serial.println("Erro ao inicializar!");
      while(1);
    }
  }

  void loop() {
    float x, y, z;
    sensor.atualizar(x, y, z);
    
    float pico, rmsAcel, rmsVel;
    if (sensor.calcular(pico, rmsAcel, rmsVel)) {
      Serial.print("Pico: "); Serial.println(pico);
    }
    
    if (sensor.emergencia()) {
      Serial.println("ALERTA!");
    }
    
    delay(10);
  }

*/