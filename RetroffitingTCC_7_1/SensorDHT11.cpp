#include "SensorDHT11.h"

// Pinagem do módulo: Pino 1 = VCC | Pino 2 = DATA | Pino 3 = NC | Pino 4 = GND

SensorDHT11::SensorDHT11(int pino) : _dht(pino, DHT11) {
    _pino = pino;
    _status = 0; // 0 = OK, 99 = Falha
    _tempoAnterior = 0;
    _intervalo = 3000; // 3 segundos (DHT11 exige ao menos 2s entre leituras)
    _falhasConsecutivas = 0;
}

void SensorDHT11::iniciar() {
    _dht.begin();
}

bool SensorDHT11::estaOperante() {
    // Retorna true se o sensor não estiver isolado por falha
    return (_status != 99);
}

void SensorDHT11::atualizar(float &variavelTemperatura, float &variavelUmidade) {
    unsigned long tempoAtual = millis();

    // Controle de tempo não bloqueante
    if (tempoAtual - _tempoAnterior >= _intervalo) {
        _tempoAnterior = tempoAtual;

        // Se estiver em falha, zera as variáveis e aborta a execução
        if (_status == 99 || !estaOperante()) {
            info.statusDHT11 = 0;
            variavelTemperatura = 0.0;
            variavelUmidade = 0.0;
            return;
        }
        info.statusDHT11 = 1;

        // Tenta ler temperatura e umidade
        float t = _dht.readTemperature();
        float u = _dht.readHumidity();

        // O DHT11 é um sensor de protocolo bit-bang: falhas pontuais de leitura
        // (NaN) são normais e não significam que o sensor está desconectado.
        // Só isolamos de verdade após várias falhas SEGUIDAS.
        if (isnan(t) || isnan(u)) {
            _falhasConsecutivas++;
            if (_falhasConsecutivas >= 5) {
                _status = 99; // Só isola depois de 5 falhas seguidas
                variavelTemperatura = 0.0;
                variavelUmidade = 0.0;
            }
            // Se ainda não bateu o limite, mantém as últimas leituras válidas
            // (não sobrescreve variavelTemperatura/variavelUmidade) e tenta de novo no próximo ciclo
            return;
        }

        // Leitura válida: zera o contador de falhas e libera o sensor caso estivesse isolado
        _falhasConsecutivas = 0;
        _status = 0;
        variavelTemperatura = t;
        variavelUmidade = u;
    }
}

bool SensorDHT11::emergencia(float variavelTemperatura, float variavelUmidade) {
    // Dispara alarme se exceder os limites seguros
    if (variavelTemperatura >= 48.0 || variavelUmidade >= 99.0) {
        return true;
    }
    return false;
}