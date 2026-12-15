#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Definições de hardware e layout da tela OLED 128x64
#define LARGURA_TELA 128
#define ALTURA_TELA 64
#define MAX_CARACTERES 20   // Tamanho máximo de uma linha (fonte tam 1)
#define MARGEM_BORDA 4      // Espaço entre a borda da tela e o texto
#define TOTAL_LINHAS 7      // Quantidade de linhas no histórico visual

class DisplaySecundario {
  public:
    // Construtor com endereço I2C padrão (0x3C)
    DisplaySecundario(uint8_t endereco = 0x3C);

    // Funções padronizadas
    bool iniciar();
    bool estaOperante();

    // Métodos de exibição
    void mostrarMensagem(String mensagem);
    void telaEmergencia(String mensagemAcima = "", String mensagemPropria = "");
    void limpar();

  private:
    Adafruit_SSD1306 _display;
    uint8_t _endereco;
    int _status;
    String _bufferMensagens[TOTAL_LINHAS];

    String limitarTexto(String texto);
};