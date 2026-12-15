// lembrar de usar a função temperatureRead(); "float" retorna a temperatura interna do chip da esp32 em graus celsius
// lembrar de usar a função getCpuFrequencyMhz(); "uint32_t" retorna a frequencia em que o esp32 esta trabalhando

// ------------------ Bibliotecas Gerais --------------------------
  #include <math.h>
  #include <SPI.h>
  #include <Wire.h>
  #include "ModuloSDLogger.h"
  #include "ModuloWebServer.h"
  #include "DisplaySecundario.h"
  #include "driver/temperature_sensor.h"
  #include <Adafruit_ADXL345_U.h>
  #include <Adafruit_Sensor.h>
  #include <VL53L0X.h>
  #include "SensorVL53L0X.h"
  #include <Arduino.h>
  #include "DHT.h"
  #include "SensorADXL.h"
  #include "Millis.h"
  #include "SensorDHT11.h"
  #include "SensorEfeitoHall.h"
  #include <RTClib.h>
  #include <string.h>
  #include "RTC.h"
  #include <RotaryEncoder.h>
  #include "EncoderRotativo.h"
  #include <max6675.h>
  #include "Termopar.h"
  #include <PZEM004Tv30.h>
  #include <Adafruit_NeoPixel.h>
  #include "FitaLed.h"
  #include "Botao.h"
  #include "info.h"
  #include "DisplayPrincipal.h"
  #include "PZEM004T.h"
  #include "SensorINA219.h"
  #include "BuzzerMusica.h"
// ------------------ Bibliotecas Gerais --------------------------
// ---------------------------- Declaração dos Objetos para as Diversas Bibliotecas --------------------------------------

  // Definido os pinos Entrada e Saída
  #define XSHUT            6
  #define DHT11            4
  #define HALL             2
  #define BOTAO_VERDE      7
  #define BOTAO_VERMELHO   1
  #define BOTAO_AMARELO    18
  #define LED_NATIVO       48
  #define LEDS_EXTERNOS    38  

  // Definindo os pinos do barramento SPI
  #define SPI_SCK          12
  #define SPI_MISO         13
  #define SPI_MOSI         11

  // Definindo os pinos CS de cada módulo
  #define CS_SD            10
  #define CS_LCD           14
  #define CS_MAX           17

  // Definido os pinos Encoder
  #define E_CLK            47
  #define E_DT             21
  #define E_SW             3

  // Definindo os pinos do I2C 1 (Módulos Gerais)
  #define I2C_GERAL_SDA    8
  #define I2C_GERAL_SCL    9

  #define PZEM_RX          5
  #define PZEM_TX          15

  #define PINO_BUZZER      16

  #define GRUPO_PLOTTER_MAX 14

  // Pino livre de reserva: 16
  // TwoWire Wire2 = TwoWire(1); // O parâmetro '1' indica o segundo hardware I2C do ESP32, se for necessario
  
  Termopar tempTorno(SPI_SCK, CS_MAX, SPI_MISO);
  SensorEfeitoHall RPM(HALL);
  PZEM004T PZEM(PZEM_RX, PZEM_TX);
  Botao botaoVerde(BOTAO_VERDE);
  Botao botaoVermelho(BOTAO_VERMELHO);
  Botao botaoAmarelo(BOTAO_AMARELO);
  Millis plotter;
  Millis tempAtualizarVariaveisESP32S3; // Temperatura e Frequencia
  Millis tempAtualizarLEDS;
  SensorVL53L0X distPortasPainel(XSHUT);
  FitaLed leds(10, LEDS_EXTERNOS);
  FitaLed ledInterno(1, LED_NATIVO);
  DisplayPrincipal IHM(SPI_SCK, SPI_MOSI, CS_LCD);
  EncoderRotativo encoder(E_CLK, E_DT, E_SW);
  DisplaySecundario telaRegistro;
  RTC relogio;
  SensorADXL ADXL345_Torno(false);
  SensorDHT11 DHT(DHT11);
  SensorINA219 ina219;
  ModuloSDLogger dataLogger(CS_SD);
  ModuloWebServer Wifi_Web(dataLogger);
  BuzzerMusica buzzer(PINO_BUZZER);

  void IRAM_ATTR isrDoEncoder() {
    encoder.checarMovimentoEncoder();
  }

  volatile const char* marcaSD = "inicio";
  volatile unsigned long voltasSD = 0;

// ---------------------------- Declaração dos Objetos para as Diversas Bibliotecas --------------------------------------
// --------------------- Operações para a Utilização da Biblioteca FitaLed.h -----------------------------
  bool RainbowInterno = false;
  bool RainbowExternos = false;
  int escalaLeds = 0;
  int escalaLedsInverso = 0;

  enum LedsTorno {
    LED_FREQUENCIA_ESP32S3, //
    LED_PAINEL_ABERTO, //
    LED_UMIDADE_PAINEL, //
    LED_TEMPERATURA_PAINEL, //
    LED_TEMPERATURA_RTC, //
    LED_TEMPERATURA_ESP32S3, //           
    LED_TEMPERATURA_TORNO,           
    LED_VIBRACAO,      
    LED_REDE_ELETRONICA,           
    LED_REDE_ELETRICA,        
  };

  const uint8_t Verde_Vermelho[10][3] = {
    {0,   255, 0}, // Nível 0: Verde Puro (Seguro)
    {64,  255, 0}, // Nível 1: Verde Claro
    {128, 255, 0}, // Nível 2: Amarelo-Verde
    {192, 255, 0}, // Nível 3: Amarelo Claro
    {255, 255, 0}, // Nível 4: Amarelo Puro (Atenção)
    {255, 192, 0}, // Nível 5: Laranja Claro
    {255, 128, 0}, // Nível 6: Laranja Médio
    {255, 64,  0}, // Nível 7: Laranja Escuro
    {255, 32,  0}, // Nível 8: Vermelho-Laranja (Alerta Máximo)
    {255, 0,   0},  // Nível 9: Vermelho Puro (Perigo/Erro)
  };

  SensorLed meusSensores[10] = { // struct que a biblioteca da fita led recebe como informação
    // {   Led,                        {R,   G,   B},    piscando}
    {      LED_FREQUENCIA_ESP32S3,     {0,   0,   0},    false},  // --
    {      LED_PAINEL_ABERTO,          {0,   0,   0},    false}, // --
    {      LED_UMIDADE_PAINEL,         {0,   0,   0},    false}, // --
    {      LED_TEMPERATURA_PAINEL,     {0,   0,   0},    false}, // --
    {      LED_TEMPERATURA_RTC,        {0,   0,   0},    false}, // --
    {      LED_TEMPERATURA_ESP32S3,    {0,   0,   0},    false}, // --
    {      LED_TEMPERATURA_TORNO,      {0,   0,   0},    false}, // 
    {      LED_VIBRACAO,               {0,   0,   0},    false}, // 
    {      LED_REDE_ELETRONICA,        {0,   0,   0},    false}, // 
    {      LED_REDE_ELETRICA,          {0,   0,   0},    false}, // 
  };

  SensorLed ledInt = {0, {0, 0, 0}, false};

  void atualizarLEDS() {

    escalaLeds = map(info.temperaturaESP32S3, 60.0, 80.0, 0, 9);
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_TEMPERATURA_ESP32S3].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.temperaturaInterna_RTC, 40.0, 70.0, 0, 9);
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_TEMPERATURA_RTC].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.variavelTemperatura_DHT11, 32.0, 45.0, 0, 9);
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_TEMPERATURA_PAINEL].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.temperatura_Termopar, 32.0, 45.0, 0, 9);
    if (info.temperatura_Termopar == 0.0) escalaLeds = 9;
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_TEMPERATURA_TORNO].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.rmsAcel_ADXL_Torno, 0.4, 2.2, 0, 9);
    if (map(info.rmsVel_ADXL_Torno, 9, 30, 0, 9) > escalaLeds) {
      escalaLeds = map(info.rmsVel_ADXL_Torno, 9, 30, 0, 9);
    }
    if (map(info.picoAcel_ADXL_Torno, 1.1, 10.0, 0, 9) > escalaLeds) {
      escalaLeds = map(info.picoAcel_ADXL_Torno, 1.1, 10.0, 0, 9);
    }
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_VIBRACAO].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.variavelUmidade_DHT11, 60.0, 70.0, 0, 9);
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    escalaLedsInverso = map(info.variavelUmidade_DHT11, 40.0, 30.0, 0, 9);
    if (escalaLedsInverso < 0) escalaLedsInverso = 0;
    if (escalaLedsInverso > 9) escalaLedsInverso = 9;
    if (escalaLedsInverso > escalaLeds) escalaLeds = escalaLedsInverso;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_UMIDADE_PAINEL].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.vTensaoCarga_INA219, 5.25, 6, 0, 9);
    if (map(info.vCorrente_INA219, 390, 600, 0, 9) > escalaLeds) {
      escalaLeds = map(info.vCorrente_INA219, 390, 600, 0, 9);
    }
    if (map(info.vPotencia_INA219, 2050, 3000, 0, 9) > escalaLeds) {
      escalaLeds = map(info.vPotencia_INA219, 2050, 3000, 0, 9);
    }
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    escalaLedsInverso = map(info.vTensaoCarga_INA219, 4.75, 4.40, 0, 9);
    if (escalaLedsInverso < 0) escalaLedsInverso = 0;
    if (escalaLedsInverso > 9) escalaLedsInverso = 9;
    if (escalaLedsInverso > escalaLeds) escalaLeds = escalaLedsInverso;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_REDE_ELETRONICA].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.tensao_PZEM004T, 230, 235, 0, 9);
    if (map(info.frequencia_PZEM004T, 60.1, 60.5, 0, 9) > escalaLeds) {
      escalaLeds = map(info.frequencia_PZEM004T, 60.1, 60.5, 0, 9);
    }
    if (map(info.fp_PZEM004T, 2050, 3000, 0, 9) > escalaLeds) {
      escalaLeds = map(info.fp_PZEM004T, 2050, 3000, 0, 9);
    }
    if (map(info.corrente_PZEM004T, 3.7, 4.2, 0, 9) > escalaLeds) {
      escalaLeds = map(info.corrente_PZEM004T, 3.7, 4.2, 0, 9);
    }
    if (map(info.potencia_PZEM004T, 565, 750, 0, 9) > escalaLeds) {
      escalaLeds = map(info.potencia_PZEM004T, 565, 750, 0, 9);
    }
    escalaLedsInverso = map(info.tensao_PZEM004T, 201, 191, 0, 9);
    if (map(info.frequencia_PZEM004T, 59.9, 59.5, 0, 9) > escalaLedsInverso) {
      escalaLedsInverso = map(info.frequencia_PZEM004T, 59.9, 59.5, 0, 9);
    }
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    if (escalaLedsInverso < 0) escalaLedsInverso = 0;
    if (escalaLedsInverso > 9) escalaLedsInverso = 9;
    if (escalaLedsInverso > escalaLeds) escalaLeds = escalaLedsInverso;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_REDE_ELETRICA].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    escalaLeds = map(info.frequenciaESP32S3, 240.0, 80.0, 0, 9);
    if (escalaLeds < 0) escalaLeds = 0;
    if (escalaLeds > 9) escalaLeds = 9;
    for (int i = 0; i <= 2; i++) {
      meusSensores[LED_FREQUENCIA_ESP32S3].cor[i] = Verde_Vermelho[escalaLeds][i];
    }

    if (info.distancia_mm_VL53L0X > 85) {
      for (int i = 0; i <= 2; i++) {
        meusSensores[LED_PAINEL_ABERTO].cor[i] = Verde_Vermelho[9][i];
      }
    } else {
      for (int i = 0; i <= 2; i++) {
        meusSensores[LED_PAINEL_ABERTO].cor[i] = Verde_Vermelho[0][i];
      }
    }
  }
    // .temperaturaESP32S3 = 0.0,
    // .frequenciaESP32S3 = 0,
    // .temperaturaInterna_RTC = 0.0,
    // .variavelTemperatura_DHT11 = 0.0,
    // .variavelUmidade_DHT11 = 0.0,
    // .distancia_mm_VL53L0X  = 0,

// --------------------- Operações para a Utilização da Biblioteca FitaLed.h -----------------------------
// ------------------------ Declaração de Todos os Valores dos Sensores do Projeto com base no Struct em info.h ---------------------------------------------

  const char caracteres[36] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 
    'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'
  };

  enum estadosStatus {
    DESCONECTADO,
    OPERANTE,
    DESLIGADO,
    AUSENTE,
    CORROMPIDO,
    CHEIO,
    INVALIDO
  };

  configTorno info = {
    .temperaturaESP32S3 = 0.0,
    .frequenciaESP32S3 = 0,
    .telaAtual_DisplayPrincipal = 0,
    .telaAnterior_DisplayPrincipal = 0,
    .controleDeTelaAtual_DisplayPrincipal = 0,
    .controleDeTelaAnterior_DisplayPrincipal = 0,
    .posicaoEncoderRotativoAtual = 0,
    .posicaoEncoderRotativoAnterior = 0,
    .clickEncoderRotativo = false,
    // SensorLed meusSensores[10]; // Também é parte da Estrutura de informações do Projeto mas nn fica no info
    // bool estadoInterruptores[10]; // Também é parte da Estrutura de informações do Projeto mas nn fica no info
    .dataFormatada_RTC = "00/00/0000",
    .horaFormatada_RTC = "00:00:00",
    .diaDaSemana_RTC = "Nao Informado",
    .temperaturaInterna_RTC = 0.0,
    .variavelX_ADXL_Torno = 0.0,
    .variavelY_ADXL_Torno = 0.0,
    .variavelZ_ADXL_Torno = 0.0,
    .picoAcel_ADXL_Torno = 0.0,
    .rmsAcel_ADXL_Torno = 0.0,
    .rmsVel_ADXL_Torno = 0.0,
    .variavelTemperatura_DHT11 = 0.0,
    .variavelUmidade_DHT11 = 0.0,
    .variavelRPM_SensorHALL = 0,
    .distancia_mm_VL53L0X  = 0,
    //cade o de aberto ou não?
    .temperatura_Termopar = 0.0,
    .senhaAcesso = "LLGD26",
    .L1 = {'0','\0'},
    .L2 = {'0','\0'},
    .L3 = {'0','\0'},
    .L4 = {'0','\0'},
    .N1 = {'0','\0'},
    .N2 = {'0','\0'},
    .tentativas = 0,
    .formatarHora = 0,
    .formatarMinuto = 0,
    .formatarSegundo = 0,
    .formatarDia = 0,
    .formatarMes = 0,
    .formatarAno = 0,
    .tempoDeEsperaSenha = 0,  // tempoDeEsperaSenha não pode passar de 999 segundos
    .pulsosPorAcaoEncoder = 1,
    .direcaoDeGiroEncoder = false,
    .tensao_PZEM004T = 0.0,
    .corrente_PZEM004T = 0.0,
    .potencia_PZEM004T = 0.0,
    .consumo_PZEM004T = 0.0,
    .frequencia_PZEM004T = 0.0,
    .fp_PZEM004T = 0.0,
    .nomeRedeWifi = "SENTINELA",
    .senhaRedeWifi = "senha123", // minimo de 8 caracteres pra nn dar problema
    .ipRedeWifi = "192.168.4.1",
    .sinalRedeWifi = 0,
    .histereseTempEsp = 45.0,
    .histereseTempRTC = 45.0,
    .histereseTempPainel = 35.0,
    .histereseTempTorno = 70.0, // < 70ºC
    .histereseUmidadePainel = 0.0, // A Definir depende de testes na maquina
    .histereseVibracaoTorno = 0.0, // A Definir depende de testes na maquina
    .histereseTensao = 15,
    .histereseCorrente = 0.0, // A Definir depende do motor
    .histereseFP = 0.5, // > 0.5
    .histereseFrequencia = 0.5,
    .limiteTempEsp = 55.0,
    .limiteTempRTC = 55.0,
    .limiteTempPainel = 45.0,
    .limiteTempTorno = 80.0, // > 80ºC
    .limiteUmidadePainel = 0.0, // A Definir depende de testes na maquina
    .limiteVibracaoTorno = 0.0, // A Definir depende de testes na maquina
    .limiteTensao = 22.0,
    .limiteCorrente = 1.0, // A Definir depende do motor
    .limiteFP = 0.5, // > 0.5
    .limiteFrequencia = 2,
    .calculoRPM_Vc = 0.0,
    .calculoRPM_D = 0.0,
    .calculoRPM_Resultado = 0.0,
    .calculotempoDeUsinagem_L = 0.0,
    .calculotempoDeUsinagem_RPM = 0.0,
    .calculotempoDeUsinagem_f = 0.0,
    .calculotempoDeUsinagem_Resultado = 0.0,
    .calculoDeAnguloDeConicidade_D = 0.0,
    .calculoDeAnguloDeConicidade_d = 0.0,
    .calculoDeAnguloDeConicidade_L = 0.0,
    .calculoDeAnguloDeConicidade_Resultado = 0.0,

    .statusRTC = 0, //-- todos abaixo fazem parte da apresentação que o Display Principal Faz
    .statusZMPT_RS = 0, //--
    .statusZMPT_ST = 0, //--
    .statusPZEM004T = 0, //--
    .statusTermopar = 0, //--
    .statusMicroSD = 0, //--
    .statusVL53L0X = 0, //--ok
    .statusADXL_Torno = 0, //ok
    .statusADXL_Painel = 0, //ok
    .statusDHT11 = 0, //
    .statusFC22 = 0, //
    .statusSensorHALL = 0, //
    .statusWIFI = 0, //
    .statusINA219 = 0,
    // ta faltando o ina219

    .correnteNominal = 5,
    .tamanhoSD = 0,
    .espacoLivreSD = 0,
    .statusEspecificoSD = CORROMPIDO,
    .ultimosErros = {0, 0, 0, 0},
    .horarioDosUltimosErros = {"00:00:00", "00:00:00", "00:00:00", "00:00:00"},
    .statusSimplesRedeEletrica = true,
    .statusSimplesPainel = true,
    .statusSimplesTorno = true,

    .vTensaoBarramento_INA219 = 0.0,
    .vTensaoShunt_INA219 = 0.0,
    .vTensaoCarga_INA219 = 0.0,
    .vCorrente_INA219 = 0.0,
    .vPotencia_INA219 = 0.0,

    //----------------------------------------------------------

    .maiorTensaoLida = 0, // deve ser calculado no loop
    .menorTensaoLida = 0, 
    .histTensoes = {},
    .tensaoEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoTensoes = 100,
    .ultimaAmostraTensao_ms = 0,

    .maiorCorrenteLida = 0,
    .menorCorrenteLida = 0,
    .histCorrentes = {},
    .correnteEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoCorrentes = 100,
    .ultimaAmostraCorrente_ms = 0,

    .maiorFrequenciaLida = 0,
    .menorFrequenciaLida = 0,
    .histFrequencias = {},
    .frequenciaEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoFrequencias = 100,
    .ultimaAmostraFrequencia_ms = 0,

    .maiorFPLido = 0,
    .menorFPLido = 0,
    .histFP = {},
    .FPEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoFP = 100,
    .ultimaAmostraFP_ms = 0,

    .maiorPotenciaLida = 0,
    .menorPotenciaLida = 0,
    .histPotencias = {},
    .potenciaEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoPotencia = 100,
    .ultimaAmostraPotencia_ms = 0,

    .maiorConsumoLido = 0,
    .menorConsumoLido = 0,
    .histConsumos = {},
    .consumoEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoConsumo = 100,
    .ultimaAmostraConsumo_ms = 0,

  
  // ---------- Temperatura RTC ----------
    .maiorTempRTCLida = 0,
    .menorTempRTCLida = 0,
    .histTempRTC = {},
    .tempRTCEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoTempRTC = 100,
    .ultimaAmostraTempRTC_ms = 0,

  // ---------- Temperatura ESP32-S3 ----------
    .maiorTempESP32Lida = 0,
    .menorTempESP32Lida = 0,
    .histTempESP32 = {},
    .tempESP32EstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoTempESP32 = 100,
    .ultimaAmostraTempESP32_ms = 0,

  // ---------- Temperatura Ambiente ----------
    .maiorTempAmbienteLida = 0,
    .menorTempAmbienteLida = 0,
    .histTempAmbiente = {},
    .tempAmbienteEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoTempAmbiente = 100,
    .ultimaAmostraTempAmbiente_ms = 0,

  // ---------- Umidade ----------
    .maiorUmidadeLida = 0,
    .menorUmidadeLida = 0,
    .histUmidade = {},
    .umidadeEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoUmidade = 100,
    .ultimaAmostraUmidade_ms = 0,

  // ---------- Tensão DC ----------
    .maiorTensaoDCLida = 0,
    .menorTensaoDCLida = 0,
    .histTensoesDC = {},
    .tensaoDCEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoTensoesDC = 100,
    .ultimaAmostraTensaoDC_ms = 0,

  // ---------- Corrente DC ----------
    .maiorCorrenteDCLida = 0,
    .menorCorrenteDCLida = 0,
    .histCorrentesDC = {},
    .correnteDCEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoCorrentesDC = 100,
    .ultimaAmostraCorrenteDC_ms = 0,

  // ---------- Potência DC ----------
    .maiorPotenciaDCLida = 0,
    .menorPotenciaDCLida = 0,
    .histPotenciasDC = {},
    .potenciaDCEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoPotenciasDC = 100,
    .ultimaAmostraPotenciaDC_ms = 0,

  // ---------- Fumaça e Gás ----------
    .maiorFumacaGasLida = 0,
    .menorFumacaGasLida = 0,
    .histFumacaGas = {},
    .fumacaGasEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoFumacaGas = 100,
    .ultimaAmostraFumacaGas_ms = 0,

  // ---------- Vibração do Painel ----------
    .maiorVibracaoPainelLida = 0,
    .menorVibracaoPainelLida = 0,
    .histVibracaoPainel = {},
    .vibracaoPainelEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoVibracaoPainel = 100,
    .ultimaAmostraVibracaoPainel_ms = 0,

  // ---------- Distância da Porta ----------
    .maiorDistPortaLida = 0,
    .menorDistPortaLida = 0,
    .histDistPorta = {},
    .distPortaEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoDistPorta = 100,
    .ultimaAmostraDistPorta_ms = 0,

  // ---------- Frequência ESP32-S3 ----------
    .maiorFrequenciaESP32Lida = 0,
    .menorFrequenciaESP32Lida = 0,
    .histFrequenciaESP32 = {},
    .frequenciaESP32EstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoFrequenciaESP32 = 100,
    .ultimaAmostraFrequenciaESP32_ms = 0,

  // ---------- Pico de Aceleração (ADXL) ----------
    .maiorPicoAcelLido = 0,
    .menorPicoAcelLido = 0,
    .histPicoAcel = {},
    .picoAcelEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoPicoAcel = 100,
    .ultimaAmostraPicoAcel_ms = 0,

  // ---------- RMS Aceleração (ADXL) ----------
    .maiorRmsAcelLido = 0,
    .menorRmsAcelLido = 0,
    .histRmsAcel = {},
    .rmsAcelEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoRmsAcel = 100,
    .ultimaAmostraRmsAcel_ms = 0,

  // ---------- RMS Velocidade (ADXL) ----------
    .maiorRmsVelLido = 0,
    .menorRmsVelLido = 0,
    .histRmsVel = {},
    .rmsVelEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoRmsVel = 100,
    .ultimaAmostraRmsVel_ms = 0,

  // ---------- RPM (Sensor Hall) ----------
    .maiorRPMLido = 0,
    .menorRPMLido = 0,
    .histRPM = {},
    .rpmEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoRPM = 100,
    .ultimaAmostraRPM_ms = 0,

  // ---------- Temperatura do Torno (Termopar) ----------
    .maiorTempTornoLida = 0,
    .menorTempTornoLida = 0,
    .histTempTorno = {},
    .tempTornoEstatisticasIniciadas = false,
    .intervaloParaAtualizacaoDoHistoricoTempTorno = 100,
    .ultimaAmostraTempTorno_ms = 0,

    .frequenciaNominal = 60,
    .fpNominal = 0.8,
    .potenciaNominal = 0, // definir de acordo com a carga

    .limitePotencia = 1000, // A Definir depende da carga/motor
    .limiteConsumo = 10000,  // A Definir (ver ponto 2 da mensagem anterior)
    };

// ------------------------ Declaração de Todos os Valores dos Sensores do Projeto com base no Struct em info.h ---------------------------------------------
// -------------------------------------------------- Função para Utilização do Serial Plotter --------------------------------------------------------
  //  Serial Plotter
  //  Formato: rotulo:valor,rotulo:valor,...,rotulo:valor\n

  unsigned long ultimoPlot = 0;
  static uint8_t grupoPlotter = 1;       // grupo inicial ao ligar a ESP
  static bool _plotPrimeiro = true;

  // ------------------------------------------------------------
  //  Leitura do grupo (chamar direto no loop, não bloqueia)
  // ------------------------------------------------------------
  void atualizarGrupoPlotter() {
    static char buffer[8];
    static uint8_t tamanho = 0;

    while (Serial.available() > 0) {
      char c = (char)Serial.read();

      if (c == '\n' || c == '\r') {
        if (tamanho > 0) {
          buffer[tamanho] = '\0';
          int numero = atoi(buffer);

          // aceita 0 (pausa) até GRUPO_PLOTTER_MAX; fora disso ignora
          if (numero >= 0 && numero <= GRUPO_PLOTTER_MAX) {
            grupoPlotter = (uint8_t)numero;
          }
          tamanho = 0;
        }
      } else if (c >= '0' && c <= '9') {
        if (tamanho < sizeof(buffer) - 1) buffer[tamanho++] = c;
      } else {
        tamanho = 0;  // caractere inválido: descarta o que vinha sendo digitado
      }
    }
  }

  // ------------------------------------------------------------
  //  Envio do grupo atual
  // ------------------------------------------------------------

  // Envia um par "rotulo:valor" já com a vírgula separadora
  static void plotarCampo(const char* nome, float valor) {
    if (!_plotPrimeiro) Serial.print(',');
    _plotPrimeiro = false;

    // NaN/Inf (ex.: DHT11 com falha) quebram o plotter, então vira 0
    if (isnan(valor) || isinf(valor)) valor = 0.0f;

    Serial.print(nome);
    Serial.print(':');
    Serial.print(valor, 2);
  }

  // #campo vira o texto do rótulo (ex.: "tensao_PZEM004T")
  #define PLOT(campo) plotarCampo(#campo, (float)info.campo)

  void enviarSerialPlotter() { // função para envio no SerialPlotter, ficou grande porque o Plotter só aceita até cerca de 8 variaveis, ent foram divididas em grupos.
    if (grupoPlotter == 0) return;   // 0 = pausado
    _plotPrimeiro = true;

    switch (grupoPlotter) {

      // ---------- Grupo 1: Tensão e Corrente da rede ----------
      case 1:
        PLOT(tensao_PZEM004T);       PLOT(menorTensaoLida);       PLOT(maiorTensaoLida);
        PLOT(corrente_PZEM004T);     PLOT(menorCorrenteLida);     PLOT(maiorCorrenteLida);
        break;

      // ---------- Grupo 2: Frequência e Fator de Potência ----------
      case 2:
        PLOT(frequencia_PZEM004T);   PLOT(menorFrequenciaLida);   PLOT(maiorFrequenciaLida);
        PLOT(fp_PZEM004T);           PLOT(menorFPLido);           PLOT(maiorFPLido);
        break;

      // ---------- Grupo 3: Potência e Consumo ----------
      case 3:
        PLOT(potencia_PZEM004T);     PLOT(menorPotenciaLida);     PLOT(maiorPotenciaLida);
        PLOT(consumo_PZEM004T);      PLOT(menorConsumoLido);      PLOT(maiorConsumoLido);
        break;

      // ---------- Grupo 4: Temperatura RTC e ESP32-S3 ----------
      case 4:
        PLOT(temperaturaInterna_RTC); PLOT(menorTempRTCLida);     PLOT(maiorTempRTCLida);
        PLOT(temperaturaESP32S3);     PLOT(menorTempESP32Lida);   PLOT(maiorTempESP32Lida);
        break;

      // ---------- Grupo 5: Temperatura ambiente e Umidade ----------
      case 5:
        PLOT(variavelTemperatura_DHT11); PLOT(menorTempAmbienteLida); PLOT(maiorTempAmbienteLida);
        PLOT(variavelUmidade_DHT11);     PLOT(menorUmidadeLida);      PLOT(maiorUmidadeLida);
        break;

      // ---------- Grupo 6: Temperatura do torno e RPM ----------
      case 6:
        PLOT(temperatura_Termopar);      PLOT(menorTempTornoLida);    PLOT(maiorTempTornoLida);
        PLOT(variavelRPM_SensorHALL);    PLOT(menorRPMLido);          PLOT(maiorRPMLido);
        break;

      // ---------- Grupo 7: Tensão e Corrente DC ----------
      // TODO: confirmar se maiorTensaoDCLida acompanha vTensaoCarga_INA219
      //       ou vTensaoBarramento_INA219
      case 7:
        PLOT(vTensaoCarga_INA219);   PLOT(menorTensaoDCLida);     PLOT(maiorTensaoDCLida);
        PLOT(vCorrente_INA219);      PLOT(menorCorrenteDCLida);   PLOT(maiorCorrenteDCLida);
        break;

      // ---------- Grupo 8: Potência DC e Fumaça/Gás ----------
      // TODO: confirmar qual variável do FC22 alimenta maiorFumacaGasLida
      //       (ppmFumaca_FC22, porcento_FC22 ou valorAnalog_FC22)
      case 8:
        PLOT(vPotencia_INA219);      PLOT(menorPotenciaDCLida);   PLOT(maiorPotenciaDCLida);
        PLOT(ppmFumaca_FC22);        PLOT(menorFumacaGasLida);    PLOT(maiorFumacaGasLida);
        break;

      // ---------- Grupo 9: Pico e RMS de aceleração (ADXL Torno) ----------
      case 9:
        PLOT(picoAcel_ADXL_Torno);   PLOT(menorPicoAcelLido);     PLOT(maiorPicoAcelLido);
        PLOT(rmsAcel_ADXL_Torno);    PLOT(menorRmsAcelLido);      PLOT(maiorRmsAcelLido);
        break;

      // ---------- Grupo 10: RMS velocidade (Torno) e Vibração do painel ----------
      // TODO: confirmar qual variável do ADXL Painel alimenta maiorVibracaoPainelLida
      //       (rmsVel, rmsAcel ou picoAcel)
      case 10:
        PLOT(rmsVel_ADXL_Torno);     PLOT(menorRmsVelLido);           PLOT(maiorRmsVelLido);
        PLOT(rmsVel_ADXL_Painel);    PLOT(menorVibracaoPainelLida);   PLOT(maiorVibracaoPainelLida);
        break;

      // ---------- Grupo 11: Distância da porta e Frequência ESP32-S3 ----------
      case 11:
        PLOT(distancia_mm_VL53L0X);  PLOT(menorDistPortaLida);        PLOT(maiorDistPortaLida);
        PLOT(frequenciaESP32S3);     PLOT(menorFrequenciaESP32Lida);  PLOT(maiorFrequenciaESP32Lida);
        break;

      // ---------- Grupo 12: Eixos do ADXL Torno ----------
      case 12:
        PLOT(variavelX_ADXL_Torno);
        PLOT(variavelY_ADXL_Torno);
        PLOT(variavelZ_ADXL_Torno);
        break;

      // ---------- Grupo 13: Encoder e Wi-Fi ----------
      case 13:
        PLOT(posicaoEncoderRotativoAtual);
        PLOT(clickEncoderRotativo);
        PLOT(sinalRedeWifi);
        break;

      // ---------- Grupo 14: INA219 restante ----------
      case 14:
        PLOT(vTensaoBarramento_INA219);
        PLOT(vTensaoShunt_INA219);
        break;

      default:
        return;  // grupo inválido: não envia nada
    }

    Serial.println();  // fecha a linha: o plotter só desenha o ponto no '\n'
  }
// -------------------------------------------------- Função para Utilização do Serial Plotter --------------------------------------------------------
// ------------------------------------------------------------- Declaração de Funções ----------------------------------------------------------------------------

  void atualizarVariaveisESP32S3() {
    info.temperaturaESP32S3 = temperatureRead(); // retorna em ºC
    info.frequenciaESP32S3 = getCpuFrequencyMhz(); // retorna a frequencia em que o esp32s3 esta trabalhando
  }

  int modularTelas(int mod) { // gambiarra para conseguir o módulo de um valor baseado na posição do encoder
    return ((info.posicaoEncoderRotativoAtual % mod) + mod) % mod;
  }

  bool ligou = true;

  void imprimirDadosInfo() {
    ultimoPlot = millis();
    enviarSerialPlotter();
  }

  // Versão para valores FLOAT
  void ajustarComEncoder(float &valor, float min, float max) { // função utilizada quando é necessario escrever numeros usando o encoder ex: escrever numeros na calculadora

      int delta = info.posicaoEncoderRotativoAtual - info.posicaoEncoderRotativoAnterior;
      if (delta == 0) return;

      // Se o mínimo permitido for 0, usa 1.0 como base de cálculo do passo,
      // mas o valor ainda pode chegar até 0 de verdade (ver clamp no final)
      float passoBase = (min == 0) ? 1.0 : min;

      int magnitude = abs(delta);

      float passo;
      if (magnitude >= 10)      passo = passoBase * 300.0;
      else if (magnitude >= 5)  passo = passoBase * 50.0;
      else if (magnitude >= 2)  passo = passoBase * 10.0;
      else                      passo = passoBase;

      valor += passo * (delta > 0 ? 1 : -1);
      valor = round(valor / passoBase) * passoBase;

      if (valor > max) valor = max;
      if (valor < min) valor = min; // aqui o min real (podendo ser 0) é respeitado

      info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
  }

  // Versão para valores INT
  void ajustarComEncoder(int &valor, int min, int max) { // função utilizada quando é necessario escrever numeros usando o encoder ex: escrever numeros na calculadora

      int delta = info.posicaoEncoderRotativoAtual - info.posicaoEncoderRotativoAnterior;
      if (delta == 0) return;

      // Mesma lógica: usa 1 como base de passo se o mínimo real for 0
      int passoBase = (min == 0) ? 1 : min;

      int magnitude = abs(delta);

      int passo;
      if (magnitude >= 10)      passo = passoBase * 300;
      else if (magnitude >= 5)  passo = passoBase * 50;
      else if (magnitude >= 2)  passo = passoBase * 10;
      else                      passo = passoBase;

      valor += passo * (delta > 0 ? 1 : -1);

      if (valor > max) valor = max;
      if (valor < min) valor = min; // aqui o min real (podendo ser 0) é respeitado

      info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
  }

  void atualizaEstatisticasSensor(
    float valorAtual,                  // Leitura atual do sensor (ex: info.tensao_PZEM004T)
    float* historico,                  // Array de 128 posições (ex: info.histTensoes)
    float& menorLida,                  // Referência ao campo de mínimo (ex: info.menorTensaoLida)
    float& maiorLida,                  // Referência ao campo de máximo (ex: info.maiorTensaoLida)
    bool& estatisticasIniciadas,       // Flag própria deste sensor vira true após a 1ª leitura válida
    unsigned long& ultimaAmostra_ms,   // Timestamp próprio deste sensor (millis() da última amostra)
    unsigned long intervaloAmostra_ms = 100 // Intervalo entre amostras do histórico (ajustável)
  ) {
    // ---------- Inicialização segura ----------
    // Evita comparar contra "0" como se fosse uma leitura real
    if (!estatisticasIniciadas) {
      menorLida = valorAtual;
      maiorLida = valorAtual;
      // Preenche todo o histórico com o primeiro valor lido, evitando um
      // gráfico "zerado"/achatado enquanto o buffer ainda não encheu de verdade.
      for (int i = 0; i < 128; i++) historico[i] = valorAtual;
      ultimaAmostra_ms = millis();
      estatisticasIniciadas = true;
      return; // já inicializou tudo nesta chamada, próxima chamada segue o fluxo normal
    }

    // ---------- Atualização de mínimo/máximo (custo desprezível, roda toda chamada) ----------
    if (valorAtual < menorLida) menorLida = valorAtual;
    if (valorAtual > maiorLida) maiorLida = valorAtual;

    // ---------- Atualização do histórico (não bloqueante, respeita o intervalo) ----------
    unsigned long agora = millis();
    if (agora - ultimaAmostra_ms >= intervaloAmostra_ms) {
      ultimaAmostra_ms = agora;
      // Desloca o buffer tipo FIFO (o mais antigo sai pela esquerda, o novo entra em [127])
      memmove(&historico[0], &historico[1], (128 - 1) * sizeof(float));
      historico[127] = valorAtual;
    }
  }

  TaskHandle_t taskIHM, taskSD, taskWeb;
  volatile bool pedirSiteNoAr = true;   // true = site ligado, false = desligado

  void tarefaIHM(void *pvParameters) {
    for (;;) {
      // espera até 50 ms pela chave; se o SD estiver gravando, pula este quadro
      if (dataLogger.travarBarramento(pdMS_TO_TICKS(50))) {
        IHM.atualizar(info.telaAtual_DisplayPrincipal);
        dataLogger.liberarBarramento();
      }
      vTaskDelay(pdMS_TO_TICKS(5));
    }
  }

  void tarefaSD(void *pvParameters) {
    for (;;) {
      marcaSD = "coletar";
      dataLogger.coletarAmostra();

      marcaSD = "atualizar";
      dataLogger.atualizar(info.tamanhoSD, info.espacoLivreSD, info.statusEspecificoSD);

      marcaSD = "dormindo";
      voltasSD++;
      vTaskDelay(pdMS_TO_TICKS(2));
    }
  }

  void tarefaWeb(void *pvParameters) {
    Wifi_Web.iniciar();
    for (;;) {
      if (pedirSiteNoAr && Wifi_Web.statusAtual() == WEB_STATUS_DESLIGADO) Wifi_Web.colocarNoAr();
      if (!pedirSiteNoAr) Wifi_Web.tirarDoAr();
      Wifi_Web.atualizar();
      vTaskDelay(pdMS_TO_TICKS(2));
    }
  }
// ------------------------------------------------------------- Declaração de Funções ----------------------------------------------------------------------------

void setup() {

  Serial.begin(115200);
  delay(2000);
  Serial.println(">>> BOOT: Serial OK");

  Wire.begin(I2C_GERAL_SDA, I2C_GERAL_SCL);
  Wire.setClock(100000);
  Wire.setTimeOut(50);
  Serial.println(">>> Wire OK");

  pinMode(CS_SD, OUTPUT);
  pinMode(CS_LCD, OUTPUT);
  pinMode(CS_MAX, OUTPUT);
  digitalWrite(CS_SD, HIGH);
  digitalWrite(CS_LCD, HIGH);
  digitalWrite(CS_MAX, HIGH);
  Serial.println(">>> Pinos CS OK");


  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);
  Serial.println(">>> SPI.begin OK");

  dataLogger.iniciar();
  Serial.println(">>> dataLogger (SD) OK");

  ADXL345_Torno.iniciar();
  Serial.println(">>> ADXL345_Torno OK");

  IHM.iniciar();
  Serial.println(">>> IHM.iniciar OK");

  RPM.iniciar();
  Serial.println(">>> Sensor HALL OK");

  PZEM.iniciar();
  Serial.println(">>> Pzem-004t OK");

  leds.iniciar(100);
  leds.apagarTodos();
  Serial.println(">>> leds OK");

  ledInterno.iniciar(100);
  ledInterno.apagarTodos();
  Serial.println(">>> ledInterno OK");

  encoder.iniciar(isrDoEncoder);
  Serial.println(">>> encoder OK");

  telaRegistro.iniciar();
  Serial.println(">>> telaRegistro OK");

  relogio.iniciar();
  Serial.println(">>> relogio (RTC) OK");

  DHT.iniciar();
  Serial.println(">>> DHT OK");

  distPortasPainel.iniciar();
  Serial.println(">>> VL53 OK");

  ina219.iniciar();
  Serial.println(">>> INA219 OK");

  tempTorno.iniciar();
  Serial.println(">>> Termopar OK");

  buzzer.iniciar();
  buzzer.definirOitavas(2);
  buzzer.definirEqualizacao(2000, 500, 70);
  Serial.println(">>> BUZZER OK");

  botaoVerde.iniciar();
  botaoVermelho.iniciar();
  botaoAmarelo.iniciar();

  xTaskCreatePinnedToCore(tarefaIHM, "TarefaIHM", 8192,  NULL, 1, &taskIHM, 0);
  xTaskCreatePinnedToCore(tarefaSD,  "TarefaSD",  8192,  NULL, 2, &taskSD,  0);
  xTaskCreatePinnedToCore(tarefaWeb, "TarefaWeb", 10240, NULL, 1, &taskWeb, 0);

  Serial.println("Ligou, pelo menos!");
}

void loop() {
// --------------------------------------------------- Atualização dos Diversos Sensores e Variaveis -----------------------------------------

  
  if (ligou && millis() > 10000) {
    ligou = false;
    telaRegistro.telaEmergencia(info.horaFormatada_RTC, "PAINEL LIGADO");
  }

  buzzer.atualizar(RainbowExternos);   // true = toca em repetição, false = silêncio

  // atualizarGrupoPlotter();

  tempAtualizarLEDS.executar(atualizarLEDS, 100);

  botaoVerde.atualizar();
  botaoVermelho.atualizar();
  botaoAmarelo.atualizar();

  ADXL345_Torno.calcular(info.picoAcel_ADXL_Torno, info.rmsAcel_ADXL_Torno, info.rmsVel_ADXL_Torno, info.variavelX_ADXL_Torno, info.variavelY_ADXL_Torno, info.variavelZ_ADXL_Torno);

  RPM.atualizar(info.variavelRPM_SensorHALL);

  PZEM.atualizar(info.tensao_PZEM004T, info.corrente_PZEM004T, info.potencia_PZEM004T, info.consumo_PZEM004T, info.frequencia_PZEM004T, info.fp_PZEM004T);

  if (dataLogger.travarBarramento(pdMS_TO_TICKS(5))) {
    tempTorno.atualizar(info.temperatura_Termopar);
    dataLogger.liberarBarramento();
  }

  ina219.atualizar(info.vTensaoBarramento_INA219, info.vTensaoShunt_INA219, info.vTensaoCarga_INA219, info.vCorrente_INA219, info.vPotencia_INA219);

  // plotter.executar(imprimirDadosInfo, 100); // função para teste de impressão de todos os dados no serial de forma organizada

  tempAtualizarVariaveisESP32S3.executar(atualizarVariaveisESP32S3, 200);

  DHT.atualizar(info.variavelTemperatura_DHT11, info.variavelUmidade_DHT11);

  leds.atualizar(RainbowExternos, meusSensores);

  ledInterno.atualizar(RainbowInterno, &ledInt);

  encoder.atualizar(info.posicaoEncoderRotativoAtual, info.clickEncoderRotativo);

  relogio.atualizar(info.dataFormatada_RTC, info.horaFormatada_RTC, info.diaDaSemana_RTC, info.temperaturaInterna_RTC);

  distPortasPainel.atualizar(info.distancia_mm_VL53L0X);

// --------------------------------------------------- Atualização dos Diversos Sensores e Variaveis -----------------------------------------
// --------------------------------------------------- Atualização das Estatisticas dos Sensores para Telas de Monitoramento -----------------------------------------
  atualizaEstatisticasSensor(
    info.tensao_PZEM004T,
    info.histTensoes,
    info.menorTensaoLida,
    info.maiorTensaoLida,
    info.tensaoEstatisticasIniciadas,
    info.ultimaAmostraTensao_ms,
    info.intervaloParaAtualizacaoDoHistoricoTensoes
  );
  atualizaEstatisticasSensor(
    info.corrente_PZEM004T,
    info.histCorrentes,
    info.menorCorrenteLida,
    info.maiorCorrenteLida,
    info.correnteEstatisticasIniciadas,
    info.ultimaAmostraCorrente_ms,
    info.intervaloParaAtualizacaoDoHistoricoCorrentes
  );
  atualizaEstatisticasSensor(
    info.frequencia_PZEM004T,
    info.histFrequencias,
    info.menorFrequenciaLida,
    info.maiorFrequenciaLida,
    info.frequenciaEstatisticasIniciadas,
    info.ultimaAmostraFrequencia_ms,
    info.intervaloParaAtualizacaoDoHistoricoFrequencias
  );
  atualizaEstatisticasSensor(
    info.fp_PZEM004T,
    info.histFP,
    info.menorFPLido,
    info.maiorFPLido,
    info.FPEstatisticasIniciadas,
    info.ultimaAmostraFP_ms,
    info.intervaloParaAtualizacaoDoHistoricoFP
  );
  atualizaEstatisticasSensor(
    info.potencia_PZEM004T,
    info.histPotencias,
    info.menorPotenciaLida,
    info.maiorPotenciaLida,
    info.potenciaEstatisticasIniciadas,
    info.ultimaAmostraPotencia_ms,
    info.intervaloParaAtualizacaoDoHistoricoPotencia
  );
  atualizaEstatisticasSensor(
    info.consumo_PZEM004T,
    info.histConsumos,
    info.menorConsumoLido,
    info.maiorConsumoLido,
    info.consumoEstatisticasIniciadas,
    info.ultimaAmostraConsumo_ms,
    info.intervaloParaAtualizacaoDoHistoricoConsumo
  );
  atualizaEstatisticasSensor(info.temperaturaInterna_RTC, info.histTempRTC,
    info.menorTempRTCLida, info.maiorTempRTCLida,
    info.tempRTCEstatisticasIniciadas, info.ultimaAmostraTempRTC_ms,
    info.intervaloParaAtualizacaoDoHistoricoTempRTC
  );
  atualizaEstatisticasSensor(info.temperaturaESP32S3, info.histTempESP32,
    info.menorTempESP32Lida, info.maiorTempESP32Lida,
    info.tempESP32EstatisticasIniciadas, info.ultimaAmostraTempESP32_ms,
    info.intervaloParaAtualizacaoDoHistoricoTempESP32
  );
  atualizaEstatisticasSensor(info.variavelTemperatura_DHT11, info.histTempAmbiente,
    info.menorTempAmbienteLida, info.maiorTempAmbienteLida,
    info.tempAmbienteEstatisticasIniciadas, info.ultimaAmostraTempAmbiente_ms,
    info.intervaloParaAtualizacaoDoHistoricoTempAmbiente
  );
  atualizaEstatisticasSensor(info.variavelUmidade_DHT11, info.histUmidade,
    info.menorUmidadeLida, info.maiorUmidadeLida,
    info.umidadeEstatisticasIniciadas, info.ultimaAmostraUmidade_ms,
    info.intervaloParaAtualizacaoDoHistoricoUmidade
  );
  atualizaEstatisticasSensor(info.vTensaoCarga_INA219, info.histTensoesDC,
    info.menorTensaoDCLida, info.maiorTensaoDCLida,
    info.tensaoDCEstatisticasIniciadas, info.ultimaAmostraTensaoDC_ms,
    info.intervaloParaAtualizacaoDoHistoricoTensoesDC
  );
  atualizaEstatisticasSensor(info.vCorrente_INA219, info.histCorrentesDC,
    info.menorCorrenteDCLida, info.maiorCorrenteDCLida,
    info.correnteDCEstatisticasIniciadas, info.ultimaAmostraCorrenteDC_ms,
    info.intervaloParaAtualizacaoDoHistoricoCorrentesDC
  );
  atualizaEstatisticasSensor(info.vPotencia_INA219, info.histPotenciasDC,
    info.menorPotenciaDCLida, info.maiorPotenciaDCLida,
    info.potenciaDCEstatisticasIniciadas, info.ultimaAmostraPotenciaDC_ms,
    info.intervaloParaAtualizacaoDoHistoricoPotenciasDC
  );
  // atualizaEstatisticasSensor(info.fumacaGas, info.histFumacaGas,
  //   info.menorFumacaGasLida, info.maiorFumacaGasLida,
  //   info.fumacaGasEstatisticasIniciadas, info.ultimaAmostraFumacaGas_ms,
  //   info.intervaloParaAtualizacaoDoHistoricoFumacaGas
  // );
  // atualizaEstatisticasSensor(info.vibracaoPainel, info.histVibracaoPainel,
  //   info.menorVibracaoPainelLida, info.maiorVibracaoPainelLida,
  //   info.vibracaoPainelEstatisticasIniciadas, info.ultimaAmostraVibracaoPainel_ms,
  //   info.intervaloParaAtualizacaoDoHistoricoVibracaoPainel
  // );
  atualizaEstatisticasSensor(info.distancia_mm_VL53L0X, info.histDistPorta,
    info.menorDistPortaLida, info.maiorDistPortaLida,
    info.distPortaEstatisticasIniciadas, info.ultimaAmostraDistPorta_ms,
    info.intervaloParaAtualizacaoDoHistoricoDistPorta
  );
  atualizaEstatisticasSensor(info.frequenciaESP32S3, info.histFrequenciaESP32,
    info.menorFrequenciaESP32Lida, info.maiorFrequenciaESP32Lida,
    info.frequenciaESP32EstatisticasIniciadas, info.ultimaAmostraFrequenciaESP32_ms,
    info.intervaloParaAtualizacaoDoHistoricoFrequenciaESP32
  );
    atualizaEstatisticasSensor(info.picoAcel_ADXL_Torno, info.histPicoAcel,
    info.menorPicoAcelLido, info.maiorPicoAcelLido,
    info.picoAcelEstatisticasIniciadas, info.ultimaAmostraPicoAcel_ms,
    info.intervaloParaAtualizacaoDoHistoricoPicoAcel
  );
  atualizaEstatisticasSensor(info.rmsAcel_ADXL_Torno, info.histRmsAcel,
    info.menorRmsAcelLido, info.maiorRmsAcelLido,
    info.rmsAcelEstatisticasIniciadas, info.ultimaAmostraRmsAcel_ms,
    info.intervaloParaAtualizacaoDoHistoricoRmsAcel
  );
  atualizaEstatisticasSensor(info.rmsVel_ADXL_Torno, info.histRmsVel,
    info.menorRmsVelLido, info.maiorRmsVelLido,
    info.rmsVelEstatisticasIniciadas, info.ultimaAmostraRmsVel_ms,
    info.intervaloParaAtualizacaoDoHistoricoRmsVel
  );
  atualizaEstatisticasSensor((float)info.variavelRPM_SensorHALL, info.histRPM,
    info.menorRPMLido, info.maiorRPMLido,
    info.rpmEstatisticasIniciadas, info.ultimaAmostraRPM_ms,
    info.intervaloParaAtualizacaoDoHistoricoRPM
  );
  atualizaEstatisticasSensor(info.temperatura_Termopar, info.histTempTorno,
    info.menorTempTornoLida, info.maiorTempTornoLida,
    info.tempTornoEstatisticasIniciadas, info.ultimaAmostraTempTorno_ms,
    info.intervaloParaAtualizacaoDoHistoricoTempTorno
  );
// --------------------------------------------------- Atualização das Estatisticas dos Sensores para Telas de Monitoramento -----------------------------------------
// -------------------------------------------------- Lógica de Controle: Botões-IHM ---------------------------------------------
  switch(info.controleDeTelaAtual_DisplayPrincipal){
    case ControleTelaInicial:
      if (botaoVerde.clique() || botaoVermelho.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
      } else if (botaoAmarelo.clique()) {
        RainbowInterno = !RainbowInterno;
        RainbowExternos = !RainbowExternos;
      } else if (info.clickEncoderRotativo) {
        info.telaAtual_DisplayPrincipal                    =       info.telaAnterior_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       info.controleDeTelaAnterior_DisplayPrincipal;
      }
      break;
    case ControleMenuPrincipal:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(7) + MenuPrincipal_op1; // variar em 7 telas, apartir do encoder, começando da tela MenuPrincipal_op1
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoVermelho.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case MenuPrincipal_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramento;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + Monitoramento_op1;
            break;
          case MenuPrincipal_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracao;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Configuracao_op1;
            break;
          case MenuPrincipal_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleSobreOProjeto;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + SobreOProjeto_op1;
            break;
          case MenuPrincipal_op4:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadora;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Calculadora_op1;
            break;
          case MenuPrincipal_op5:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleSeguranca; 
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + Seguranca_op1;
            break;
          case MenuPrincipal_op6:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAnaliseStatus;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + AnaliseStatusT1;
            break;
          case MenuPrincipal_op7:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleRedeWIFI;
            info.telaAtual_DisplayPrincipal                    =       RedeWIFI;
            break;
          default:
            break;
        }    
      } else if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      }
      break;
    case ControleMonitoramento:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + Monitoramento_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case Monitoramento_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramentoRedeEletrica;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + MonitoramentoRedeEletrica_op1;
            break;
          case Monitoramento_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramentoPainelEletronico;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + MonitoramentoPainelEletronico_op1;
            break;
          case Monitoramento_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramentoTornoMecanico;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + MonitoramentoTornoMecanico_op1;
            break;
          default:
            break;
        }
      }
      break;
    case ControleMonitoramentoRedeEletrica:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(4) + MonitoramentoRedeEletrica_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramento;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + Monitoramento_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case MonitoramentoRedeEletrica_op1:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoTrifasico; // Corrigir Tela
            break;
          case MonitoramentoRedeEletrica_op2:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoQualidadeEnergia; // Corrigir Tela
            break;
          case MonitoramentoRedeEletrica_op3:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoEstresseAparente; // Corrigir Tela
            break;
          case MonitoramentoRedeEletrica_op4:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(6) + VisaoIndividualRedeEletrica_op1;
            break;
          default:
            break;
        }
      }
      break;
    case ControleVisaoIndividualRedeEletrica:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(6) + VisaoIndividualRedeEletrica_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramentoRedeEletrica;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + MonitoramentoRedeEletrica_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case VisaoIndividualRedeEletrica_op1:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica_op1;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TensaoDaRedeIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualRedeEletrica_op2:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica_op2;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CorrenteDaRedeIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualRedeEletrica_op3:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica_op3;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + PotenciaDaRedeIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualRedeEletrica_op4:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica_op4;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + ConsumoDaRedeIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualRedeEletrica_op5:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica_op5;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + FrequenciaDaRedeIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualRedeEletrica_op6:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica_op6;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + FatorPotenciaDaRedeIndividual_V1; // Corrigir Tela
            break;
          default:
            break;
        }
      }
      break;
    case ControleVisaoIndividualRedeEletrica_op1: // Tensão
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + TensaoDaRedeIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(6) + VisaoIndividualRedeEletrica_op1;
      }
      break;
    case ControleVisaoIndividualRedeEletrica_op2: // Corrente
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + CorrenteDaRedeIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(6) + VisaoIndividualRedeEletrica_op1;
      }
      break;
    case ControleVisaoIndividualRedeEletrica_op3: // Potência
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + PotenciaDaRedeIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(6) + VisaoIndividualRedeEletrica_op1;
      }
      break;
    case ControleVisaoIndividualRedeEletrica_op4: // Consumo
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + ConsumoDaRedeIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(6) + VisaoIndividualRedeEletrica_op1;
      }
      break;
    case ControleVisaoIndividualRedeEletrica_op5: // Frequencia
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + FrequenciaDaRedeIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(6) + VisaoIndividualRedeEletrica_op1;
      }
      break;
    case ControleVisaoIndividualRedeEletrica_op6: // FP
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + FatorPotenciaDaRedeIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualRedeEletrica;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(6) + VisaoIndividualRedeEletrica_op1;
      }
      break;
    case ControlePadrao:
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       info.controleDeTelaAnterior_DisplayPrincipal;
        info.telaAtual_DisplayPrincipal                    =       info.telaAnterior_DisplayPrincipal;
      }
      break;
    case ControleMonitoramentoPainelEletronico:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(4) + MonitoramentoPainelEletronico_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramento;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + Monitoramento_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case MonitoramentoPainelEletronico_op1:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoRiscoDeIncendio; // Corrigir Tela
            break;
          case MonitoramentoPainelEletronico_op2:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoMicroclima; // Corrigir Tela
            break;
          case MonitoramentoPainelEletronico_op3:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoMapadeEntradas; // Corrigir Tela
            break;
          case MonitoramentoPainelEletronico_op4:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1; // Corrigir Tela
            break;
          default:
            break;
        }
      }
      break;
    case ControleVisaoIndividualPainelEletronico:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(12) + VisaoIndividualPainelEletronico_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramentoPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + MonitoramentoPainelEletronico_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case VisaoIndividualPainelEletronico_op1:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op1;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TemperaturaRTCIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op2:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op2;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TemperaturaESP32S3Individual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op3:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op3;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TemperaturaAmbienteIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op4:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op4;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + UmidadeIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op5:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op5;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TensaoDCIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op6:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op6;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CorrenteDCIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op7:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op7;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + PotenciaDCIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op8:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoMapadeEntradas; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op9:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op10:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op11:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op11;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + DistPortaIndividual_V1; // Corrigir Tela
            break;
          case VisaoIndividualPainelEletronico_op12:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico_op12;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + FrequenciaESP32S3_V1; // Corrigir Tela
            break;
          default:
            break;
        }
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op1:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + TemperaturaRTCIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op2:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + TemperaturaESP32S3Individual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op3:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + TemperaturaAmbienteIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op4:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + UmidadeIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op5:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + TensaoDCIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op6:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + CorrenteDCIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op7:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + PotenciaDCIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op11:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + DistPortaIndividual_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleVisaoIndividualPainelEletronico_op12:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + FrequenciaESP32S3_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualPainelEletronico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + VisaoIndividualPainelEletronico_op1;
      }
      break;
    case ControleMonitoramentoTornoMecanico:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(4) + MonitoramentoTornoMecanico_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramento;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + Monitoramento_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case MonitoramentoTornoMecanico_op1:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoOperacaoDeCorte; // Corrigir Tela
            break;
          case MonitoramentoTornoMecanico_op2:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoEsforcoEletromecanico; // Corrigir Tela
            break;
          case MonitoramentoTornoMecanico_op3:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControlePadrao;
            info.telaAtual_DisplayPrincipal                    =       GrupoSaudeMecanica; // Corrigir Tela
            break;
          case MonitoramentoTornoMecanico_op4:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + VisaoIndividualTornoMecanico_op1; // Corrigir Tela
            break;
          default:
            break;
        }
      }
      break;
    case ControleVisaoIndividualTornoMecanico:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(5) + VisaoIndividualTornoMecanico_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMonitoramentoTornoMecanico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + MonitoramentoTornoMecanico_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case VisaoIndividualTornoMecanico_op1:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico_op1;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + RMSAceleracao_V1; // Corrigir Tela
            break;
          case VisaoIndividualTornoMecanico_op2:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico_op2;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + RMSVelocidade_V1; // Corrigir Tela
            break;
          case VisaoIndividualTornoMecanico_op3:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico_op3;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + RPM_V1; // Corrigir Tela
            break;
          case VisaoIndividualTornoMecanico_op4:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico_op4;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TemperaturaTorno_V1; // Corrigir Tela
            break;
          case VisaoIndividualTornoMecanico_op5:
            info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico_op5;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + PicoAceleracao_V1; // Corrigir Tela
            break;
          default:
            break;
        }
      }
      break;
    case ControleVisaoIndividualTornoMecanico_op1:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + RMSAceleracao_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + VisaoIndividualTornoMecanico_op1;
      }
      break;
    case ControleVisaoIndividualTornoMecanico_op2:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + RMSVelocidade_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + VisaoIndividualTornoMecanico_op1;
      }
      break;
    case ControleVisaoIndividualTornoMecanico_op3:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + RPM_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + VisaoIndividualTornoMecanico_op1;
      }
      break;
    case ControleVisaoIndividualTornoMecanico_op4:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + TemperaturaTorno_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + VisaoIndividualTornoMecanico_op1;
      }
      break;
    case ControleVisaoIndividualTornoMecanico_op5:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + PicoAceleracao_V1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleVisaoIndividualTornoMecanico;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + VisaoIndividualTornoMecanico_op1;
      }
      break;
    case ControleConfiguracao:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(4) + Configuracao_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case Configuracao_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioHORA;
            info.telaAtual_DisplayPrincipal                    =       AjustarRelogioHORA;
            break;
          case Configuracao_op2:
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(4) + Configuracao_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
            break;
          case Configuracao_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
            break;
          case Configuracao_op4:
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(4) + Configuracao_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
            break;
          default:
            break;
        }
      }
      break;
    case ControleAjustarRelogioHORA:
      
      ajustarComEncoder(info.formatarHora, 0, 23);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.formatarHora                                  =       0;
        info.formatarMinuto                                =       0;
        info.formatarDia                                   =       0;
        info.formatarMes                                   =       0;
        info.formatarAno                                   =       0;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracao;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Configuracao_op1;
        info.formatarHora = 0;
      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioMINUTO;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioMINUTO;
      }
      break;
    case ControleAjustarRelogioMINUTO:
      
      ajustarComEncoder(info.formatarMinuto, 0, 59);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.formatarHora                                  =       0;
        info.formatarMinuto                                =       0;
        info.formatarDia                                   =       0;
        info.formatarMes                                   =       0;
        info.formatarAno                                   =       0;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioHORA;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioHORA;
        info.formatarMinuto = 0;
      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioDIA;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioDIA;
      }
      break;
    case ControleAjustarRelogioDIA:
      
      ajustarComEncoder(info.formatarDia, 1, 31);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.formatarHora                                  =       0;
        info.formatarMinuto                                =       0;
        info.formatarDia                                   =       0;
        info.formatarMes                                   =       0;
        info.formatarAno                                   =       0;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioMINUTO;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioMINUTO;
        info.formatarDia = 0;
      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioMES;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioMES;
      }
      break;
    case ControleAjustarRelogioMES:
      
      ajustarComEncoder(info.formatarMes, 1, 12);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.formatarHora                                  =       0;
        info.formatarMinuto                                =       0;
        info.formatarDia                                   =       0;
        info.formatarMes                                   =       0;
        info.formatarAno                                   =       0;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioDIA;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioDIA;
        info.formatarMes = 0;
      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioANO;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioANO;
      }
      break;
    case ControleAjustarRelogioANO:
      
      ajustarComEncoder(info.formatarAno, 0, 99);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.formatarHora                                  =       0;
        info.formatarMinuto                                =       0;
        info.formatarDia                                   =       0;
        info.formatarMes                                   =       0;
        info.formatarAno                                   =       0;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleAjustarRelogioMES;
        info.telaAtual_DisplayPrincipal                    =       AjustarRelogioMES;
        info.formatarAno = 0;
      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        if (relogio.ajustarDataHoraManual(
                                  info.formatarAno + 2000, 
                                  info.formatarMes, 
                                  info.formatarDia, 
                                  info.formatarHora, 
                                  info.formatarMinuto, 
                                  0)) {
          info.controleDeTelaAtual_DisplayPrincipal          =       ControleHorarioCorrigido;
          info.telaAtual_DisplayPrincipal                    =       HorarioCorrigido;
        } else {
          info.controleDeTelaAtual_DisplayPrincipal          =       ControleFalhaAoCorrigirHorario;
          info.telaAtual_DisplayPrincipal                    =       FalhaAoCorrigirHorario;
          info.formatarHora                                  =       0;
          info.formatarMinuto                                =       0;
          info.formatarDia                                   =       0;
          info.formatarMes                                   =       0;
          info.formatarAno                                   =       0;
        }
      }
      break;
    case ControleHorarioCorrigido:
      if (botaoAmarelo.clique() || botaoVerde.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracao;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Configuracao_op1;
      }
      break;
    case ControleFalhaAoCorrigirHorario:
      if (botaoAmarelo.clique() || botaoVerde.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracao;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Configuracao_op1;
      }
      break;
      break;
    case ControleConfiguracaoHisterese:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(12) + ConfigHistereseT1_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracao;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Configuracao_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case ConfigHistereseT1_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseTempEsp32S3;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseTempEsp32S3Dis;
            break;
          case ConfigHistereseT1_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseTempRTC;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseTempRTCDis;
            break;
          case ConfigHistereseT1_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseTempPainel;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseTempPainelDis;
            break;
          case ConfigHistereseT1_op4:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseTempTorno;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseTempTornoDis;
            break;
          case ConfigHistereseT2_op1:
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
            break;
          case ConfigHistereseT2_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseUmidadePainel;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseUmidadePainelDis;
            break;
          case ConfigHistereseT2_op3:
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
            break;
          case ConfigHistereseT2_op4:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseVibracaoTorno;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseVibracaoTornoDis;
            break;
          case ConfigHistereseT3_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseTensao;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseTensaoDis;
            break;
          case ConfigHistereseT3_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseCorrente;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseCorrenteDis;
            break;
          case ConfigHistereseT3_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseFP;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseFPDis;
            break;
          case ConfigHistereseT3_op4:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleHistereseFrequencia;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + HistereseFrequenciaDis;
            break;
          default:
            break;
        }
      }
      break;
    case ControleHistereseTempEsp32S3:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseTempEsp32S3Dis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseTempRTC:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseTempRTCDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseTempPainel:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseTempPainelDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseTempTorno:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseTempTornoDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseUmidadePainel:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseUmidadePainelDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseVibracaoTorno:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseVibracaoTornoDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseTensao:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseTensaoDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseCorrente:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseCorrenteDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseFP:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseFPDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleHistereseFrequencia:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + HistereseFrequenciaDis;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleConfiguracaoHisterese;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(12) + ConfigHistereseT1_op1;
      } else if (botaoVerde.clique()) {
            info.telaAnterior_DisplayPrincipal                 =       modularTelas(12) + ConfigHistereseT1_op1;
            info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleAindaNaoDesenvolvido;
            info.telaAtual_DisplayPrincipal                    =       AindaNaoDesenvolvido;
      }
      break;
    case ControleAindaNaoDesenvolvido:
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique() || botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       info.controleDeTelaAnterior_DisplayPrincipal;
        info.telaAtual_DisplayPrincipal                    =       info.telaAnterior_DisplayPrincipal;
      }
      break;
    case ControleSobreOProjeto:

      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(4) + SobreOProjeto_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case SobreOProjeto_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleOsAutores;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + Danilo;
            break;
          case SobreOProjeto_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleOrientadores;
            info.telaAtual_DisplayPrincipal                    =       Orientadores;
            break;
          case SobreOProjeto_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleVersaoFirware;
            info.telaAtual_DisplayPrincipal                    =       VersaoFirmware;
            break;
          case SobreOProjeto_op4:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleSobreOTCC;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + SobreOTCCT1;
            break;
          default:
            break;
        }
      }
      break;
    case ControleOsAutores:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + Danilo;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleSobreOProjeto;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + SobreOProjeto_op1;
      } else if (botaoVerde.clique()) {
        // NADA
      }
      break;
    case ControleOrientadores:
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleSobreOProjeto;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + SobreOProjeto_op1;
      } else if (botaoVerde.clique()) {
        // NADA
      }
      break;
    case ControleVersaoFirware:
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleSobreOProjeto;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + SobreOProjeto_op1;
      } else if (botaoVerde.clique()) {
        // NADA
      }
      break;
    case ControleSobreOTCC:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + SobreOTCCT1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleSobreOProjeto;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + SobreOProjeto_op1;
      } else if (botaoVerde.clique()) {
        // NADA
      }
      break;
    case ControleCalculadora:

      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(4) + Calculadora_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case Calculadora_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculoDeRPM;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeRPM;
            break;
          case Calculadora_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculoDeTempoUsinagem;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem;
            break;
          case Calculadora_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculoDeAnguloDeConicidade;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade;
            break;
          case Calculadora_op4:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleTabelaVc;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TabelaVc_op1;
            break;
          default:
            break;
        }
      }
      break;
    case ControleCalculoDeRPM:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + CalculoDeRPM;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculoRPM_D                                  =       0;
        info.calculoRPM_Vc                                 =       0;
        info.calculoRPM_Resultado                          =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadora;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Calculadora_op1;
        info.calculoRPM_D                                  =       0;
        info.calculoRPM_Vc                                 =       0;
        info.calculoRPM_Resultado                          =       0;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case CalculadoraDeRPM_opNeutro:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeRPM;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + CalculadoraDeRPM_opVC;
            break;
          default:
            break;
        }
      }
      break;
    case ControleCalculadoraDeRPM:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + CalculadoraDeRPM_opVC;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculoRPM_D                                  =       0;
        info.calculoRPM_Vc                                 =       0;
        info.calculoRPM_Resultado                          =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculoDeRPM;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeRPM;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case CalculadoraDeRPM_opVC:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeRPM_VCSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculadoraDeRPM_VCSelec;
            info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;
            break;
          case CalculadoraDeRPM_opD:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeRPM_DSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculadoraDeRPM_DSelec;
            info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;
            break;
          default:
            break;
        }
      }
      break;
    case ControleCalculadoraDeRPM_VCSelec:
      ajustarComEncoder(info.calculoRPM_Vc, 0.1, 999.9);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(2) + CalculadoraDeRPM_opVC;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeRPM;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;
        info.calculoRPM_D                                  =       0;
        info.calculoRPM_Vc                                 =       0;
        info.calculoRPM_Resultado                          =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeRPM;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + CalculadoraDeRPM_opVC;
        info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;

        if (info.calculoRPM_D > 0 || info.calculoRPM_Vc > 0) {
          info.calculoRPM_Resultado = (info.calculoRPM_Vc * 1000.0) / (PI * info.calculoRPM_D);
        } else {
          info.calculoRPM_Resultado = 0;
        }

      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeRPM;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + CalculadoraDeRPM_opVC;
        info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;

        if (info.calculoRPM_D > 0 || info.calculoRPM_Vc > 0) {
          info.calculoRPM_Resultado = (info.calculoRPM_Vc * 1000.0) / (PI * info.calculoRPM_D);
        } else {
          info.calculoRPM_Resultado = 0;
        }

      }
      break;
    case ControleCalculadoraDeRPM_DSelec:
      ajustarComEncoder(info.calculoRPM_D, 0.01, 99.99);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(2) + CalculadoraDeRPM_opVC;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeRPM;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;
        info.calculoRPM_D                                  =       0;
        info.calculoRPM_Vc                                 =       0;
        info.calculoRPM_Resultado                          =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeRPM;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + CalculadoraDeRPM_opVC;
        info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;

        if (info.calculoRPM_D > 0 || info.calculoRPM_Vc > 0) {
          info.calculoRPM_Resultado = (info.calculoRPM_Vc * 1000.0) / (PI * info.calculoRPM_D);
        } else {
          info.calculoRPM_Resultado = 0;
        }

      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeRPM;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + CalculadoraDeRPM_opVC;
        info.posicaoEncoderRotativoAnterior                =       info.posicaoEncoderRotativoAtual;

        if (info.calculoRPM_D > 0 || info.calculoRPM_Vc > 0) {
          info.calculoRPM_Resultado = (info.calculoRPM_Vc * 1000.0) / (PI * info.calculoRPM_D);
        } else {
          info.calculoRPM_Resultado = 0;
        }
      }
      break;
    case ControleCalculoDeTempoUsinagem:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + CalculoDeTempoUsinagem;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculotempoDeUsinagem_L                      =       0;
        info.calculotempoDeUsinagem_RPM                    =       0;
        info.calculotempoDeUsinagem_f                      =       0;
        info.calculotempoDeUsinagem_Resultado              =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadora;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Calculadora_op1;
        info.calculotempoDeUsinagem_L                      =       0;
        info.calculotempoDeUsinagem_RPM                    =       0;
        info.calculotempoDeUsinagem_f                      =       0;
        info.calculotempoDeUsinagem_Resultado              =       0;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case CalculoDeTempoUsinagem_opNeutro:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
            break;
          default:
            break;
        }
      }
      break;

    case ControleCalculadoraDeTempoUsinagem:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculotempoDeUsinagem_L                      =       0;
        info.calculotempoDeUsinagem_RPM                    =       0;
        info.calculotempoDeUsinagem_f                      =       0;
        info.calculotempoDeUsinagem_Resultado              =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculoDeTempoUsinagem;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case CalculoDeTempoUsinagem_opL:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem_LSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculoDeTempoUsinagem_LSelec;
            break;
          case CalculoDeTempoUsinagem_opRPM:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem_RPMSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculoDeTempoUsinagem_RPMSelec;
            break;
          case CalculoDeTempoUsinagem_opf:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem_fSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculoDeTempoUsinagem_fSelec;
            break;
          default:
            break;
        }
      }
      break;
    case ControleCalculadoraDeTempoUsinagem_LSelec:
      ajustarComEncoder(info.calculotempoDeUsinagem_L, 0.1, 999.9);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeTempoUsinagem;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculotempoDeUsinagem_L                      =       0;
        info.calculotempoDeUsinagem_RPM                    =       0;
        info.calculotempoDeUsinagem_f                      =       0;
        info.calculotempoDeUsinagem_Resultado              =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.calculotempoDeUsinagem_Resultado = ((info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f) < 0.01) ? 0.0 : info.calculotempoDeUsinagem_L / (info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f);

      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.calculotempoDeUsinagem_Resultado = ((info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f) < 0.01) ? 0.0 : info.calculotempoDeUsinagem_L / (info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f);
      }

      break;
    case ControleCalculadoraDeTempoUsinagem_RPMSelec:
      ajustarComEncoder(info.calculotempoDeUsinagem_RPM, 1, 99999);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeTempoUsinagem;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculotempoDeUsinagem_L                      =       0;
        info.calculotempoDeUsinagem_RPM                    =       0;
        info.calculotempoDeUsinagem_f                      =       0;
        info.calculotempoDeUsinagem_Resultado              =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.calculotempoDeUsinagem_Resultado = ((info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f) < 0.01) ? 0.0 : info.calculotempoDeUsinagem_L / (info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f);

      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.calculotempoDeUsinagem_Resultado = ((info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f) < 0.01) ? 0.0 : info.calculotempoDeUsinagem_L / (info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f);
      }
      break;
    case ControleCalculadoraDeTempoUsinagem_fSelec:
      ajustarComEncoder(info.calculotempoDeUsinagem_f, 0.01, 9.99);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeTempoUsinagem;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculotempoDeUsinagem_L                      =       0;
        info.calculotempoDeUsinagem_RPM                    =       0;
        info.calculotempoDeUsinagem_f                      =       0;
        info.calculotempoDeUsinagem_Resultado              =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.calculotempoDeUsinagem_Resultado = ((info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f) < 0.01) ? 0.0 : info.calculotempoDeUsinagem_L / (info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f);

      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeTempoUsinagem;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeTempoUsinagem_opL;
        info.calculotempoDeUsinagem_Resultado = ((info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f) < 0.01) ? 0.0 : info.calculotempoDeUsinagem_L / (info.calculotempoDeUsinagem_RPM * info.calculotempoDeUsinagem_f);
      }
      break;

    case ControleCalculoDeAnguloDeConicidade:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + CalculoDeAnguloDeConicidade;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculoDeAnguloDeConicidade_D                 =       0;
        info.calculoDeAnguloDeConicidade_d                 =       0;
        info.calculoDeAnguloDeConicidade_L                 =       0;
        info.calculoDeAnguloDeConicidade_Resultado         =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadora;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Calculadora_op1;
        info.calculoDeAnguloDeConicidade_D                 =       0;
        info.calculoDeAnguloDeConicidade_d                 =       0;
        info.calculoDeAnguloDeConicidade_L                 =       0;
        info.calculoDeAnguloDeConicidade_Resultado         =       0;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case CalculoDeAnguloDeConicidade_opNeutro:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade_opL;
            break;
          default:
            break;
        }
      }
      break;
    case ControleCalculadoraDeAnguloDeConicidade:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculoDeAnguloDeConicidade_D                 =       0;
        info.calculoDeAnguloDeConicidade_d                 =       0;
        info.calculoDeAnguloDeConicidade_L                 =       0;
        info.calculoDeAnguloDeConicidade_Resultado         =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculoDeAnguloDeConicidade;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case CalculoDeAnguloDeConicidade_opD:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade_DSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculoDeAnguloDeConicidade_DSelec;
            break;
          case CalculoDeAnguloDeConicidade_opd:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade_dSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculoDeAnguloDeConicidade_dSelec;
            break;
          case CalculoDeAnguloDeConicidade_opL:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade_LSelec;
            info.telaAtual_DisplayPrincipal                    =       CalculoDeAnguloDeConicidade_LSelec;
            break;
          default:
            break;
        }
      }

      break;
    case ControleCalculadoraDeAnguloDeConicidade_DSelec:
      ajustarComEncoder(info.calculoDeAnguloDeConicidade_D, 0.01, 999.99);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeAnguloDeConicidade;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculoDeAnguloDeConicidade_D                 =       0;
        info.calculoDeAnguloDeConicidade_d                 =       0;
        info.calculoDeAnguloDeConicidade_L                 =       0;
        info.calculoDeAnguloDeConicidade_Resultado         =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        if (info.calculoDeAnguloDeConicidade_L >= 0.1){
          info.calculoDeAnguloDeConicidade_Resultado = atan((info.calculoDeAnguloDeConicidade_D - info.calculoDeAnguloDeConicidade_d) / (2.0 * info.calculoDeAnguloDeConicidade_L)) * (180.0 / PI);
        }

      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        if (info.calculoDeAnguloDeConicidade_L >= 0.1){
          info.calculoDeAnguloDeConicidade_Resultado = atan((info.calculoDeAnguloDeConicidade_D - info.calculoDeAnguloDeConicidade_d) / (2.0 * info.calculoDeAnguloDeConicidade_L)) * (180.0 / PI);
        }
      }
      break;
    case ControleCalculadoraDeAnguloDeConicidade_dSelec:
      ajustarComEncoder(info.calculoDeAnguloDeConicidade_d, 0.01, 999.99);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeAnguloDeConicidade;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculoDeAnguloDeConicidade_D                 =       0;
        info.calculoDeAnguloDeConicidade_d                 =       0;
        info.calculoDeAnguloDeConicidade_L                 =       0;
        info.calculoDeAnguloDeConicidade_Resultado         =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        if (info.calculoDeAnguloDeConicidade_L >= 0.1){
          info.calculoDeAnguloDeConicidade_Resultado = atan((info.calculoDeAnguloDeConicidade_D - info.calculoDeAnguloDeConicidade_d) / (2.0 * info.calculoDeAnguloDeConicidade_L)) * (180.0 / PI);
        }
      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        if (info.calculoDeAnguloDeConicidade_L >= 0.1){
          info.calculoDeAnguloDeConicidade_Resultado = atan((info.calculoDeAnguloDeConicidade_D - info.calculoDeAnguloDeConicidade_d) / (2.0 * info.calculoDeAnguloDeConicidade_L)) * (180.0 / PI);
        }
      }
      break;
    case ControleCalculadoraDeAnguloDeConicidade_LSelec:
      ajustarComEncoder(info.calculoDeAnguloDeConicidade_L, 0.01, 999.99);

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        info.controleDeTelaAnterior_DisplayPrincipal       =       ControleCalculadoraDeAnguloDeConicidade;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
        info.calculoDeAnguloDeConicidade_D                 =       0;
        info.calculoDeAnguloDeConicidade_d                 =       0;
        info.calculoDeAnguloDeConicidade_L                 =       0;
        info.calculoDeAnguloDeConicidade_Resultado         =       0;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        if (info.calculoDeAnguloDeConicidade_L >= 0.1){
          info.calculoDeAnguloDeConicidade_Resultado = atan((info.calculoDeAnguloDeConicidade_D - info.calculoDeAnguloDeConicidade_d) / (2.0 * info.calculoDeAnguloDeConicidade_L)) * (180.0 / PI);
        }
      } else if (botaoVerde.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadoraDeAnguloDeConicidade;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + CalculoDeAnguloDeConicidade_opD;
        if (info.calculoDeAnguloDeConicidade_L >= 0.1){
          info.calculoDeAnguloDeConicidade_Resultado = atan((info.calculoDeAnguloDeConicidade_D - info.calculoDeAnguloDeConicidade_d) / (2.0 * info.calculoDeAnguloDeConicidade_L)) * (180.0 / PI);
        }
      }
      break;
    case ControleTabelaVc:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(3) + TabelaVc_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleCalculadora;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(4) + Calculadora_op1;

      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case TabelaVc_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleTabelaVc_op1;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + TabelaVc_AcoRapidoT1;
            break;
          case TabelaVc_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleTabelaVc_op2;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + TabelaVc_MetalDuroDesbasteT1;
            break;
          case TabelaVc_op3:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleTabelaVc_op3;
            info.telaAtual_DisplayPrincipal                    =       modularTelas(5) + TabelaVc_MetalDuroAcabamentoT1;
            break;
          default:
            break;
        }
      }
      break;
    case ControleTabelaVc_op1:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(5) + TabelaVc_AcoRapidoT1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTabelaVc;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TabelaVc_op1;

      }
      break;
    case ControleTabelaVc_op2:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(5) + TabelaVc_MetalDuroDesbasteT1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTabelaVc;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TabelaVc_op1;

      }
      break;
    case ControleTabelaVc_op3:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(5) + TabelaVc_MetalDuroAcabamentoT1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }

      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;

      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTabelaVc;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(3) + TabelaVc_op1;

      }
      break;
    case ControleSeguranca:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(2) + Seguranca_op1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;
      } else if (botaoVerde.clique()) {
        switch(info.telaAtual_DisplayPrincipal) {
          case Seguranca_op1:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleUltimasFalhas;
            info.telaAtual_DisplayPrincipal                    =       UltimasFalhas;
            break;
          case Seguranca_op2:
            info.controleDeTelaAtual_DisplayPrincipal          =       ControleSegurancaCartaoSD;
            info.telaAtual_DisplayPrincipal                    =       SegurancaCartaoSD;
            break;
          default:
            break;
        }
      }
      break;
    case ControleSegurancaCartaoSD:
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleSeguranca;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + Seguranca_op1;
      }
      break;
    case ControleUltimasFalhas:
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleSeguranca;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(2) + Seguranca_op1;
      }
      break;
    case ControleAnaliseStatus:
      if (info.posicaoEncoderRotativoAtual != info.posicaoEncoderRotativoAnterior) {
        info.telaAtual_DisplayPrincipal = modularTelas(4) + AnaliseStatusT1;
        info.posicaoEncoderRotativoAnterior = info.posicaoEncoderRotativoAtual;
      }
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;
      } else if (botaoVerde.clique()) {
        
      }
      break;
    case ControleRedeWIFI:
      if (botaoAmarelo.clique()) {
        info.telaAnterior_DisplayPrincipal                 =       info.telaAtual_DisplayPrincipal;
        info.controleDeTelaAnterior_DisplayPrincipal       =       info.controleDeTelaAtual_DisplayPrincipal;
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleTelaInicial;
        info.telaAtual_DisplayPrincipal                    =       TelaInicial;
      } else if (botaoVermelho.clique()) {
        info.controleDeTelaAtual_DisplayPrincipal          =       ControleMenuPrincipal;
        info.telaAtual_DisplayPrincipal                    =       modularTelas(7) + MenuPrincipal_op1;
      } else if (botaoVerde.clique()) {
        // NADA
      }
      break;
    default:
      break;
  }
// -------------------------------------------------- Lógica de Controle: Botões-IHM ---------------------------------------------
}