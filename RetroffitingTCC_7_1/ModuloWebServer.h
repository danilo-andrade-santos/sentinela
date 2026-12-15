#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include "ModuloSDLogger.h"
#include "info.h"

// ==========================================
// CONFIGURAÇÃO PADRÃO DA REDE WI-FI (Access Point)
// Troque aqui os valores padrão, ou passe outros no construtor.
// ==========================================
#define WEB_CANAL_PADRAO      1     // canal Wi-Fi (1-13)
#define WEB_MAX_CLIENTES      2     // acima disso, ninguem mais consegue nem CONECTAR na rede
#define WEB_PORTA_PADRAO      80

// De quanto em quanto tempo o módulo confere se o Access Point continua de pé
// (e tenta de novo, sozinho, se a subida da rede tinha falhado)
#define WEB_INTERVALO_VERIFICACAO_MS  5000

// 1 = enquanto houver alguém conectado no Wi-Fi do painel, o datalogger PAUSA a gravação
// no SD (e volta sozinho quando todos saírem). 0 = grava sempre.
// ATENÇÃO: um PC/celular/Node-RED conectado na rede conta como "alguém conectado".
#define WEB_PAUSAR_SD_COM_CLIENTE   1
#define WEB_INTERVALO_PAUSA_MS      250

// Quanto tempo uma página espera o cartão SD voltar (durante uma recuperação)
// antes de responder "indisponível"
#define WEB_ESPERA_SD_MS      3000

// ==========================================
// STATUS DO MÓDULO WEB
// ==========================================
enum StatusWeb_e : uint8_t {
    WEB_STATUS_DESLIGADO      = 0,  // AP e servidor parados (site "fora do ar")
    WEB_STATUS_INICIANDO      = 1,
    WEB_STATUS_NO_AR          = 2,  // AP ligado, servidor respondendo
    WEB_STATUS_FALHA_AP       = 3,  // WiFi.softAP() falhou (tenta de novo sozinho)
    WEB_STATUS_SD_INDISPONIVEL = 4  // mantido por compatibilidade (o AP não depende mais do SD)
};

// ==========================================
// CLASSE PRINCIPAL
// ==========================================
class ModuloWebServer {
  public:
    // Recebe o ModuloSDLogger por referência — este módulo NUNCA acessa o
    // SD/SPI por conta própria, só através de abrirArquivoWeb() /
    // lerArquivoWebSeguro() / fecharArquivoWeb() (a "ponte" que o
    // ModuloSDLogger já deixou pronta), respeitando o mutex do barramento.
    ModuloWebServer(ModuloSDLogger &sdLogger,
                     const char* ssid = nullptr,   // nullptr = usa info.nomeRedeWifi (lido na hora de subir a rede)
                     const char* senha = nullptr,  // nullptr = usa info.senhaRedeWifi (lido na hora de subir a rede)
                     uint8_t maxClientes = WEB_MAX_CLIENTES,
                     uint16_t porta = WEB_PORTA_PADRAO);

    // Cadastra as rotas do servidor. Chame uma vez no setup().
    // Não coloca a rede no ar sozinho — use colocarNoAr() pra isso.
    void iniciar();

    // Liga o Access Point do painel (rede própria, travada em WEB_MAX_CLIENTES
    // conexões) e começa a responder nas rotas. Chamar de novo com o site já
    // no ar não faz nada (idempotente).
    // O AP e o /api/dados sobem mesmo sem cartão SD; as páginas/arquivos do SD
    // respondem "indisponível" até o cartão voltar.
    void colocarNoAr();

    // Desliga o Access Point e para o servidor. Idempotente.
    void tirarDoAr();

    bool estaNoAr();
    uint8_t statusAtual();
    uint8_t clientesConectados();

    // Chame a cada volta do loop() (ou de uma task própria, se preferir).
    // Só processa requisições quando o site está no ar.
    void atualizar();

  private:
    WebServer _server;
    ModuloSDLogger &_sdLogger;

    const char* _ssid;
    const char* _senha;
    uint8_t _maxClientes;
    uint16_t _porta;

    volatile uint8_t _status;
    bool _rotasConfiguradas;
    unsigned long _ultimaVerificacao_ms;
    unsigned long _ultimaChecagemPausa_ms;

    static const size_t TAMANHO_CHUNK = 1024; // bytes por leitura/envio do arquivo
    static const size_t TAMANHO_JSON  = 4096; // buffer fixo do /api/dados

    char _bufferJson[TAMANHO_JSON];

    void _configurarRotas();
    void _tratarArquivoEstatico();
    void _tratarApiDados();
    void _tratarApiRegistros();

    void _enviarArquivoDoSD(String caminho, String tipoMime);
    String _tipoMimePara(String caminho);

    // Avisa o datalogger se há (ou não) alguém conectado no Wi-Fi
    void _atualizarPausaDoLogger(bool forcarComCliente = false);

    // Espera (até esperaMs) o cartão estar legível. Devolve false se não voltou a tempo.
    bool _aguardarSD(uint16_t esperaMs);

    // Concatena com segurança no _bufferJson, sem nunca estourar o buffer.
    void _jsonAppend(size_t &pos, const char* formato, ...);
};
