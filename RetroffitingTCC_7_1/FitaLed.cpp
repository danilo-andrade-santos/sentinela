#include "FitaLed.h"

FitaLed::FitaLed(uint8_t numLeds, uint8_t pinoDados)
  : _pixels(numLeds, pinoDados, NEO_GRB + NEO_KHZ800) {
    _numLeds = numLeds;
    _pinoDados = pinoDados;
    _status = 0; // 0 = OK, 99 = Falha

    _tempoAnteriorRainbow = 0;
    _primeiroPixelHue = 0;

    _temposAnteriores = new unsigned long[_numLeds]();
    _estadoLeds = new bool[_numLeds]();
}

FitaLed::~FitaLed() {
    delete[] _temposAnteriores;
    delete[] _estadoLeds;
}

void FitaLed::iniciar(uint8_t iluminacao) {
    _pixels.begin();
    _pixels.setBrightness(iluminacao);
    apagarTodos();
}

bool FitaLed::estaOperante() {
    return (_status != 99);
}

void FitaLed::atualizarLedIndividual(uint8_t numLed, uint8_t r, uint8_t g, uint8_t b) {
    if (numLed < _numLeds) {
        _pixels.setPixelColor(numLed, _pixels.Color(r, g, b));
        _pixels.show();
    }
}

void FitaLed::apagarTodos() {
    _pixels.clear();
    _pixels.show();
}

void FitaLed::executarRainbow() {
    unsigned long tempoAtual = millis();

    // Reduzido para 30ms para dar tempo da CPU processar I2C e Watchdog
    if (tempoAtual - _tempoAnteriorRainbow >= 30) {
        _tempoAnteriorRainbow = tempoAtual;

        for (int i = 0; i < _numLeds; i++) {
            int pixelHue = _primeiroPixelHue + (i * 65536L / _numLeds);
            _pixels.setPixelColor(i, _pixels.gamma32(_pixels.ColorHSV(pixelHue)));
        }
        
        _pixels.show();
        _primeiroPixelHue += 1026;
    }
}

void FitaLed::atualizar(bool rainbow, SensorLed sensor[]) {
    if (_status == 99 || !estaOperante()) return;

    if (rainbow) {
        executarRainbow();
        return;
    }

    unsigned long tempoAtual = millis();

    // PROTEÇÃO CRÍTICA: Limita a atualização física a no máximo 1 vez a cada 50ms
    if (tempoAtual - _tempoAnteriorRainbow < 50) {
        return;
    }
    _tempoAnteriorRainbow = tempoAtual;

    for (int i = 0; i < _numLeds; i++) {
        uint8_t idx = sensor[i].numLed;

        if (idx >= _numLeds) continue;

        if (sensor[i].piscando) {
            if (tempoAtual - _temposAnteriores[idx] >= 750) {
                _temposAnteriores[idx] = tempoAtual;
                _estadoLeds[idx] = !_estadoLeds[idx];
            }

            if (_estadoLeds[idx]) {
                _pixels.setPixelColor(idx, _pixels.Color(sensor[i].cor[0], sensor[i].cor[1], sensor[i].cor[2]));
            } else {
                _pixels.setPixelColor(idx, _pixels.Color(0, 0, 0));
            }
        } else {
            _pixels.setPixelColor(idx, _pixels.Color(sensor[i].cor[0], sensor[i].cor[1], sensor[i].cor[2]));
        }
    }

    _pixels.show();
}