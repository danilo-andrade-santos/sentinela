#include "ModuloWebServer.h"
#include <WiFi.h>
#include <stdarg.h>
#include <esp_wifi.h>
#include "info.h"

ModuloWebServer::ModuloWebServer(ModuloSDLogger &sdLogger, const char* ssid,
                                  const char* senha, uint8_t maxClientes, uint16_t porta)
    : _server(porta), _sdLogger(sdLogger) {
    _ssid = ssid;
    _senha = senha;
    _maxClientes = maxClientes;
    _porta = porta;
    _status = WEB_STATUS_DESLIGADO;
    _rotasConfiguradas = false;
    _ultimaVerificacao_ms = 0;
    _ultimaChecagemPausa_ms = 0;
    _bufferJson[0] = '\0';
}

void ModuloWebServer::iniciar() {
    if (_rotasConfiguradas) return;
    _configurarRotas();
    _rotasConfiguradas = true;
    Serial.println("Modulo Web pronto (fora do ar). Chame colocarNoAr() para publicar o site.");
}

void ModuloWebServer::colocarNoAr() {
    if (_status == WEB_STATUS_NO_AR) return; // idempotente

    if (!_rotasConfiguradas) iniciar();

    // O Access Point e o /api/dados NÃO dependem do cartão SD: se o cartão cair,
    // a rede continua no ar e as páginas voltam sozinhas quando ele for religado.
    if (!_sdLogger.sdDisponivel()) {
        Serial.println("Aviso: cartao SD indisponivel agora. Rede e /api/dados sobem mesmo assim.");
    }

    _status = WEB_STATUS_INICIANDO;

    // Lê nome e senha do info NESTE momento (e não no construtor), assim qualquer
    // alteração feita no .ino antes de colocarNoAr() é respeitada.
    // Se algum valor foi passado no construtor, ele tem prioridade.
    const char* ssidUsar  = (_ssid  != nullptr) ? _ssid  : (const char*)info.nomeRedeWifi;
    const char* senhaUsar = (_senha != nullptr) ? _senha : (const char*)info.senhaRedeWifi;
    size_t tamSenha = strlen(senhaUsar);

#if WEB_SSID_COM_SUFIXO_DA_SENHA
    // Sufixo de 2 dígitos hexadecimais derivado da senha (muda quando a senha muda)
    char ssidComSufixo[40];
    uint8_t hashSenha = 0;
    for (size_t i = 0; i < tamSenha; i++) hashSenha = (uint8_t)(hashSenha * 31 + (uint8_t)senhaUsar[i]);
    snprintf(ssidComSufixo, sizeof(ssidComSufixo), "%.28s-%02X", ssidUsar, hashSenha);
    ssidUsar = ssidComSufixo;
#endif

    // Não deixa o ESP32 reaproveitar rede/senha antigas guardadas na flash (NVS)
    WiFi.persistent(false);

    WiFi.mode(WIFI_AP);
    // max_connection = _maxClientes trava a entrada de uma 3a pessoa direto
    // no radio Wi-Fi: quem passar do limite nem consegue ver/conectar na rede.
    // (senha vazia = rede aberta; senão precisa ter de 8 a 63 caracteres)
    bool ok = WiFi.softAP(ssidUsar, (tamSenha == 0) ? nullptr : senhaUsar,
                          WEB_CANAL_PADRAO, false, _maxClientes);

    if (!ok) {
        Serial.println("Falha ao criar o Access Point do painel. Tentando de novo em instantes.");
        info.statusWIFI = 0;
        _ultimaVerificacao_ms = millis();
        _status = WEB_STATUS_FALHA_AP;   // atualizar() tenta de novo sozinho
        return;
    }

    WiFi.setSleep(false);   // sem economia de energia: o AP responde mais estável

    // DIAGNÓSTICO: mostra o que o ESP32 está REALMENTE usando no AP, para comparar
    // com o que foi pedido (info.senhaRedeWifi). Pode apagar depois de resolvido.
    wifi_config_t cfgAtual;
    if (esp_wifi_get_config(WIFI_IF_AP, &cfgAtual) == ESP_OK) {
        WiFi.softAP((const char*)cfgAtual.ap.ssid, (const char*)cfgAtual.ap.password);
    }

    _server.begin();
    _status = WEB_STATUS_NO_AR;
    _ultimaVerificacao_ms = millis();

    Serial.print("Site no ar! Rede: ");
    Serial.print(ssidUsar);
    Serial.print(" | Acesse: http://");
    strlcpy(info.ipRedeWifi, WiFi.softAPIP().toString().c_str(), sizeof(info.ipRedeWifi));
    Serial.println(info.ipRedeWifi);
    info.statusWIFI = 1;
}

void ModuloWebServer::tirarDoAr() {
    if (_status == WEB_STATUS_DESLIGADO) return; // idempotente

    _server.stop();
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
    _status = WEB_STATUS_DESLIGADO;
    info.statusWIFI = 0;
    _atualizarPausaDoLogger();   // rede desligada = ninguém conectado: libera o datalogger

    Serial.println("Site tirado do ar.");
}

bool ModuloWebServer::estaNoAr() {
    return (_status == WEB_STATUS_NO_AR);
}

uint8_t ModuloWebServer::statusAtual() {
    return _status;
}

uint8_t ModuloWebServer::clientesConectados() {
    if (!estaNoAr()) return 0;
    return WiFi.softAPgetStationNum();
}

void ModuloWebServer::atualizar() {
    unsigned long agora = millis();

    if (_status == WEB_STATUS_NO_AR) {
        _server.handleClient();

        // Pausa/retoma a gravação no SD conforme haja alguém conectado
        if (agora - _ultimaChecagemPausa_ms >= WEB_INTERVALO_PAUSA_MS) {
            _ultimaChecagemPausa_ms = agora;
            _atualizarPausaDoLogger();
        }

        // De tempos em tempos confere se o Access Point continua ligado
        if (agora - _ultimaVerificacao_ms >= WEB_INTERVALO_VERIFICACAO_MS) {
            _ultimaVerificacao_ms = agora;
            if (((int)WiFi.getMode() & (int)WIFI_AP) == 0) {
                Serial.println("[WEB] Access Point caiu: religando a rede.");
                tirarDoAr();
                colocarNoAr();
            }
        }
    } else if (_status == WEB_STATUS_FALHA_AP || _status == WEB_STATUS_SD_INDISPONIVEL) {
        // A subida da rede falhou: tenta de novo a cada intervalo, sem ninguém pedir
        if (agora - _ultimaVerificacao_ms >= WEB_INTERVALO_VERIFICACAO_MS) {
            _ultimaVerificacao_ms = agora;
            colocarNoAr();
        }
    }
}

// ==========================================
// ROTAS
// ==========================================
void ModuloWebServer::_configurarRotas() {
    _server.on("/api/dados", HTTP_GET, [this]() { _tratarApiDados(); });
    _server.on("/api/registros", HTTP_GET, [this]() { _tratarApiRegistros(); });

    // Qualquer outro caminho (/, /index.html, /style.css, /images/foto.webp,
    // /docs/tcc_completo.pdf...) cai aqui e é servido direto do SD. Assim,
    // adicionar um arquivo novo no cartao nao exige mudar este código.
    _server.onNotFound([this]() { _tratarArquivoEstatico(); });
}

// Lista os .csv gravados pelo datalogger (para a página Documentação)
void ModuloWebServer::_tratarApiRegistros() {
    _server.sendHeader("Cache-Control", "no-store");

    _atualizarPausaDoLogger(true);   // uma requisição chegando = tem cliente: pausa a gravação já
    _aguardarSD(WEB_ESPERA_SD_MS);   // se o cartão estiver sendo religado, espera um pouco
    String lista = _sdLogger.listarRegistrosJson();
    if (lista.length() == 0) {
        // Não deu para ler a pasta agora (SD ocupado ou indisponível): avisa em vez de
        // responder "lista vazia", que o site entenderia como "nenhum registro".
        Serial.println("[WEB] /api/registros: SD ocupado ou indisponivel");
        _server.sendHeader("Retry-After", "3");
        _server.send(503, "text/plain", "SD ocupado");
        return;
    }
    _server.send(200, "application/json", lista);
}

void ModuloWebServer::_tratarArquivoEstatico() {
    String caminho = _server.uri();
    if (caminho == "/") caminho = "/index.html";
    _enviarArquivoDoSD(caminho, _tipoMimePara(caminho));
}

void ModuloWebServer::_atualizarPausaDoLogger(bool forcarComCliente) {
#if WEB_PAUSAR_SD_COM_CLIENTE
    bool temCliente = forcarComCliente ||
                      ((_status == WEB_STATUS_NO_AR) && (WiFi.softAPgetStationNum() > 0));
    _sdLogger.pausarPorCliente(temCliente);
#else
    (void)forcarComCliente;
#endif
}

bool ModuloWebServer::_aguardarSD(uint16_t esperaMs) {
    unsigned long inicio = millis();
    while (!_sdLogger.sdDisponivel()) {
        if (millis() - inicio >= esperaMs) return false;
        delay(50);
    }
    return true;
}

void ModuloWebServer::_enviarArquivoDoSD(String caminho, String tipoMime) {
    // Uma requisição chegando significa que há cliente: pausa a gravação ANTES de tocar no SD,
    // sem esperar a próxima checagem periódica.
    _atualizarPausaDoLogger(true);

    // Durante uma recuperação do cartão (1 a 3 s normalmente) a página espera
    // em vez de já responder erro.
    if (!_aguardarSD(WEB_ESPERA_SD_MS)) {
        _server.sendHeader("Retry-After", "3");
        _server.send(503, "text/plain", "Cartao SD indisponivel no momento.");
        return;
    }

    // Só os CSVs da pasta /Registro podem cair aqui, e só se a gravação não estiver pausada
    // (com um cliente conectado ela fica pausada, então normalmente isso nunca acontece).
    if (_sdLogger.ehArquivoAtivo(caminho)) {
        _server.sendHeader("Retry-After", "2");
        _server.send(503, "text/plain", "Arquivo em gravacao agora. Tente novamente em instantes.");
        return;
    }

    File arquivo = _sdLogger.abrirArquivoWeb(caminho);
    if (!arquivo) {
        if (!_sdLogger.sdDisponivel()) {
            _server.sendHeader("Retry-After", "3");
            _server.send(503, "text/plain", "Cartao SD indisponivel no momento.");
        } else {
            _server.send(404, "text/plain", "Arquivo nao encontrado: " + caminho);
        }
        return;
    }

    // ATENCAO - MODO DESENVOLVIMENTO: cache desligado de proposito.
    // Enquanto voce ainda estiver editando o site (trocando script.js/style.css
    // com frequencia), um Cache-Control longo faz o navegador continuar usando
    // uma copia antiga por ate 24h mesmo depois de voce substituir o arquivo
    // no cartao SD - foi exatamente isso que causou a confusao de "o SD esta
    // certo mas o site mostra o antigo". Quando o site estiver pronto e voce
    // parar de editar os arquivos com frequencia, troque a linha abaixo de
    // volta para:
    //   _server.sendHeader("Cache-Control", "max-age=86400");
    // pra economizar leituras do SD no celular dos usuarios finais.
    if (tipoMime == "text/css" || tipoMime == "application/javascript") {
        _server.sendHeader("Cache-Control", "no-store");
    }

    // Declara explicitamente UTF-8 pra evitar acentos corrompidos (mojibake)
    // nos arquivos de texto, independente de como o navegador tentaria adivinhar.
    String tipoMimeComCharset = tipoMime;
    if (tipoMime == "text/html" || tipoMime == "text/css" ||
        tipoMime == "application/javascript" || tipoMime == "text/plain" ||
        tipoMime == "text/csv" || tipoMime == "image/svg+xml") {
        tipoMimeComCharset += "; charset=utf-8";
    }

    // Arquivos .zip e .csv sempre são baixados (nunca abertos na tela do navegador)
    if (tipoMime == "application/zip" || tipoMime == "text/csv") {
        String nome = caminho.substring(caminho.lastIndexOf('/') + 1);
        _server.sendHeader("Content-Disposition", "attachment; filename=\"" + nome + "\"");
    }

    size_t total = arquivo.size();
    _server.setContentLength(total);
    _server.send(200, tipoMimeComCharset, "");

    uint8_t buffer[TAMANHO_CHUNK];
    size_t enviados = 0;
    uint8_t leiturasVazias = 0;
    while (enviados < total) {
        if (!_server.client().connected()) {   // o navegador desistiu: para de enviar
            Serial.println("[WEB] cliente desistiu do download");
            break;
        }
        size_t lidos = _sdLogger.lerArquivoWebSeguro(arquivo, buffer, TAMANHO_CHUNK);
        if (lidos == 0) {
            // Pode ser só o barramento ocupado por um instante: tenta mais algumas vezes
            if (++leiturasVazias >= 5) break;   // falha real de leitura (ou cartão religado): desiste
            delay(20);
            continue;
        }
        leiturasVazias = 0;
        _server.sendContent((const char*)buffer, lidos);
        enviados += lidos;
        delay(1);   // cede a CPU: sem isso o watchdog do Core 0 reinicia o ESP em downloads longos
    }

    if (enviados < total) {
        Serial.printf("[WEB] %s INCOMPLETO: %u de %u bytes\n",
                      caminho.c_str(), (unsigned)enviados, (unsigned)total);
        // Fecha a conexão para o navegador perceber que o arquivo veio incompleto
        // (em vez de ficar esperando bytes que nunca vão chegar)
        _server.client().stop();
    }

    _sdLogger.fecharArquivoWeb(arquivo);
}

String ModuloWebServer::_tipoMimePara(String caminho) {
    if (caminho.endsWith(".html")) return "text/html";
    if (caminho.endsWith(".css"))  return "text/css";
    if (caminho.endsWith(".js"))   return "application/javascript";
    if (caminho.endsWith(".webp")) return "image/webp";
    if (caminho.endsWith(".jpg") || caminho.endsWith(".jpeg")) return "image/jpeg";
    if (caminho.endsWith(".png"))  return "image/png";
    if (caminho.endsWith(".svg"))  return "image/svg+xml";
    if (caminho.endsWith(".pdf"))  return "application/pdf";
    if (caminho.endsWith(".zip"))  return "application/zip";
    if (caminho.endsWith(".csv"))  return "text/csv";
    if (caminho.endsWith(".ico"))  return "image/x-icon";
    return "text/plain";
}

// ==========================================
// /api/dados — monta o JSON direto a partir do objeto "info" (configTorno)
// ==========================================
void ModuloWebServer::_jsonAppend(size_t &pos, const char* formato, ...) {
    if (pos >= TAMANHO_JSON) return;
    va_list args;
    va_start(args, formato);
    int escritos = vsnprintf(_bufferJson + pos, TAMANHO_JSON - pos, formato, args);
    va_end(args);
    if (escritos > 0) {
        pos += (size_t)escritos;
        if (pos > TAMANHO_JSON) pos = TAMANHO_JSON - 1; // nunca deixa "pos" passar do buffer
    }
}

// Número seguro para JSON: um sensor que devolve NaN/infinito viraria "nan" no
// texto e o JSON inteiro ficaria inválido (o supervisório pararia de atualizar).
static inline float seguro(float v) { return isfinite(v) ? v : 0.0f; }

void ModuloWebServer::_tratarApiDados() {
    size_t pos = 0;
    _bufferJson[0] = '\0';

    // Cópia dos textos do RTC para vetores locais (o loop() os reescreve o tempo todo)
    char dataRTC[16], horaRTC[16], diaRTC[24];
    strlcpy(dataRTC, info.dataFormatada_RTC.c_str(), sizeof(dataRTC));
    strlcpy(horaRTC, info.horaFormatada_RTC.c_str(), sizeof(horaRTC));
    strlcpy(diaRTC,  info.diaDaSemana_RTC.c_str(),   sizeof(diaRTC));

    _jsonAppend(pos, "{");

    // --- Relógio (RTC): usado no topo do supervisório ---
    _jsonAppend(pos,
        "\"dataFormatada_RTC\":\"%s\",\"horaFormatada_RTC\":\"%s\",\"diaDaSemana_RTC\":\"%s\",",
        dataRTC, horaRTC, diaRTC);

    // --- Temperaturas ---
    _jsonAppend(pos,
        "\"temperaturaInterna_RTC\":%.1f,\"temperaturaESP32S3\":%.1f,"
        "\"variavelTemperatura_DHT11\":%.1f,\"temperatura_Termopar\":%.1f,",
        seguro(info.temperaturaInterna_RTC), seguro(info.temperaturaESP32S3),
        seguro(info.variavelTemperatura_DHT11), seguro(info.temperatura_Termopar));

    // --- ESP32-S3 ---
    _jsonAppend(pos, "\"frequenciaESP32S3\":%lu,",
        (unsigned long)info.frequenciaESP32S3);

    // --- ADXL345 do torno ---
    _jsonAppend(pos,
        "\"picoAcel_ADXL_Torno\":%.3f,\"rmsAcel_ADXL_Torno\":%.3f,\"rmsVel_ADXL_Torno\":%.3f,",
        seguro(info.picoAcel_ADXL_Torno), seguro(info.rmsAcel_ADXL_Torno), seguro(info.rmsVel_ADXL_Torno));

    // --- Ambiente do painel, rotação, fumaça e distância ---
    _jsonAppend(pos,
        "\"variavelUmidade_DHT11\":%.1f,\"variavelRPM_SensorHALL\":%d,"
        "\"ppmFumaca_FC22\":%.1f,\"distancia_mm_VL53L0X\":%u,",
        seguro(info.variavelUmidade_DHT11), (int)info.variavelRPM_SensorHALL,
        seguro(info.ppmFumaca_FC22), (unsigned)info.distancia_mm_VL53L0X);

    // --- PZEM-004T ---
    _jsonAppend(pos,
        "\"tensao_PZEM004T\":%.1f,\"corrente_PZEM004T\":%.2f,\"potencia_PZEM004T\":%.1f,"
        "\"consumo_PZEM004T\":%.2f,\"frequencia_PZEM004T\":%.2f,\"fp_PZEM004T\":%.2f,",
        seguro(info.tensao_PZEM004T), seguro(info.corrente_PZEM004T), seguro(info.potencia_PZEM004T),
        seguro(info.consumo_PZEM004T), seguro(info.frequencia_PZEM004T), seguro(info.fp_PZEM004T));

    // --- Cartão SD (para acompanhar a saúde do datalogger pelo supervisório / Node-RED) ---
    _jsonAppend(pos,
        "\"statusEspecificoSD\":%u,\"tamanhoSD\":%d,\"espacoLivreSD\":%d,",
        (unsigned)info.statusEspecificoSD, (int)info.tamanhoSD, (int)info.espacoLivreSD);

    // --- INA219 ---
    _jsonAppend(pos,
        "\"vTensaoCarga_INA219\":%.2f,\"vCorrente_INA219\":%.2f,\"vPotencia_INA219\":%.2f",
        seguro(info.vTensaoCarga_INA219), seguro(info.vCorrente_INA219), seguro(info.vPotencia_INA219));

    _jsonAppend(pos, "}");

    _server.sendHeader("Cache-Control", "no-store");
    _server.send(200, "application/json", _bufferJson);
}

// ---------------------------------------------------------------------
// Observação: os campos "meusSensores[10]" (SensorLed) e
// "estadoInterruptores[8]" da struct configTorno estão comentados no
// info.h que você me passou. Quando forem ativados lá, é só adicionar
// mais um bloco _jsonAppend(...) aqui seguindo o mesmo padrão.
// -----------------------------------------------------------------------------------------------------------------
