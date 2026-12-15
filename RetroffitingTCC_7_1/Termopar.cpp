#include "Termopar.h"

// Lista de inicialização do C++: passa os pinos direto para o objeto interno da Adafruit
Termopar::Termopar(int clk, int cs, int so) : _sensor(clk, cs, so) {
    _clk = clk;
    _cs = cs;
    _so = so;
    _tempoUltimaLeitura = 0;
    _intervaloLeitura = 1000; // Tempo seguro, pois o MAX6675 exige no min 250ms
    _status = 0; // 0 = OK, 99 = Falha
}

void Termopar::iniciar() {
    // O chip MAX6675 precisa de cerca de 500ms para estabilizar as tensões
    // internas logo após ser energizado. (Delay ok aqui, pois roda no setup)
    delay(500); 
}

float Termopar::lerCelsius() {
    // Se o componente já foi isolado, ignora a comunicação e retorna 0
    if (_status == 99) {
        return 0.0;
    }
    
    // Chama o método da biblioteca base
    float leitura = _sensor.readCelsius();
    
    // Se o termopar desconectar, a biblioteca costuma retornar NAN (Not a Number)
    if (isnan(leitura)) {
        _status = 99; // Marca a falha ANTES de retornar (Correção aplicada)
        return 0.0;
    }
    
    return leitura;
}

bool Termopar::atualizar(float &temperatura){
    unsigned long tempoAtual = millis();

    // Controle de tempo não bloqueante
    if (tempoAtual - _tempoUltimaLeitura >= _intervaloLeitura) {
        _tempoUltimaLeitura = tempoAtual;
        
        // Atribui a leitura validada à variável global
        temperatura = lerCelsius();
        temperatura == 0.0 ? info.statusTermopar = 0 : info.statusTermopar = 1;
        return true;
    }
    return false;
}

bool Termopar::emergencia(){
    // Usa sua própria função lerCelsius para evitar dupla comunicação no barramento SPI
    // e já trazer o valor tratado (0.0 em caso de falha). Variavel corrigida para float.
    float temperatura = lerCelsius();
    
    // Dispara a emergência se a temperatura atingir ou passar do limite
    if (temperatura >= 80.0) {
        return true;
    }
    return false;
}
















