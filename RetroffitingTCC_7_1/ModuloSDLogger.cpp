#include "ModuloSDLogger.h"
#include "info.h"
#include <errno.h>
#include "esp_heap_caps.h"
#include <dirent.h>
#include <sys/stat.h>

// Pasta que precisa existir no SD para o ESP32-S3 confiar no cartão
#define PASTA_CONFIANCA "/trust"

// Pasta onde ficam os registros (um ou mais arquivos CSV por sessão)
#define PASTA_REGISTRO  "/Registro"

// Mude para 1 para ver no Serial quanto tempo cada gravação no SD leva
#define DEBUG_SD 0

// SPI dedicado ao cartão SD (só o SD usa estes pinos)
#define SD_SCK   39
#define SD_MOSI  40
#define SD_MISO  41

// Frequência normal e frequência "de emergência" (mais lenta = mais tolerante a fio comprido/ruído)
#define SD_FREQ_NORMAL_HZ  4000000UL
#define SD_FREQ_LENTA_HZ   1000000UL

static SPIClass spiSD(HSPI);

static int sdTotalMB = 0;   // calculado uma vez no iniciar()
static int sdLivreMB = 0;   // estimativa, atualizada a cada gravação

// Tamanho máximo de uma linha do CSV (a linha real tem ~350 caracteres)
#define TAMANHO_LINHA_CSV 768

// Esperas entre tentativas de religar o cartão (a última se repete para sempre)
static const uint16_t ESPERA_RECUPERACAO_MS[] = {500, 1000, 2000, 5000, 10000};

// Cabeçalho do CSV — a ordem TEM que ser a mesma de formatarLinha()
static const char CABECALHO_CSV[] =
    "Serie,"
    "TimestampMilissegundos,"
    "DataRTC,"
    "HoraRTC,"
    "DiaDaSemanaRTC,"
    "TemperaturaInternaRTC,"
    "TemperaturaESP32S3,"
    "FrequenciaESP32S3,"
    "EstadoContator1,"
    "EstadoContator2,"
    "EstadoContator3,"
    "EstadoContator4,"
    "AcelerometroTornoEixoX,"
    "AcelerometroTornoEixoY,"
    "AcelerometroTornoEixoZ,"
    "AcelerometroTornoPicoDeAceleracao,"
    "AcelerometroTornoAceleracaoRMS,"
    "AcelerometroTornoVelocidadeRMS,"
    "TemperaturaPainelDHT11,"
    "UmidadePainelDHT11,"
    "RotacoesPorMinutoSensorHALL,"
    "ConcentracaoFumacaPPM_FC22,"
    "DistanciaSegurancaMilimetrosVL53L0X,"
    "TemperaturaTornoTermopar,"
    "TensaoPZEM004T,"
    "CorrentePZEM004T,"
    "PotenciaPZEM004T,"
    "ConsumoPZEM004T,"
    "FrequenciaRedePZEM004T,"
    "FatorDePotenciaPZEM004T,"
    "PainelAberto,"
    "TensaoBarramentoINA219,"
    "TensaoShuntINA219,"
    "TensaoCargaINA219,"
    "CorrenteINA219,"
    "PotenciaINA219";

// Copia um texto (ex.: String do RTC) para um vetor de char, sempre terminando em '\0'
static void copiarTexto(char *destino, size_t tamanhoDestino, const char *origem) {
    strncpy(destino, origem, tamanhoDestino - 1);
    destino[tamanhoDestino - 1] = '\0';
}

// Converte um Registro em uma linha de CSV. Devolve o nº de caracteres escritos.
static int formatarLinha(const Registro &r, char *destino, size_t tamanho) {
    return snprintf(destino, tamanho,
        "%lu,%lu,%s,%s,%s,%.1f,%.1f,%lu,"
        "%d,%d,%d,%d,"
        "%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,"
        "%.1f,%.1f,"
        "%d,%.1f,%u,"
        "%.1f,"
        "%.1f,%.2f,%.1f,%.2f,%.2f,%.2f,"
        "%d,"
        "%.2f,%.3f,%.2f,%.2f,%.2f\n",
        (unsigned long)r.serie, r.timestampMilissegundos,
        r.dataRTC, r.horaRTC, r.diaDaSemanaRTC,
        r.temperaturaInternaRTC, r.temperaturaESP32S3, (unsigned long)r.frequenciaESP32S3,
        r.estadoContator[0] ? 1 : 0, r.estadoContator[1] ? 1 : 0,
        r.estadoContator[2] ? 1 : 0, r.estadoContator[3] ? 1 : 0,
        r.acelerometroTornoEixoX, r.acelerometroTornoEixoY, r.acelerometroTornoEixoZ,
        r.acelerometroTornoPicoDeAceleracao, r.acelerometroTornoAceleracaoRMS,
        r.acelerometroTornoVelocidadeRMS,
        r.temperaturaPainelDHT11, r.umidadePainelDHT11,
        r.rotacoesPorMinutoSensorHALL, r.concentracaoFumacaPPM_FC22,
        (unsigned)r.distanciaSegurancaMilimetrosVL53L0X,
        r.temperaturaTornoTermopar,
        r.tensaoPZEM004T, r.correntePZEM004T, r.potenciaPZEM004T,
        r.consumoPZEM004T, r.frequenciaRedePZEM004T, r.fatorDePotenciaPZEM004T,
        r.painelAberto ? 1 : 0,
        r.tensaoBarramentoINA219, r.tensaoShuntINA219, r.tensaoCargaINA219,
        r.correnteINA219, r.potenciaINA219);
}

// Copia os valores atuais do "info" para um Registro
static void preencherRegistro(Registro &r, uint32_t serie, unsigned long tempoAtual) {
    // --- Identificação ---
    r.serie                  = serie;
    r.timestampMilissegundos = tempoAtual;

    // --- Relógio (RTC) ---
    copiarTexto(r.dataRTC,        sizeof(r.dataRTC),        info.dataFormatada_RTC.c_str());
    copiarTexto(r.horaRTC,        sizeof(r.horaRTC),        info.horaFormatada_RTC.c_str());
    copiarTexto(r.diaDaSemanaRTC, sizeof(r.diaDaSemanaRTC), info.diaDaSemana_RTC.c_str());
    r.temperaturaInternaRTC = info.temperaturaInterna_RTC;

    // --- ESP32-S3 ---
    r.temperaturaESP32S3 = info.temperaturaESP32S3;
    r.frequenciaESP32S3  = info.frequenciaESP32S3;

    // --- Contatores ---
    for (int c = 0; c < 4; c++) {
        r.estadoContator[c] = info.estadoContatores[c];
    }

    // --- Acelerômetro do torno ---
    r.acelerometroTornoEixoX              = info.variavelX_ADXL_Torno;
    r.acelerometroTornoEixoY              = info.variavelY_ADXL_Torno;
    r.acelerometroTornoEixoZ              = info.variavelZ_ADXL_Torno;
    r.acelerometroTornoPicoDeAceleracao   = info.picoAcel_ADXL_Torno;
    r.acelerometroTornoAceleracaoRMS      = info.rmsAcel_ADXL_Torno;
    r.acelerometroTornoVelocidadeRMS      = info.rmsVel_ADXL_Torno;

    // --- Painel (DHT11) ---
    r.temperaturaPainelDHT11 = info.variavelTemperatura_DHT11;
    r.umidadePainelDHT11     = info.variavelUmidade_DHT11;

    // --- Rotação, fumaça e distância ---
    r.rotacoesPorMinutoSensorHALL          = info.variavelRPM_SensorHALL;
    r.concentracaoFumacaPPM_FC22           = info.ppmFumaca_FC22;
    r.distanciaSegurancaMilimetrosVL53L0X  = info.distancia_mm_VL53L0X;

    // --- Termopar ---
    r.temperaturaTornoTermopar = info.temperatura_Termopar;

    // --- PZEM-004T ---
    r.tensaoPZEM004T          = info.tensao_PZEM004T;
    r.correntePZEM004T        = info.corrente_PZEM004T;
    r.potenciaPZEM004T        = info.potencia_PZEM004T;
    r.consumoPZEM004T         = info.consumo_PZEM004T;
    r.frequenciaRedePZEM004T  = info.frequencia_PZEM004T;
    r.fatorDePotenciaPZEM004T = info.fp_PZEM004T;

    // --- Painel ---
    r.painelAberto = info.distancia_mm_VL53L0X > 80 ? 1 : 0;

    // --- INA219 ---
    r.tensaoBarramentoINA219 = info.vTensaoBarramento_INA219;
    r.tensaoShuntINA219      = info.vTensaoShunt_INA219;
    r.tensaoCargaINA219      = info.vTensaoCarga_INA219;
    r.correnteINA219         = info.vCorrente_INA219;
    r.potenciaINA219         = info.vPotencia_INA219;
}
// serial
// ==========================================
// CONSTRUTOR / INICIALIZAÇÃO
// ==========================================
ModuloSDLogger::ModuloSDLogger(uint8_t pinoCS) {
    _pinoCS = pinoCS;
    _status = SD_STATUS_DESCONECTADO;
    _montado = false;
    _sessaoIniciada = false;
    _pausadoPorCliente = false;
    _caminhoAtivo[0] = '\0';
    _mutexSPI = NULL;

    _tempoAnteriorAmostra = 0;

    _sessaoAtual = 0;
    _parteAtual = 1;
    _serie = 1;
    _bytesArquivoAtual = 0;
    _livreBytes = 0;

    _buffer = NULL;
    _capacidade = 0;
    _cabeca = 0;
    _cauda = 0;
    _contagem = 0;

    _proximaTentativaMs = 0;
    _tentativasRecuperacao = 0;
    _geracao = 0;
    _geracaoWeb = 0;

    _totalFalhas = 0;
    _amostrasPerdidas = 0;
    _linhasInvalidas = 0;
}

bool ModuloSDLogger::alocarBuffer() {
    if (_buffer != NULL) return true;

    if (psramFound()) {
        _buffer = (Registro*)heap_caps_malloc(sizeof(Registro) * CAPACIDADE_BUFFER_PSRAM,
                                              MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (_buffer != NULL) _capacidade = CAPACIDADE_BUFFER_PSRAM;
    }
    if (_buffer == NULL) {
        _buffer = (Registro*)heap_caps_malloc(sizeof(Registro) * CAPACIDADE_BUFFER_DRAM,
                                              MALLOC_CAP_8BIT);
        if (_buffer != NULL) _capacidade = CAPACIDADE_BUFFER_DRAM;
    }
    if (_buffer == NULL) return false;

    memset(_buffer, 0, sizeof(Registro) * _capacidade);
    Serial.printf("[SD] buffer circular: %u amostras (%s)\n",
                  (unsigned)_capacidade, (_capacidade == CAPACIDADE_BUFFER_PSRAM) ? "PSRAM" : "RAM");
    return true;
}

void ModuloSDLogger::iniciar() {
    _mutexSPI = xSemaphoreCreateMutex();

    if (_mutexSPI == NULL) {
        Serial.println("Erro critico: Falha ao criar Mutex SPI.");
        return;
    }

    if (!alocarBuffer()) {
        Serial.println("Erro critico: sem memoria para o buffer do SD.");
        _status = SD_STATUS_CORROMPIDO;
        return;
    }

    if (!travarBarramento(pdMS_TO_TICKS(1000))) {
        Serial.println("Erro critico: nao foi possivel travar o SPI do SD no boot.");
        _status = SD_STATUS_FALHA;
        agendarTentativa();
        return;
    }

    uint8_t res = montarEValidar(SD_FREQ_NORMAL_HZ);

    if (res == SD_STATUS_AUSENTE) {
        Serial.println("Falha ao montar Cartao SD. Vou continuar tentando sozinho.");
        _status = SD_STATUS_AUSENTE;
        agendarTentativa();
    } else if (res == SD_STATUS_INVALIDO) {
        Serial.println("Pasta de seguranca ausente. SD nao confiavel.");
        _status = SD_STATUS_INVALIDO;
        agendarTentativa();
    } else {
        carregarSessao();
        if (prepararArquivo(false)) {
            Serial.println("Cartao SD montado com sucesso.");
            // Calculado UMA vez aqui no setup: dentro da task do core 0 essa conta
            // pode demorar e derrubar o watchdog.
            calcularEspaco();
            Serial.printf("[SD] total=%d MB livre=%d MB\n", sdTotalMB, sdLivreMB);
            _sessaoIniciada = true;
            _montado = true;
            _status = SD_STATUS_OPERANTE;
        } else {
            Serial.println("Falha ao preparar pasta/arquivo no SD.");
            _status = SD_STATUS_CORROMPIDO;
            agendarTentativa();
        }
    }
    liberarBarramento();
}

bool ModuloSDLogger::estaOperante() {
    return (_status == SD_STATUS_OPERANTE);
}

bool ModuloSDLogger::sdDisponivel() {
    return _montado && (_status == SD_STATUS_OPERANTE || _status == SD_STATUS_CHEIO);
}

// ==========================================
// MONTAGEM / ARQUIVOS  (chamar sempre com o barramento travado)
// ==========================================

// Desmonta qualquer estado anterior e monta o cartão do zero.
// Devolve: OPERANTE (montou e é confiável), AUSENTE (não montou) ou INVALIDO (sem /trust).
uint8_t ModuloSDLogger::montarEValidar(uint32_t frequenciaHz) {
    _montado = false;

    SD.end();
    spiSD.end();
    spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, _pinoCS);

    // 8 arquivos abertos ao mesmo tempo (logger + site) em vez dos 5 padrão
    if (!SD.begin(_pinoCS, spiSD, frequenciaHz, "/sd", 8)) {
        SD.end();
        return SD_STATUS_AUSENTE;
    }
    if (!SD.exists(PASTA_CONFIANCA)) {
        return SD_STATUS_INVALIDO;
    }

    _geracao++;   // invalida qualquer arquivo que o site tenha deixado aberto antes
    return SD_STATUS_OPERANTE;
}

void ModuloSDLogger::carregarSessao() {
    _preferencias.begin("TornoLogs", false);
    _sessaoAtual = _preferencias.getUInt("sessao", 0) + 1;
    if (_sessaoAtual > 9999) _sessaoAtual = 1;
    _preferencias.putUInt("sessao", _sessaoAtual);
    _preferencias.end();

    Serial.printf("Sessao atual de usinagem: %04d\n", _sessaoAtual);
}

// Só roda no boot: SD.usedBytes() varre a tabela FAT e pode demorar vários segundos.
void ModuloSDLogger::calcularEspaco() {
    uint64_t totalB = SD.totalBytes();
    uint64_t usadoB = SD.usedBytes();
    if (usadoB > totalB) usadoB = totalB;

    sdTotalMB  = (int)(totalB / (1024ULL * 1024ULL));
    _livreBytes = totalB - usadoB;
    sdLivreMB  = (int)(_livreBytes / (1024ULL * 1024ULL));
}

// Monta o nome da parte atual. A parte 1 mantém o nome antigo (Registro_0001.csv);
// as seguintes viram Registro_0001_p02.csv, Registro_0001_p03.csv...
void ModuloSDLogger::nomearArquivo() {
    char caminho[48];
    if (_parteAtual <= 1) {
        snprintf(caminho, sizeof(caminho), PASTA_REGISTRO "/Registro_%04u.csv",
                 (unsigned)_sessaoAtual);
    } else {
        snprintf(caminho, sizeof(caminho), PASTA_REGISTRO "/Registro_%04u_p%02u.csv",
                 (unsigned)_sessaoAtual, (unsigned)_parteAtual);
    }
    _arqRegistro = String(caminho);
    strlcpy(_caminhoAtivo, caminho, sizeof(_caminhoAtivo));
}

// novaParte = false: arquivo base da sessão (boot).
// novaParte = true : abre a próxima parte livre (rotação por tamanho ou depois de uma falha,
//                    assim uma linha cortada pela falha nunca fica no meio do arquivo novo).
bool ModuloSDLogger::prepararArquivo(bool novaParte) {
    if (!SD.exists(PASTA_REGISTRO)) {
        if (!SD.mkdir(PASTA_REGISTRO)) return false;
    }

    if (novaParte) {
        uint8_t tentativas = 0;
        do {
            if (_parteAtual < 250) _parteAtual++;
            nomearArquivo();
            tentativas++;
        } while (SD.exists(_arqRegistro) && tentativas < 250);
    } else {
        _parteAtual = 1;
        nomearArquivo();
    }

    File f = SD.open(_arqRegistro.c_str(), FILE_APPEND);
    if (!f) return false;

    _bytesArquivoAtual = (uint32_t)f.size();

    if (_bytesArquivoAtual == 0) {
        size_t esperado = strlen(CABECALHO_CSV) + 1;
        size_t escrito  = f.print(CABECALHO_CSV);
        escrito        += f.print('\n');
        if (escrito != esperado) {
            f.close();
            return false;
        }
        _bytesArquivoAtual = (uint32_t)escrito;
    }
    f.close();
    return true;
}

bool ModuloSDLogger::espacoSuficiente() {
    // usa a estimativa mantida em RAM; não toca no SD
    return (_livreBytes > ESPACO_MINIMO_BYTES);
}

// ==========================================
// STATUS PARA A IHM
// ==========================================
void ModuloSDLogger::atualizar(int &tamanhoSD, int &espacoLivreSD, uint8_t &statusEspecificoSD) {
    statusEspecificoSD = _status;
    info.statusMicroSD = (_status == SD_STATUS_OPERANTE) ? 1 : 0;

    // Mantém o ÚLTIMO valor conhecido: durante uma recuperação a tela não "zera" o cartão.
    tamanhoSD     = sdTotalMB;
    espacoLivreSD = (int)(_livreBytes / (1024ULL * 1024ULL));
}

// ==========================================
// COLETA DE AMOSTRAS
// ==========================================
void ModuloSDLogger::coletarAmostra() {
    // Cartão fora do ar? Tenta religar sozinho (a espera entre tentativas é controlada lá dentro)
    if (precisaRecuperar()) {
        tentarRecuperar();
    }

    // Alguém conectado no site: não coleta e não toca no cartão até todos saírem
    if (_pausadoPorCliente) return;

    // Só registra com o cartão OPERANTE ou em recuperação (FALHA): nesse caso as
    // amostras ficam guardadas no buffer circular e são gravadas quando ele voltar.
    if (_buffer == NULL) return;
    if (_status != SD_STATUS_OPERANTE && _status != SD_STATUS_FALHA) return;

    unsigned long tempoAtual = millis();
    if (tempoAtual - _tempoAnteriorAmostra < INTERVALO_AMOSTRA_MS) return;
    _tempoAnteriorAmostra = tempoAtual;

    uint32_t serie = _serie++;   // a série avança mesmo se a amostra for descartada: o buraco fica visível no CSV

    if (_contagem >= _capacidade) {
        _amostrasPerdidas++;     // buffer circular cheio (cartão fora do ar por muito tempo)
    } else {
        preencherRegistro(_buffer[_cabeca], serie, tempoAtual);
        _cabeca = (_cabeca + 1) % _capacidade;
        _contagem++;
    }

    // Amostras suficientes -> despeja no SD. Se o SPI estiver ocupado, os dados
    // continuam intactos no buffer e o despejo é tentado de novo na próxima amostra.
    if (_status == SD_STATUS_OPERANTE && _contagem >= TAMANHO_BUFFER) {
        despejarBuffer();
    }
}

// ==========================================
// GRAVAÇÃO
// ==========================================
void ModuloSDLogger::despejarBuffer() {
    if (_contagem == 0 || _status != SD_STATUS_OPERANTE || _pausadoPorCliente) return;

    // Se o barramento estiver ocupado (site/IHM usando), desiste por agora.
    if (!travarBarramento()) return;

#if DEBUG_SD
    unsigned long t0 = millis();
#endif

    if (!espacoSuficiente()) {
        _status = SD_STATUS_CHEIO;
        liberarBarramento();
        return;
    }

    uint16_t lote = (_contagem < LOTE_MAXIMO_LINHAS) ? _contagem : LOTE_MAXIMO_LINHAS;
    size_t gravados = 0;
    const char *erro = gravarLote(lote, gravados);

    if (erro == NULL) {
        // Só libera as amostras do buffer depois que a gravação foi completa
        _cauda = (_cauda + lote) % _capacidade;
        _contagem -= lote;

        _bytesArquivoAtual += (uint32_t)gravados;
        _livreBytes = (_livreBytes > gravados) ? (_livreBytes - gravados) : 0;
        sdLivreMB = (int)(_livreBytes / (1024ULL * 1024ULL));

        // Arquivo chegou no limite: começa uma nova parte
        if (_bytesArquivoAtual >= TAMANHO_MAX_ARQUIVO_BYTES) {
            if (!prepararArquivo(true)) erro = "criar nova parte do arquivo";
        }
    }

    if (erro != NULL) {
        // Falha NÃO é mais definitiva: as amostras seguem no buffer e o cartão é religado sozinho.
        // (Se a falha ocorreu no meio de um lote, até ~11 linhas podem aparecer duplicadas no
        // CSV; a coluna "Serie" permite identificá-las.)
        registrarFalha(erro);
    }

#if DEBUG_SD
    Serial.printf("[SD] despejo de %u linhas levou %lu ms\n", (unsigned)lote, millis() - t0);
#endif

    liberarBarramento();
}

// Formata e grava 'lote' amostras a partir da cauda do buffer.
// Devolve NULL se deu tudo certo, ou um texto com o motivo da falha.
const char* ModuloSDLogger::gravarLote(uint16_t lote, size_t &totalGravado) {
    totalGravado = 0;

    File f = SD.open(_arqRegistro.c_str(), FILE_APPEND);
    if (!f) return "abrir arquivo";

    const char *erro = NULL;
    size_t usado = 0;
    uint16_t idx = _cauda;

    for (uint16_t i = 0; i < lote; i++) {
        // Sem garantia de espaço para mais uma linha: grava o bloco e recomeça
        if (usado + TAMANHO_LINHA_CSV > sizeof(_chunk)) {
            if (f.write((const uint8_t*)_chunk, usado) != usado) { erro = "escrita no arquivo"; break; }
            totalGravado += usado;
            usado = 0;
        }

        int n = formatarLinha(_buffer[idx], _chunk + usado, TAMANHO_LINHA_CSV);
        if (n > 0 && n < TAMANHO_LINHA_CSV) {
            usado += (size_t)n;
        } else {
            _linhasInvalidas++;   // erro de formatação: descarta só esta linha, não derruba o SD
        }
        idx = (idx + 1) % _capacidade;
    }

    if (erro == NULL && usado > 0) {
        if (f.write((const uint8_t*)_chunk, usado) != usado) erro = "escrita no arquivo";
        else totalGravado += usado;
    }

    f.close();
    return erro;
}

// ==========================================
// FALHA E RECUPERAÇÃO AUTOMÁTICA
// ==========================================
void ModuloSDLogger::registrarFalha(const char *motivo) {
    _status = SD_STATUS_FALHA;
    _montado = false;
    _totalFalhas++;
    _tentativasRecuperacao = 0;
    agendarTentativa();

    // Esta linha é o "diagnóstico": mostra QUANDO e POR QUÊ o cartão falhou.
    Serial.printf("[SD] FALHA #%lu (%s) | errno=%d | arquivo=%s (%lu bytes) | pendentes=%u | "
                  "heap=%u maiorBloco=%u | pilhaLivre=%u | uptime=%lus\n",
                  (unsigned long)_totalFalhas, motivo, errno,
                  _arqRegistro.c_str(), (unsigned long)_bytesArquivoAtual,
                  (unsigned)_contagem,
                  (unsigned)ESP.getFreeHeap(),
                  (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT),
                  (unsigned)uxTaskGetStackHighWaterMark(NULL),
                  millis() / 1000UL);
}

void ModuloSDLogger::agendarTentativa() {
    const uint8_t n = sizeof(ESPERA_RECUPERACAO_MS) / sizeof(ESPERA_RECUPERACAO_MS[0]);
    uint8_t i = (_tentativasRecuperacao < n) ? _tentativasRecuperacao : (n - 1);
    _proximaTentativaMs = millis() + ESPERA_RECUPERACAO_MS[i];
}

bool ModuloSDLogger::precisaRecuperar() {
    if (_buffer == NULL) return false;
    if (_status == SD_STATUS_OPERANTE || _status == SD_STATUS_CHEIO ||
        _status == SD_STATUS_EMERGENCIA || _status == SD_STATUS_DESLIGADO) return false;
    return ((int32_t)(millis() - _proximaTentativaMs) >= 0);
}

void ModuloSDLogger::tentarRecuperar() {
    // Barramento ocupado? Fica para o próximo ciclo.
    if (!travarBarramento(pdMS_TO_TICKS(200))) return;

    // As duas primeiras tentativas usam a velocidade normal; depois cai para 1MHz,
    // que tolera melhor fio comprido, ruído e cartões lentos.
    uint32_t freq = (_tentativasRecuperacao >= 2) ? SD_FREQ_LENTA_HZ : SD_FREQ_NORMAL_HZ;
    _tentativasRecuperacao++;

    uint8_t res = montarEValidar(freq);
    bool ok = false;

    if (res == SD_STATUS_OPERANTE) {
        if (!_sessaoIniciada) {
            // Cartão que só apareceu agora (não estava no boot): abre a sessão.
            // SD.usedBytes() é lento demais para rodar aqui, então assume o cartão vazio
            // até o próximo boot recalcular o espaço de verdade.
            carregarSessao();
            ok = prepararArquivo(false);
            if (ok) {
                uint64_t totalB = SD.totalBytes();
                sdTotalMB   = (int)(totalB / (1024ULL * 1024ULL));
                _livreBytes = totalB;
                sdLivreMB   = sdTotalMB;
            }
        } else {
            ok = prepararArquivo(true);   // continua a sessão numa parte nova
        }
    }

    if (ok) {
        _sessaoIniciada = true;
        _montado = true;
        _status = SD_STATUS_OPERANTE;
        _tentativasRecuperacao = 0;
        Serial.printf("[SD] cartao RECUPERADO (%lu Hz) -> %s | pendentes=%u\n",
                      (unsigned long)freq, _arqRegistro.c_str(), (unsigned)_contagem);
    } else {
        _montado = false;
        // Se o cartão já funcionou nesta sessão, continua como "Falha" (e seguem guardando amostras)
        if (_sessaoIniciada)               _status = SD_STATUS_FALHA;
        else if (res == SD_STATUS_OPERANTE) _status = SD_STATUS_CORROMPIDO;
        else                               _status = res;
        agendarTentativa();
        Serial.printf("[SD] tentativa %u de religar o cartao falhou (%lu Hz)\n",
                      (unsigned)_tentativasRecuperacao, (unsigned long)freq);
    }

    liberarBarramento();
}

void ModuloSDLogger::fecharEmergencia() {
    if (travarBarramento(pdMS_TO_TICKS(20))) {
        _montado = false;
        _status = SD_STATUS_EMERGENCIA;
        SD.end();
        liberarBarramento();
    }
}

// ==========================================
// MUTEX DO BARRAMENTO
// ==========================================
bool ModuloSDLogger::travarBarramento(TickType_t tempoEspera) {
    if (_mutexSPI != NULL) {
        return (xSemaphoreTake(_mutexSPI, tempoEspera) == pdTRUE);
    }
    return false;
}

void ModuloSDLogger::liberarBarramento() {
    if (_mutexSPI != NULL) {
        xSemaphoreGive(_mutexSPI);
    }
}

// ==========================================
// PONTE PARA O SITE
// ==========================================
void ModuloSDLogger::pausarPorCliente(bool pausar) {
    if (_pausadoPorCliente == pausar) return;
    _pausadoPorCliente = pausar;
    Serial.println(pausar ? "[SD] cliente conectado: gravacao PAUSADA"
                          : "[SD] ninguem conectado: gravacao RETOMADA");
}

bool ModuloSDLogger::ehArquivoAtivo(const String &caminho) {
    // Com a gravação pausada o CSV está fechado: pode ser lido normalmente
    if (_pausadoPorCliente || _status != SD_STATUS_OPERANTE) return false;
    // Só os CSVs da pasta de registros podem ser o arquivo ativo (index.html, css... nunca)
    if (!caminho.startsWith(PASTA_REGISTRO "/")) return false;
    return caminho.equalsIgnoreCase(_caminhoAtivo);
}

File ModuloSDLogger::abrirArquivoWeb(String caminho) {
    File arquivoVazio;
    if (!sdDisponivel()) return arquivoVazio;
    if (!travarBarramento(pdMS_TO_TICKS(2000))) return arquivoVazio;

    File f;
    // Nunca abre para leitura o CSV que o logger está gravando: um arquivo aberto para
    // leitura impede o logger de abri-lo para gravar.
    bool ehAtivo = (_status == SD_STATUS_OPERANTE) && !_pausadoPorCliente &&
                   caminho.equalsIgnoreCase(_arqRegistro);
    if (!ehAtivo && _montado) {
        f = SD.open(caminho.c_str(), FILE_READ);
        _geracaoWeb = _geracao;
        if (f && f.isDirectory()) {
            f.close();
            f = arquivoVazio;
        }
    }
    liberarBarramento();
    return f;
}

void ModuloSDLogger::fecharArquivoWeb(File &arquivo) {
    if (!arquivo) return;

    // Arquivo só de leitura: fechar não faz acesso ao cartão. Se não conseguir o mutex,
    // fecha mesmo assim — deixar o arquivo aberto vazaria um dos "slots" de arquivos do SD.
    bool travou = travarBarramento(pdMS_TO_TICKS(2000));
    arquivo.close();
    if (travou) liberarBarramento();
}

size_t ModuloSDLogger::lerArquivoWebSeguro(File &arquivo, uint8_t *buffer, size_t tamanhoBuffer) {
    // Se o cartão foi religado no meio do download, o arquivo aberto deixou de valer
    if (!arquivo || !sdDisponivel() || _geracaoWeb != _geracao) return 0;

    size_t lidos = 0;
    if (travarBarramento(pdMS_TO_TICKS(2000))) {
        lidos = arquivo.read(buffer, tamanhoBuffer);
        liberarBarramento();
    }
    return lidos;
}

String ModuloSDLogger::listarRegistrosJson() {
    // Devolve "" quando NÃO consegue listar (SD indisponível, ocupado ou pasta sem abrir).
    // Uma pasta realmente vazia devolve "[]".
    if (!sdDisponivel()) return "";
    if (!travarBarramento(pdMS_TO_TICKS(2000))) return "";

    // Nome (sem pasta) do arquivo que está sendo gravado: fica fora da lista
    String ativo = "";
    if (_status == SD_STATUS_OPERANTE && !_pausadoPorCliente) {
        ativo = _arqRegistro.substring(_arqRegistro.lastIndexOf('/') + 1);
    }

    String json;
    json.reserve(2048);
    json = "[";
    bool abriu = false;

    // Lê a pasta direto pelo sistema de arquivos (opendir/readdir), sem File::openNextFile().
    // O openNextFile() tenta ABRIR cada arquivo e, se não conseguir, devolve um File "falso"
    // e o laço termina na hora: a lista saía vazia mesmo com os CSVs no cartão.
    // O cartão é montado em "/sd" (veja SD.begin em montarEValidar).
    String pastaFs = String("/sd") + PASTA_REGISTRO;
    DIR *d = opendir(pastaFs.c_str());
    if (d != NULL) {
        abriu = true;
        int contagem = 0;
        struct dirent *ent;
        while ((ent = readdir(d)) != NULL && contagem < 300) {   // no máximo 300 arquivos
            if (ent->d_type == DT_DIR) continue;
            String nome = ent->d_name;
            if (nome.equalsIgnoreCase(ativo)) continue;

            unsigned long tamanho = 0;
            struct stat st;
            String completo = pastaFs + "/" + nome;
            if (stat(completo.c_str(), &st) == 0) tamanho = (unsigned long)st.st_size;

            if (contagem > 0) json += ",";
            json += "{\"nome\":\"";
            json += nome;
            json += "\",\"tamanho\":";
            json += String(tamanho);
            json += "}";
            contagem++;
        }
        closedir(d);
    }
    liberarBarramento();

    Serial.printf("[REG] pasta=%s aberta=%d json=%s]\n", pastaFs.c_str(), (int)abriu, json.c_str());

    if (!abriu) return "";
    json += "]";
    return json;
}
