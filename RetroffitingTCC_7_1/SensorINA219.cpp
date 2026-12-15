#include "SensorINA219.h"

SensorINA219::SensorINA219(uint8_t endereco) : _sensor(endereco) {
    _endereco = endereco;
    _status = 0; // 0 = OK, 99 = Falha
    _tempoAnterior = 0;
    _intervalo = 300; // Lê a potência e tensão a cada 100ms

    _ultimaTensaoBarramento = 0.0;
    _ultimaTensaoShunt = 0.0;
    _ultimaTensaoCarga = 0.0;
    _ultimaCorrente = 0.0;
    _ultimaPotencia = 0.0;
}

void SensorINA219::iniciar() {
    if (!_sensor.begin()) {
        _status = 99; // Se não iniciar, isola o componente
    }
}

bool SensorINA219::estaOperante() {
    if (_status != 99) {
        Wire.beginTransmission(_endereco);
        byte erro = Wire.endTransmission();
        
        if (erro == 0) {
            return true; // Sensor respondeu no I2C!
        }
    }
    
    _status = 99; // Falhou na comunicação, isola permanentemente
    return false;
}

void SensorINA219::atualizar(float &vTensaoBarramento, float &vTensaoShunt, float &vTensaoCarga, float &vCorrente, float &vPotencia) {
    unsigned long tempoAtual = millis();

    // Controle de tempo não bloqueante
    if (tempoAtual - _tempoAnterior >= _intervalo) {
        
        // Se estiver em falha, zera tudo e aborta
        if (_status == 99) {
            vTensaoBarramento = 0.0;
            vTensaoShunt      = 0.0;
            vTensaoCarga      = 0.0;
            vCorrente         = 0.0;
            vPotencia         = 0.0;
            info.statusINA219 = 0;
            return;
        }
        info.statusINA219 = 1;

        // Verifica se o módulo continua respondendo fisicamente
        estaOperante();

        // Se o teste acima isolou o sensor, também zera as variáveis
        if (_status == 99) {
            vTensaoBarramento = 0.0;
            vTensaoShunt      = 0.0;
            vTensaoCarga      = 0.0;
            vCorrente         = 0.0;
            vPotencia         = 0.0;
            return;
        }

        // Realiza as leituras físicas do módulo
        _ultimaTensaoBarramento = _sensor.getBusVoltage_V();
        _ultimaTensaoShunt      = _sensor.getShuntVoltage_mV();
        _ultimaCorrente         = _sensor.getCurrent_mA();
        _ultimaPotencia         = _sensor.getPower_mW();
        
        // Calcula a tensão total na carga
        _ultimaTensaoCarga = _ultimaTensaoBarramento + (_ultimaTensaoShunt / 1000.0);

        // Atribui os valores lidos às variáveis da função (referências)
        vTensaoBarramento = _ultimaTensaoBarramento;
        vTensaoShunt      = _ultimaTensaoShunt;
        vTensaoCarga      = _ultimaTensaoCarga;
        vCorrente         = _ultimaCorrente;
        vPotencia         = _ultimaPotencia;

        _tempoAnterior = tempoAtual;
    }
}

// Imprime as últimas leituras no monitor serial
void SensorINA219::imprimirLeituras() {
    if (_status == 99) {
        Serial.println("INA219 OFF - Leituras Zeradas ou Sensor Desconectado");
        return;
    }
    
    Serial.println("----------------------------------------");
    Serial.print("Tensao de barramento: "); Serial.print(_ultimaTensaoBarramento, 3); Serial.println(" V");
    Serial.print("Tensao de shunt:      "); Serial.print(_ultimaTensaoShunt, 3);      Serial.println(" mV");
    Serial.print("Tensao de carga:      "); Serial.print(_ultimaTensaoCarga, 3);      Serial.println(" V");
    Serial.print("Corrente:             "); Serial.print(_ultimaCorrente, 3);         Serial.println(" mA");
    Serial.print("Potencia:             "); Serial.print(_ultimaPotencia, 3);         Serial.println(" mW");
    Serial.println("----------------------------------------");
}