#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Preferences.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "info.h"

// ==========================================
// CONFIGURAÇÃO DE AMOSTRAGEM / BUFFER
// ==========================================
#define INTERVALO_AMOSTRA_MS  20UL  // 50Hz => 1 amostra a cada 20ms
#define TAMANHO_BUFFER        150   // com 150 amostras pendentes (~3s) o logger tenta gravar no SD
#define LOTE_MAXIMO_LINHAS    300   // máximo de linhas gravadas por despejo (limita o tempo com o SPI travado)

// O buffer é CIRCULAR e fica na PSRAM. Assim, se o cartão cair por alguns
// segundos, as amostras continuam sendo guardadas e são gravadas quando ele voltar.
#define CAPACIDADE_BUFFER_PSRAM 1000   // ~20s de amostras (~190KB de PSRAM)
#define CAPACIDADE_BUFFER_DRAM  200    // plano B, se a PSRAM não estiver disponível (~38KB de RAM)

// Cada sessão é dividida em partes de no máximo este tamanho (arquivos menores = menos risco
// e downloads mais rápidos pelo site). 8MB ≈ 7-8 minutos a 50Hz.
#define TAMANHO_MAX_ARQUIVO_BYTES (8UL * 1024UL * 1024UL)

// Tamanho do bloco de escrita no SD (várias linhas por f.write)
#define TAMANHO_CHUNK_SD 4096

// ==========================================
// 1. REGISTRO ÚNICO — uma "amostra" = uma linha do CSV com TODAS as variáveis
// Os textos do RTC ficam em vetores de char (e não em String) para não
// alocar memória dinâmica a cada amostra.
// ==========================================
struct Registro {
    // --- Identificação da amostra ---
    uint32_t      serie;
    unsigned long timestampMilissegundos;   // millis() desde que o ESP32 ligou

    // --- Relógio (RTC) ---
    char  dataRTC[16];
    char  horaRTC[16];
    char  diaDaSemanaRTC[24];
    float temperaturaInternaRTC;

    // --- ESP32-S3 ---
    float    temperaturaESP32S3;
    uint32_t frequenciaESP32S3;

    // --- Contatores (0 = desligado, 1 = ligado) ---
    bool estadoContator[4];

    // --- Acelerômetro do torno (ADXL345) ---
    float acelerometroTornoEixoX;
    float acelerometroTornoEixoY;
    float acelerometroTornoEixoZ;
    float acelerometroTornoPicoDeAceleracao;
    float acelerometroTornoAceleracaoRMS;
    float acelerometroTornoVelocidadeRMS;

    // --- Ambiente do painel (DHT11) ---
    float temperaturaPainelDHT11;
    float umidadePainelDHT11;

    // --- Rotação, fumaça e distância ---
    int      rotacoesPorMinutoSensorHALL;
    float    concentracaoFumacaPPM_FC22;
    uint16_t distanciaSegurancaMilimetrosVL53L0X;

    // --- Termopar do torno ---
    float temperaturaTornoTermopar;

    // --- Medidor de energia (PZEM-004T) ---
    float tensaoPZEM004T;
    float correntePZEM004T;
    float potenciaPZEM004T;
    float consumoPZEM004T;
    float frequenciaRedePZEM004T;
    float fatorDePotenciaPZEM004T;

    // --- Painel ---
    bool  painelAberto;

    // --- Monitor de energia da fonte (INA219) ---
    float tensaoBarramentoINA219;
    float tensaoShuntINA219;
    float tensaoCargaINA219;
    float correnteINA219;
    float potenciaINA219;
};

// ==========================================
// STATUS DO CARTÃO SD
// {"Desconec.","Operante","Desligado","Ausente","Corrompido","Cheio",
//  "Invalido","Falha","OK","!"}
// ==========================================
enum StatusSD_e : uint8_t {
    SD_STATUS_DESCONECTADO = 0,
    SD_STATUS_OPERANTE     = 1,
    SD_STATUS_DESLIGADO    = 2,
    SD_STATUS_AUSENTE      = 3,
    SD_STATUS_CORROMPIDO   = 4,
    SD_STATUS_CHEIO        = 5,
    SD_STATUS_INVALIDO     = 6,
    SD_STATUS_FALHA        = 7,   // houve erro: o logger está tentando religar o cartão sozinho
    SD_STATUS_OK           = 8,
    SD_STATUS_EMERGENCIA   = 9    // "!"
};

// ==========================================
// 2. CLASSE PRINCIPAL
// ==========================================
class ModuloSDLogger {
  public:
    ModuloSDLogger(uint8_t pinoCS = 5);

    void iniciar();

    // true somente quando o cartão está montado E gravando normalmente
    bool estaOperante();

    // true quando o cartão está montado e pode ser LIDO pelo site (inclui "Cheio")
    bool sdDisponivel();

    void atualizar(int &tamanhoSD, int &espacoLivreSD, uint8_t &statusEspecificoSD);

    // Chame isso a cada volta de uma task dedicada.
    // Por dentro, só REALMENTE captura uma amostra a cada INTERVALO_AMOSTRA_MS,
    // grava no SD quando há amostras suficientes e, se o cartão falhar,
    // tenta religá-lo sozinho (com intervalos crescentes) sem perder as amostras.
    void coletarAmostra();

    void fecharEmergencia();

    // Trava/libera o SPI do cartão SD (usado pelo logger e pelo site)
    bool travarBarramento(TickType_t tempoEspera = pdMS_TO_TICKS(100));
    void liberarBarramento();

    // Ponte para o módulo Wi-Fi
    File abrirArquivoWeb(String caminho);
    void fecharArquivoWeb(File &arquivo);
    size_t lerArquivoWebSeguro(File &arquivo, uint8_t *buffer, size_t tamanhoBuffer);

    // true se o caminho é o CSV que o logger está mantendo aberto para gravação agora.
    // Não usa o mutex (é consultado a cada arquivo do site, não pode falhar por timeout).
    // Com a gravação pausada por cliente, o CSV fica fechado e pode ser baixado.
    bool ehArquivoAtivo(const String &caminho);

    // Chamado pelo módulo Web: enquanto houver alguém conectado no Wi-Fi, o logger NÃO
    // acessa o cartão (nem coleta amostras); volta sozinho quando todos saírem.
    // A recuperação do cartão (remontagem) continua funcionando durante a pausa.
    void pausarPorCliente(bool pausar);
    bool pausadoPorCliente() { return _pausadoPorCliente; }

    // Lista os arquivos da pasta /Registro em JSON: [{"nome":"...","tamanho":123}, ...]
    // (o arquivo que está sendo gravado agora não aparece na lista)
    String listarRegistrosJson();

    // Diagnóstico
    uint32_t totalFalhas()      { return _totalFalhas; }
    uint32_t amostrasPerdidas() { return _amostrasPerdidas; }

  private:
    uint8_t _pinoCS;
    volatile uint8_t _status;
    volatile bool    _montado;          // cartão montado e legível
    bool             _sessaoIniciada;
    volatile bool    _pausadoPorCliente; // true = há alguém conectado no site, gravação pausada
    char             _caminhoAtivo[48];  // cópia de _arqRegistro para consulta sem mutex

    SemaphoreHandle_t _mutexSPI;
    Preferences _preferencias;

    unsigned long _tempoAnteriorAmostra;

    static const uint32_t ESPACO_MINIMO_BYTES = 512UL * 1024UL; // 512KB

    uint16_t _sessaoAtual;
    uint8_t  _parteAtual;
    uint32_t _serie;
    String   _arqRegistro;
    uint32_t _bytesArquivoAtual;
    uint64_t _livreBytes;               // estimativa: calculada no boot e descontada a cada gravação

    // Buffer circular de amostras
    Registro *_buffer;
    uint16_t  _capacidade;
    uint16_t  _cabeca;                  // próxima posição de escrita
    uint16_t  _cauda;                   // próxima amostra a gravar
    uint16_t  _contagem;                // amostras pendentes

    // Bloco de formatação/escrita (fica no objeto, não na pilha da task)
    char _chunk[TAMANHO_CHUNK_SD];

    // Recuperação automática
    unsigned long _proximaTentativaMs;
    uint8_t       _tentativasRecuperacao;
    volatile uint32_t _geracao;         // aumenta a cada (re)montagem do cartão
    uint32_t          _geracaoWeb;      // geração em que o arquivo do site foi aberto

    // Contadores de diagnóstico
    uint32_t _totalFalhas;
    uint32_t _amostrasPerdidas;
    uint32_t _linhasInvalidas;

    bool    alocarBuffer();
    uint8_t montarEValidar(uint32_t frequenciaHz);
    void    carregarSessao();
    void    calcularEspaco();
    void    nomearArquivo();
    bool    prepararArquivo(bool novaParte);
    bool    espacoSuficiente();

    void        despejarBuffer();
    const char* gravarLote(uint16_t lote, size_t &totalGravado);
    void        registrarFalha(const char *motivo);

    bool precisaRecuperar();
    void tentarRecuperar();
    void agendarTentativa();
};
