#include "PZEM004T.h"

// Repassa a porta Serial (Serial2), RX e TX para a biblioteca base do PZEM004Tv30
PZEM004T::PZEM004T(int RX, int TX, HardwareSerial& portaSerial)
  : _pzem(portaSerial, (uint8_t)RX, (uint8_t)TX) {
    _status = 0; // 0 = OK, 99 = Falha
    _tempoAnterior = 0;
    _intervalo = 200; // 200ms de intervalo para leitura Serial
}

void PZEM004T::iniciar() {
    // A inicialização da porta Serial é tratada internamente pelo PZEM004Tv30
}

bool PZEM004T::estaOperante() {
    return (_status != 99);
}

void PZEM004T::atualizar(float &tensao, float &corrente, float &potencia, float &consumo, float &frequencia, float &fp) {
    unsigned long tempoAtual = millis();

    // Controle de tempo não bloqueante
    if (tempoAtual - _tempoAnterior >= _intervalo) {
        _tempoAnterior = tempoAtual;

        // Se estiver em falha, zera todas as variáveis e aborta a execução
        if (_status == 99 || !estaOperante()) {
            tensao     = 0.0;
            corrente   = 0.0;
            potencia   = 0.0;
            consumo    = 0.0;
            frequencia = 0.0;
            fp         = 0.0;
            info.statusPZEM004T = 0;
            return;
        }
        info.statusPZEM004T = 1;

        // Tenta ler a tensão para checar a integridade da comunicação
        float v = _pzem.voltage();

        // Se o sensor desconectar ou a rede AC cair totalmente, a biblioteca retorna NaN
        if (isnan(v)) {
            _status = 99; // Marca a falha e isola o componente
            tensao     = 0.0;
            corrente   = 0.0;
            potencia   = 0.0;
            consumo    = 0.0;
            frequencia = 0.0;
            fp         = 0.0;
            return;
        }

        // Lê os demais parâmetros elétricos
        float c  = _pzem.current();
        float p  = _pzem.power();
        float e  = _pzem.energy();
        float f  = _pzem.frequency();
        float factor = _pzem.pf();

        // Atribui os valores tratados às variáveis
        tensao     = v;
        corrente   = isnan(c) ? 0.0 : c;
        potencia   = isnan(p) ? 0.0 : p;
        consumo    = isnan(e) ? 0.0 : e;
        frequencia = isnan(f) ? 0.0 : f;
        fp         = isnan(factor) ? 0.0 : factor;
    }
}