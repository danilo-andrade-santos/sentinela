#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

struct SensorLed {
    uint8_t numLed;
    uint8_t cor[3]; // cor[0] = R, cor[1] = G, cor[2] = B
    bool piscando;
};

class FitaLed {
  public:
    // Construtor e Destrutor
    FitaLed(uint8_t numLeds, uint8_t pinoDados);
    ~FitaLed();

    // Funções padronizadas
    void iniciar(uint8_t iluminacao = 50);
    void atualizar(bool rainbow, SensorLed sensor[]);
    bool estaOperante();

    // Utilitários de controle
    void atualizarLedIndividual(uint8_t numLed, uint8_t r = 0, uint8_t g = 0, uint8_t b = 0);
    void executarRainbow();
    void apagarTodos();

  private:
    Adafruit_NeoPixel _pixels;
    uint8_t _numLeds;
    uint8_t _pinoDados;
    int _status;

    // Arrays dinâmicos gerenciados internamente por objeto
    unsigned long* _temposAnteriores;
    bool* _estadoLeds;

    // Controle de tempo do Rainbow
    unsigned long _tempoAnteriorRainbow;
    long _primeiroPixelHue;
};