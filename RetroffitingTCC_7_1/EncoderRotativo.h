#pragma once
#include <Arduino.h>
#include <RotaryEncoder.h>

class EncoderRotativo {
  public:
    EncoderRotativo(int CLK, int DT, int SW);

    // Funções padronizadas
    void iniciar(void (*funcaoISR)());
    void atualizar(int &posicao, bool &botaoPressionado);
    bool estaOperante();

    // Interrupção do hardware (chamada pelo ISR no .ino)
    void IRAM_ATTR checarMovimentoEncoder();
    
    // Leitura individual do clique do botão (opcional)
    bool click();

  private:
    RotaryEncoder _encoder; // Instância oculta para manter o encapsulamento
    
    int _CLK;
    int _DT;
    int _SW;
    int _status;

    // Controle de debounce do botão mecânico
    unsigned long _tempoUltimoDebounce;
    bool _ultimoEstadoBotao;
    bool _estadoBotaoDebounced;
};












// =============== EXEMPLO DE CÓDIGO =======================
/*
// Instancia a sua classe nos pinos super tranquilos do ESP32
// CLK = 32, DT = 33, SW = 25
EncoderRotativo meuEncoder(32, 33, 25);

// FUNÇÃO PONTE (ISR): Como o ESP32 não aceita interrupções direto dentro de métodos
// de classes, essa função global serve de ponte e chama o método da sua classe.
void IRAM_ATTR isolarInterrupcao() {
  meuEncoder.checarMovimentoEncoder();
}

void setup() {
  Serial.begin(115200);
  
  // Inicializa o encoder passando a nossa função ponte como recheio
  meuEncoder.iniciar(isolarInterrupcao);
  
  Serial.println("--- Sistema do TCC Inicializado! ---");
}

void loop() {
  // 1. LEITURA DO BOTÃO
  if (meuEncoder.click()) {
    Serial.println("🔘 Botão do encoder foi pressionado!");
  }

  // 2. LEITURA DA POSIÇÃO DO ENCODER
  int posicao = meuEncoder.atualizar();
  
  // Monitora e exibe a posição no Monitor Serial apenas quando ela mudar
  static int posicaoAnterior = 0;
  if (posicao != posicaoAnterior) {
    Serial.print("Posição Atual: ");
    Serial.println(posicao);
    posicaoAnterior = posicao;
  }

  // =====================================================================
  // O seu loop está 100% livre aqui para você estripar os outros 
  // 7 sensores, ligar Wi-Fi, Bluetooth e os leds endereçáveis!
  // =====================================================================
}
*/
