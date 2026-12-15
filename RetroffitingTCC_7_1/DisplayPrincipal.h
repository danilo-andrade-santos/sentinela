#pragma once
#include <Arduino.h>
#include "info.h"
#include <U8g2lib.h>

class DisplayPrincipal {
  public:
    DisplayPrincipal(uint8_t clock, uint8_t data, uint8_t cs);
    void iniciar();
    bool estaOperando();
    void atualizar(int tela);
    void desenhaCabecalho(const char *titulo, const char *infoDireita, bool tituloCentralizado = false);
    void ociloscopio( 
      const float* historico,
      const char* textoEsquerda,
      const char* textoDireita,
      float valorMinimo, float valorMaximo,        // ALTERADO: era int
      const char* textoTopo,
      const char* textoMeio,
      const char* textoBase,
      float limiteSuperior, float limiteInferior,  // ALTERADO: era int
      bool usarLimiteSuperior, bool usarLimiteInferior
    );
    void valorReal(
      const char* textoEsquerda, const char* textoDireita,
      float valorAtual, float valorMin, float valorMax,
      float barraMinima, float barraMaxima,
      float limiteSuperior, float limiteInferior,
      bool usarLimiteSuperior, bool usarLimiteInferior, int casasDec = 2
    );
    void panorama(
      const char* textoEsquerda, const char* textoDireita,
      const float* hist,
      float valorAtual, float barraMinima, float barraMaxima,
      float limiteSuperior, float limiteInferior,
      bool usarLimiteSuperior, bool usarLimiteInferior,
      int casasDecimais = 0
    );
    void comparacaoBarras(
      const char* titulo,
      const char* rotulo1, const char* valorTexto1, float valor1, float minimo1, float maximo1,
      const char* rotulo2, const char* valorTexto2, float valor2, float minimo2, float maximo2
    );
    void comparacaoSimples(
      const char* titulo,
      const char* rotulo1, const char* valorTexto1,
      const char* rotulo2, const char* valorTexto2
    );
    void comparacaoA4(
      const char* titulo,
      const char* rotulo1, const char* valor1,   // superior esquerdo
      const char* rotulo2, const char* valor2,   // superior direito
      const char* rotulo3, const char* valor3,   // inferior esquerdo
      const char* rotulo4, const char* valor4
    );
  private:
    U8G2_ST7920_128X64_F_SW_SPI u8g2;
    unsigned long tempoAnteriorInterno, tempoAnterior, tempoAtual;
    int tamanho, distancia;
    bool piscarMensagem;
};