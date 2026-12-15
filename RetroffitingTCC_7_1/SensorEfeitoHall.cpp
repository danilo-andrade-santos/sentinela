#include "SensorEfeitoHall.h"

SensorEfeitoHall::SensorEfeitoHall(int pino) {
    _pino = pino;
    _status = 0; // 0 = OK, 99 = Falha
    
    _tempoAnterior = 0;
    _intervalo = 5000;  // Tempo da janela para cálculo do RPM (5 segundos)
    
    _voltas = 0;
    _contatoEixo = 1;         // Inicia em HIGH devido ao INPUT_PULLUP
    _contatoEixoAnterior = 1;
}

void SensorEfeitoHall::iniciar() {
    pinMode(_pino, INPUT_PULLUP);
}

bool SensorEfeitoHall::estaOperante() {
    // Como é um pino digital simples, não há como testar a conexão física,
    // então assumimos que está operante a menos que entre em falha manual (99).
    if (_status != 99) {
        return true;
    }
    return false;
}

void SensorEfeitoHall::atualizar(int &variavelRPM) {
    // 1. PROTEÇÃO CONTRA FALHAS
    // Se o componente foi isolado, retorna 0 e ignora o processamento
    if (_status == 99 || !estaOperante()) {
        variavelRPM = 0;
        info.statusSensorHALL = 0;
        return;
    }
    info.statusSensorHALL = 1;

    // 2. LEITURA CONTÍNUA (POLLING)
    // Isso deve rodar o mais rápido possível para não perder o pulso do imã
    _contatoEixo = digitalRead(_pino);

    // Verifica a borda de subida (transição de LOW para HIGH quando o imã passa)
    if (_contatoEixo != _contatoEixoAnterior && _contatoEixoAnterior == LOW) {
        _voltas++;
    }
    
    _contatoEixoAnterior = _contatoEixo;

    // 3. CÁLCULO DO RPM
    unsigned long tempoAtual = millis();
    
    if (tempoAtual - _tempoAnterior >= _intervalo) {
        
        // Fórmula otimizada: evita o risco de divisão por zero ou arredondamento falho
        // 60000UL é a quantidade de milissegundos em 1 minuto (Unsigned Long)
        variavelRPM = (_voltas * 60000UL) / _intervalo;
        
        // Zera o contador e reinicia a janela de tempo
        _voltas = 0;
        _tempoAnterior = tempoAtual;
    }
}