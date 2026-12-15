// o sensor é sensivel ao infravermelho da luz do sol

#include "SensorVL53L0X.h"

SensorVL53L0X::SensorVL53L0X(uint8_t pinXshut) {
    _status = 0; // 0 = OK, 99 = Falha
    _tempoAnterior = 0;
    _intervalo = 200; // Lê a cada 50ms
    _pinXshut = pinXshut;
}

void SensorVL53L0X::iniciar() {
    // Reset físico real do sensor via XSHUT.
    // O VL53L0X NUNCA perde energia quando o ESP32-S3 reseta (upload novo
    // ou botão de reset físico) — sem isso, o sensor mantém o estado
    // interno da sessão anterior (ex: ranging contínuo já em andamento) e
    // o init()/startContinuous() novo fica inconsistente, travando a
    // leitura em 0 ou em 8190 dependendo do timing exato do reset.
    Serial.println("VL53L0X: [1/5] configurando pino XSHUT...");
    Serial.flush();
    pinMode(_pinXshut, OUTPUT);

    Serial.println("VL53L0X: [2/5] XSHUT LOW (desligando sensor)...");
    Serial.flush();
    digitalWrite(_pinXshut, LOW);
    delay(10); // mantém desligado tempo suficiente para garantir o reset interno

    Serial.println("VL53L0X: [3/5] XSHUT HIGH (religando sensor)...");
    Serial.flush();
    digitalWrite(_pinXshut, HIGH);
    delay(10); // datasheet pede só ~1.2ms de boot; 10ms dá margem de sobra

    Serial.println("VL53L0X: [4/5] chamando setTimeout()...");
    Serial.flush();
    _sensor.setTimeout(100);

    Serial.println("VL53L0X: [5/5] entrando no loop de init()...");
    Serial.flush();

    bool ok = false;
    uint8_t tentativa;
    for (tentativa = 0; tentativa < 5 && !ok; tentativa++) {
        Serial.printf("VL53L0X: chamando _sensor.init() (tentativa %d)...\n", tentativa + 1);
        Serial.flush();
        ok = _sensor.init();
        if (!ok) {
            Serial.printf("VL53L0X: tentativa %d de init() falhou\n", tentativa + 1);
            delay(50);
        }
    }

    if (!ok) {
        Serial.println("VL53L0X: falhou em TODAS as tentativas de init()");
        _status = 99;
        return;
    }
    
    _status = 0;
    _sensor.startContinuous(_intervalo);
}

bool SensorVL53L0X::estaOperante() {
    if (_status != 99) {
        Wire.beginTransmission(0x29);
        byte erro = Wire.endTransmission();

        if (erro == 0) {
            return true;
        }
    }
    
    _status = 99;
    return false;
}

void SensorVL53L0X::atualizar(uint16_t &distancia_mm) {
    unsigned long tempoAtual = millis();

    if (tempoAtual - _tempoAnterior >= _intervalo) {

        if (_status == 99) {
            distancia_mm = 0;
            info.statusVL53L0X = 0;
            return;
        }
        info.statusVL53L0X = 1;

        // Verifica se o módulo continua respondendo fisicamente.
        // Só uma falha REAL de comunicação I2C justifica isolar o sensor.
        // if (!estaOperante()) {
        //     distancia_mm = 0;
        //     return;
        // }

        // Faz a leitura da distância
        uint16_t leitura = _sensor.readRangeContinuousMillimeters();
        // uint16_t leitura = _sensor.readRangeSingleMillimeters();  // <-- teste single-shot
        // Serial.printf("VL53 RAW: leitura=%u | timeoutOccurred=%d\n", leitura, _sensor.timeoutOccurred());
        // Timeout ou código de "fora de alcance" (8190+) é uma leitura pontual
        // inválida (nada na frente, interferência de luz solar, reflexo ruim) —
        // NÃO significa que o sensor quebrou. Não isola o componente por isso.
        if (_sensor.timeoutOccurred() || leitura >= 8190) {
            distancia_mm = 8190; // sinaliza "fora de alcance/leitura inválida" sem matar o sensor
        } else {
            distancia_mm = leitura;
        }

        _tempoAnterior = tempoAtual;
    }
}