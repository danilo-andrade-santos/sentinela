#pragma once
#include <Arduino.h>

extern const char caracteres[36];

enum Telas {
  TelaInicial,
  MenuPrincipal_op1,
  MenuPrincipal_op2,
  MenuPrincipal_op3,
  MenuPrincipal_op4,
  MenuPrincipal_op5,
  MenuPrincipal_op6,
  MenuPrincipal_op7,
  TelaSenhaDeAcessoC1,
  TelaSenhaDeAcessoC2,
  TelaSenhaDeAcessoC3,
  TelaSenhaDeAcessoC4,
  TelaSenhaDeAcessoC5,
  TelaSenhaDeAcessoC6,
  AcessoNegado,
  AcessoConcedido,

  Configuracao_op1,
  Configuracao_op2,
  Configuracao_op3,
  Configuracao_op4,

  AjustarRelogioHORA,
  AjustarRelogioMINUTO,
  AjustarRelogioDIA,
  AjustarRelogioMES,
  AjustarRelogioANO,
  HorarioCorrigido,
  FalhaAoCorrigirHorario,

  AjustarEncoderGiro,
  AjustarEncoderPPA,
  AjustarEncoderGiroPiscante,
  AjustarEncoderPPAPiscante,
  
  AtualizacaoSD,
  AtualizacaoSDPiscante,

  SobreOProjeto_op1,
  SobreOProjeto_op2,
  SobreOProjeto_op3,
  SobreOProjeto_op4,

  Orientadores,

  Danilo,
  Gabriel,
  Livia,

  VersaoFirmware,

  SobreOTCCT1,
  SobreOTCCT2,
  SobreOTCCT3,

  RedeWIFI,
  
  ConfigHistereseT1_op1,
  ConfigHistereseT1_op2,
  ConfigHistereseT1_op3,
  ConfigHistereseT1_op4,
  ConfigHistereseT2_op1,
  ConfigHistereseT2_op2,
  ConfigHistereseT2_op3,
  ConfigHistereseT2_op4,
  ConfigHistereseT3_op1,
  ConfigHistereseT3_op2,
  ConfigHistereseT3_op3,
  ConfigHistereseT3_op4,

  HistereseTempEsp32S3Dis,
  HistereseTempEsp32S3Ret,
  HistereseTempEsp32S3DisPiscando,
  HistereseTempEsp32S3RetPiscando,

  HistereseTempRTCDis,
  HistereseTempRTCRet,
  HistereseTempRTCDisPiscando,
  HistereseTempRTCRetPiscando,

  HistereseTempPainelDis,
  HistereseTempPainelRet,
  HistereseTempPainelDisPiscando,
  HistereseTempPainelRetPiscando,

  HistereseTempTornoDis,
  HistereseTempTornoRet,
  HistereseTempTornoDisPiscando,
  HistereseTempTornoRetPiscando,

  HistereseFumacaEGasDis,
  HistereseFumacaEGasRet,
  HistereseFumacaEGasDisPiscando,
  HistereseFumacaEGasRetPiscando,

  HistereseUmidadePainelDis,
  HistereseUmidadePainelRet,
  HistereseUmidadePainelDisPiscando,
  HistereseUmidadePainelRetPiscando,

  HistereseVibracaoPainelDis,
  HistereseVibracaoPainelRet,
  HistereseVibracaoPainelDisPiscando,
  HistereseVibracaoPainelRetPiscando,

  HistereseVibracaoTornoDis,
  HistereseVibracaoTornoRet,
  HistereseVibracaoTornoDisPiscando,
  HistereseVibracaoTornoRetPiscando,

  HistereseTensaoDis,
  HistereseTensaoRet,
  HistereseTensaoDisPiscando,
  HistereseTensaoRetPiscando,

  HistereseCorrenteDis,
  HistereseCorrenteRet,
  HistereseCorrenteDisPiscando,
  HistereseCorrenteRetPiscando,

  HistereseFPDis,
  HistereseFPRet,
  HistereseFPDisPiscando,
  HistereseFPRetPiscando,

  HistereseFrequenciaDis,
  HistereseFrequenciaRet,
  HistereseFrequenciaDisPiscando,
  HistereseFrequenciaRetPiscando,

  Calculadora_op1,
  Calculadora_op2,
  Calculadora_op3,
  Calculadora_op4,

  CalculoDeRPM,
  CalculadoraDeRPM_opNeutro,
  CalculadoraDeRPM_NomeVariaveis,
  CalculadoraDeRPM_opVC,
  CalculadoraDeRPM_opD,
  CalculadoraDeRPM_VCSelec,
  CalculadoraDeRPM_DSelec,

  CalculoDeTempoUsinagem,
  CalculoDeTempoUsinagem_opNeutro,
  CalculoDeTempoUsinagem_NomeVariaveis,
  CalculoDeTempoUsinagem_opL,
  CalculoDeTempoUsinagem_opRPM,
  CalculoDeTempoUsinagem_opf,
  CalculoDeTempoUsinagem_LSelec,
  CalculoDeTempoUsinagem_RPMSelec,
  CalculoDeTempoUsinagem_fSelec,

  CalculoDeAnguloDeConicidade,
  CalculoDeAnguloDeConicidade_opNeutro,
  CalculoDeAnguloDeConicidade_NomeVariaveis,
  CalculoDeAnguloDeConicidade_opD,
  CalculoDeAnguloDeConicidade_opd,
  CalculoDeAnguloDeConicidade_opL,
  CalculoDeAnguloDeConicidade_DSelec,
  CalculoDeAnguloDeConicidade_dSelec,
  CalculoDeAnguloDeConicidade_LSelec,

  TabelaVc_op1,
  TabelaVc_op2,
  TabelaVc_op3,

  TabelaVc_AcoRapidoT1,
  TabelaVc_AcoRapidoT2,
  TabelaVc_AcoRapidoT3,
  TabelaVc_AcoRapidoT4,
  TabelaVc_AcoRapidoT5,
  TabelaVc_MetalDuroDesbasteT1,
  TabelaVc_MetalDuroDesbasteT2,
  TabelaVc_MetalDuroDesbasteT3,
  TabelaVc_MetalDuroDesbasteT4,
  TabelaVc_MetalDuroDesbasteT5,
  TabelaVc_MetalDuroAcabamentoT1,
  TabelaVc_MetalDuroAcabamentoT2,
  TabelaVc_MetalDuroAcabamentoT3,
  TabelaVc_MetalDuroAcabamentoT4,
  TabelaVc_MetalDuroAcabamentoT5,

  AnaliseStatusT1,
  AnaliseStatusT2,
  AnaliseStatusT3,
  AnaliseStatusT4,

  Seguranca_op1,
  Seguranca_op2,
  Seguranca_op3,

  LimitesT1,
  LimitesT2,
  LimitesT3,
  LimitesT4,

  SegurancaCartaoSD,
  UltimasFalhas,

  Monitoramento_op1,
  Monitoramento_op2,
  Monitoramento_op3,

  AindaNaoDesenvolvido,

  MonitoramentoRedeEletrica_op1,
  MonitoramentoRedeEletrica_op2,
  MonitoramentoRedeEletrica_op3,
  MonitoramentoRedeEletrica_op4,

  MonitoramentoPainelEletronico_op1,
  MonitoramentoPainelEletronico_op2,
  MonitoramentoPainelEletronico_op3,
  MonitoramentoPainelEletronico_op4,

  MonitoramentoTornoMecanico_op1,
  MonitoramentoTornoMecanico_op2,
  MonitoramentoTornoMecanico_op3,
  MonitoramentoTornoMecanico_op4,

  VisaoIndividualRedeEletrica_op1,
  VisaoIndividualRedeEletrica_op2,
  VisaoIndividualRedeEletrica_op3,
  VisaoIndividualRedeEletrica_op4,
  VisaoIndividualRedeEletrica_op5,
  VisaoIndividualRedeEletrica_op6,

  TensaoDaRedeIndividual_V1,
  TensaoDaRedeIndividual_V2,
  TensaoDaRedeIndividual_V3,

  CorrenteDaRedeIndividual_V1,
  CorrenteDaRedeIndividual_V2,
  CorrenteDaRedeIndividual_V3,

  FatorPotenciaDaRedeIndividual_V1,
  FatorPotenciaDaRedeIndividual_V2,
  FatorPotenciaDaRedeIndividual_V3,

  FrequenciaDaRedeIndividual_V1,
  FrequenciaDaRedeIndividual_V2,
  FrequenciaDaRedeIndividual_V3,

  PotenciaDaRedeIndividual_V1,
  PotenciaDaRedeIndividual_V2,
  PotenciaDaRedeIndividual_V3,

  ConsumoDaRedeIndividual_V1,
  ConsumoDaRedeIndividual_V2,
  ConsumoDaRedeIndividual_V3,

  VisaoIndividualPainelEletronico_op1, // Temperatura RTC
  VisaoIndividualPainelEletronico_op2, // Temperatura ESP32-S3
  VisaoIndividualPainelEletronico_op3, // Temperatura Ambiente
  VisaoIndividualPainelEletronico_op4, // Umidade
  VisaoIndividualPainelEletronico_op5, // Tensão DC
  VisaoIndividualPainelEletronico_op6, // Corrente DC
  VisaoIndividualPainelEletronico_op7, // Potencia DC
  VisaoIndividualPainelEletronico_op8, // Contatores
  VisaoIndividualPainelEletronico_op9, // Fumaça e Gás
  VisaoIndividualPainelEletronico_op10, // Vibração
  VisaoIndividualPainelEletronico_op11, // Distancia da Porta do Painel
  VisaoIndividualPainelEletronico_op12, // Frequencia ESP32-S3

  TemperaturaRTCIndividual_V1,
  TemperaturaRTCIndividual_V2,
  TemperaturaRTCIndividual_V3,

  TemperaturaESP32S3Individual_V1,
  TemperaturaESP32S3Individual_V2,
  TemperaturaESP32S3Individual_V3,

  TemperaturaAmbienteIndividual_V1,
  TemperaturaAmbienteIndividual_V2,
  TemperaturaAmbienteIndividual_V3,

  UmidadeIndividual_V1,
  UmidadeIndividual_V2,
  UmidadeIndividual_V3,

  TensaoDCIndividual_V1,
  TensaoDCIndividual_V2,
  TensaoDCIndividual_V3,

  CorrenteDCIndividual_V1,
  CorrenteDCIndividual_V2,
  CorrenteDCIndividual_V3,

  PotenciaDCIndividual_V1,
  PotenciaDCIndividual_V2,
  PotenciaDCIndividual_V3,

  Contatores_VUnico,

  FumacaEGasIndividual_V1,
  FumacaEGasIndividual_V2,
  FumacaEGasIndividual_V3,

  VibracaoPainel_V1,
  VibracaoPainel_V2,
  VibracaoPainel_V3,

  DistPortaIndividual_V1,
  DistPortaIndividual_V2,
  DistPortaIndividual_V3,

  FrequenciaESP32S3_V1,
  FrequenciaESP32S3_V2,
  FrequenciaESP32S3_V3,

  VisaoIndividualTornoMecanico_op1,
  VisaoIndividualTornoMecanico_op2,
  VisaoIndividualTornoMecanico_op3,
  VisaoIndividualTornoMecanico_op4,
  VisaoIndividualTornoMecanico_op5,

  PicoAceleracao_V1,
  PicoAceleracao_V2,
  PicoAceleracao_V3,

  RMSAceleracao_V1,
  RMSAceleracao_V2,
  RMSAceleracao_V3,

  RMSVelocidade_V1,
  RMSVelocidade_V2,
  RMSVelocidade_V3,

  RPM_V1,
  RPM_V2,
  RPM_V3,

  TemperaturaTorno_V1,
  TemperaturaTorno_V2,
  TemperaturaTorno_V3,

  GrupoTrifasico,
  GrupoQualidadeEnergia,
  GrupoEstresseAparente,
  GrupoRiscoDeIncendio,
  GrupoMicroclima,
  GrupoMapadeEntradas,
  GrupoOperacaoDeCorte,
  GrupoEsforcoEletromecanico,
  GrupoSaudeMecanica,
};

enum ControleDeTelas {

  ControleTelaInicial,
  ControleMenuPrincipal,
  ControleTelaSenhaDeAcesso,
  ControleAcessoNegado,
  ControleAcessoConcedido,

  ControleMonitoramento,
  ControleConfiguracao,
  ControleRedeWIFI,
  ControleSobreOProjeto,
  ControleCalculadora,
  ControleSeguranca,
  ControleAnaliseStatus,

  ControleOsAutores,
  ControleOrientadores,
  ControleVersaoFirware,
  ControleSobreOTCC,

  ControleCalculoDeRPM,
  ControleCalculoDeTempoUsinagem,
  ControleCalculoDeAnguloDeConicidade,
  ControleTabelaVc,

  ControleCalculadoraDeRPM,
  ControleCalculadoraDeRPM_VCSelec,
  ControleCalculadoraDeRPM_DSelec,

  ControleCalculadoraDeTempoUsinagem,
  ControleCalculadoraDeTempoUsinagem_LSelec,
  ControleCalculadoraDeTempoUsinagem_RPMSelec,
  ControleCalculadoraDeTempoUsinagem_fSelec,

  ControleCalculadoraDeAnguloDeConicidade,
  ControleCalculadoraDeAnguloDeConicidade_DSelec,
  ControleCalculadoraDeAnguloDeConicidade_dSelec,
  ControleCalculadoraDeAnguloDeConicidade_LSelec,

  ControleTabelaVc_op1,
  ControleTabelaVc_op2,
  ControleTabelaVc_op3,

  ControleAjustarRelogioHORA,
  ControleAjustarRelogioMINUTO,
  ControleAjustarRelogioDIA,
  ControleAjustarRelogioMES,
  ControleAjustarRelogioANO,
  ControleHorarioCorrigido,
  ControleFalhaAoCorrigirHorario,
  ControleAjustarEncoder,
  ControleConfiguracaoHisterese,
  ControleAtualizacaoSD,

  ControleAindaNaoDesenvolvido,

  ControleHistereseTempEsp32S3,
  ControleHistereseTempRTC,
  ControleHistereseTempPainel,
  ControleHistereseTempTorno,
  ControleHistereseUmidadePainel,
  ControleHistereseVibracaoTorno,
  ControleHistereseTensao,
  ControleHistereseCorrente,
  ControleHistereseFP,
  ControleHistereseFrequencia,

  ControleSegurancaCartaoSD,
  ControleUltimasFalhas,

  ControleMonitoramentoRedeEletrica,
  ControleMonitoramentoPainelEletronico,
  ControleMonitoramentoTornoMecanico,

  ControlePadrao,

  ControleVisaoIndividualRedeEletrica,
  ControleVisaoIndividualRedeEletrica_op1, // Tensão da Rede
  ControleVisaoIndividualRedeEletrica_op2, // Corrente da Rede
  ControleVisaoIndividualRedeEletrica_op3, // Potência
  ControleVisaoIndividualRedeEletrica_op4, // Consumo
  ControleVisaoIndividualRedeEletrica_op5, // Frequencia
  ControleVisaoIndividualRedeEletrica_op6, // FP

  ControleVisaoIndividualPainelEletronico,
  ControleVisaoIndividualPainelEletronico_op1, // 
  ControleVisaoIndividualPainelEletronico_op2, // 
  ControleVisaoIndividualPainelEletronico_op3, // 
  ControleVisaoIndividualPainelEletronico_op4, // 
  ControleVisaoIndividualPainelEletronico_op5, // 
  ControleVisaoIndividualPainelEletronico_op6, // 
  ControleVisaoIndividualPainelEletronico_op7, // 
  ControleVisaoIndividualPainelEletronico_op8, // 
  ControleVisaoIndividualPainelEletronico_op9, // 
  ControleVisaoIndividualPainelEletronico_op10, // 
  ControleVisaoIndividualPainelEletronico_op11, // 
  ControleVisaoIndividualPainelEletronico_op12, // 

  ControleVisaoIndividualTornoMecanico,
  ControleVisaoIndividualTornoMecanico_op1,
  ControleVisaoIndividualTornoMecanico_op2,
  ControleVisaoIndividualTornoMecanico_op3,
  ControleVisaoIndividualTornoMecanico_op4,
  ControleVisaoIndividualTornoMecanico_op5,
};

struct configTorno { 
  float temperaturaESP32S3;
  uint32_t frequenciaESP32S3;
  int telaAtual_DisplayPrincipal;
  int telaAnterior_DisplayPrincipal;
  int controleDeTelaAtual_DisplayPrincipal;
  int controleDeTelaAnterior_DisplayPrincipal;
  bool estadoContatores[4];
  int posicaoEncoderRotativoAtual;
  int posicaoEncoderRotativoAnterior;
  bool clickEncoderRotativo;
  // SensorLed meusSensores[10]; // Também é parte da Estrutura de informações do Projeto
  // bool estadoInterruptores[8]; // Também é parte da Estrutura de informações do Projeto
  String dataFormatada_RTC;
  String horaFormatada_RTC;
  String diaDaSemana_RTC;
  float temperaturaInterna_RTC;
  float variavelX_ADXL_Painel;
  float variavelY_ADXL_Painel;
  float variavelZ_ADXL_Painel;
  float picoAcel_ADXL_Painel;
  float rmsAcel_ADXL_Painel;
  float rmsVel_ADXL_Painel;
  float variavelX_ADXL_Torno;
  float variavelY_ADXL_Torno;
  float variavelZ_ADXL_Torno;
  float picoAcel_ADXL_Torno;
  float rmsAcel_ADXL_Torno;
  float rmsVel_ADXL_Torno;
  float variavelTemperatura_DHT11;
  float variavelUmidade_DHT11;
  int variavelRPM_SensorHALL;
  // Para Possibilidade de Existência de um segundo Sensor de Efeito Hall adicionar aqui também
  float ppmFumaca_FC22;
  int valorAnalog_FC22;
  float porcento_FC22;
  uint16_t distancia_mm_VL53L0X;
  float variavelTensao_ZMPT_RS;
  float tensaoRMS_ZMPT_RS;
  float variavelTensao_ZMPT_ST;
  float tensaoRMS_ZMPT_ST;
  float temperatura_Termopar;
  String senhaAcesso;
  char L1[2];
  char L2[2];
  char L3[2];
  char L4[2];
  char N1[2];
  char N2[2];
  int tentativas;
  int formatarHora;
  int formatarMinuto;
  int formatarSegundo;
  int formatarDia;
  int formatarMes;
  int formatarAno;
  uint16_t tempoDeEsperaSenha; // tempoDeEsperaSenha não pode passar de 999 segundos
  uint8_t pulsosPorAcaoEncoder;
  bool direcaoDeGiroEncoder;
  unsigned long intervaloSD;
  float tensao_PZEM004T;
  float corrente_PZEM004T;
  float potencia_PZEM004T;
  float consumo_PZEM004T;
  float frequencia_PZEM004T;
  float fp_PZEM004T;
  const char* nomeRedeWifi;
  const char* senhaRedeWifi;
  char ipRedeWifi[16];     // "192.168.4.1" cabe com folga ipRedeWifi;
  float sinalRedeWifi;
  float histereseTempEsp;
  float histereseTempRTC;
  float histereseTempPainel;
  float histereseTempTorno;
  float histereseFumacaEGas;
  float histereseUmidadePainel;
  float histereseVibracaoPainel;
  float histereseVibracaoTorno;
  float histereseTensao;
  float histereseCorrente;
  float histereseFP;
  float histereseFrequencia;
  float limiteTempEsp;
  float limiteTempRTC;
  float limiteTempPainel;
  float limiteTempTorno;
  float limiteFumacaEGas;
  float limiteUmidadePainel;
  float limiteVibracaoPainel;
  float limiteVibracaoTorno;
  float limiteTensao;
  float limiteCorrente;
  float limiteFP;
  float limiteFrequencia;
  float calculoRPM_Vc;
  float calculoRPM_D;
  float calculoRPM_Resultado;
  float calculotempoDeUsinagem_L;
  float calculotempoDeUsinagem_RPM;
  float calculotempoDeUsinagem_f;
  float calculotempoDeUsinagem_Resultado;
  float calculoDeAnguloDeConicidade_D;
  float calculoDeAnguloDeConicidade_d;
  float calculoDeAnguloDeConicidade_L;
  float calculoDeAnguloDeConicidade_Resultado;
  uint8_t statusRTC; // todos abaixo fazem parte da apresentação que o Display Principal Faz
  uint8_t statusZMPT_RS; //
  uint8_t statusZMPT_ST; //
  uint8_t statusPZEM004T; //
  uint8_t statusTermopar; //
  uint8_t statusMicroSD; //
  uint8_t statusVL53L0X; //
  uint8_t statusADXL_Torno; //
  uint8_t statusADXL_Painel; //
  uint8_t statusDHT11; //
  uint8_t statusFC22;
  uint8_t statusSensorHALL; //
  uint8_t statusWIFI; //
  uint8_t statusINA219; //
  const uint8_t correnteNominal; //
  int tamanhoSD;
  int espacoLivreSD;
  uint8_t statusEspecificoSD;
  uint8_t ultimosErros[4];
  String horarioDosUltimosErros[4];
  bool statusSimplesRedeEletrica;
  bool statusSimplesPainel;
  bool statusSimplesTorno;

  float vTensaoBarramento_INA219;
  float vTensaoShunt_INA219;
  float vTensaoCarga_INA219;
  float vCorrente_INA219;
  float vPotencia_INA219;

  float maiorTensaoLida;
  float menorTensaoLida;
  float histTensoes[128];
  bool tensaoEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoTensoes;
  unsigned long ultimaAmostraTensao_ms;

  float maiorCorrenteLida;
  float menorCorrenteLida;
  float histCorrentes[128];
  bool correnteEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoCorrentes;
  unsigned long ultimaAmostraCorrente_ms;

  float maiorFrequenciaLida;
  float menorFrequenciaLida;
  float histFrequencias[128];
  bool frequenciaEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoFrequencias;
  unsigned long ultimaAmostraFrequencia_ms;

  float maiorFPLido;
  float menorFPLido;
  float histFP[128];
  bool FPEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoFP;
  unsigned long ultimaAmostraFP_ms;

  float maiorPotenciaLida;
  float menorPotenciaLida;
  float histPotencias[128];
  bool potenciaEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoPotencia;
  unsigned long ultimaAmostraPotencia_ms;

  float maiorConsumoLido;
  float menorConsumoLido;
  float histConsumos[128];
  bool consumoEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoConsumo;
  unsigned long ultimaAmostraConsumo_ms;

  // ---------- Temperatura RTC ----------
  float maiorTempRTCLida;
  float menorTempRTCLida;
  float histTempRTC[128];
  bool tempRTCEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoTempRTC;
  unsigned long ultimaAmostraTempRTC_ms;

  // ---------- Temperatura ESP32-S3 ----------
  float maiorTempESP32Lida;
  float menorTempESP32Lida;
  float histTempESP32[128];
  bool tempESP32EstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoTempESP32;
  unsigned long ultimaAmostraTempESP32_ms;

  // ---------- Temperatura Ambiente ----------
  float maiorTempAmbienteLida;
  float menorTempAmbienteLida;
  float histTempAmbiente[128];
  bool tempAmbienteEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoTempAmbiente;
  unsigned long ultimaAmostraTempAmbiente_ms;

  // ---------- Umidade ----------
  float maiorUmidadeLida;
  float menorUmidadeLida;
  float histUmidade[128];
  bool umidadeEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoUmidade;
  unsigned long ultimaAmostraUmidade_ms;

  // ---------- Tensão DC ----------
  float maiorTensaoDCLida;
  float menorTensaoDCLida;
  float histTensoesDC[128];
  bool tensaoDCEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoTensoesDC;
  unsigned long ultimaAmostraTensaoDC_ms;

  // ---------- Corrente DC ----------
  float maiorCorrenteDCLida;
  float menorCorrenteDCLida;
  float histCorrentesDC[128];
  bool correnteDCEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoCorrentesDC;
  unsigned long ultimaAmostraCorrenteDC_ms;

  // ---------- Potência DC ----------
  float maiorPotenciaDCLida;
  float menorPotenciaDCLida;
  float histPotenciasDC[128];
  bool potenciaDCEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoPotenciasDC;
  unsigned long ultimaAmostraPotenciaDC_ms;

  // ---------- Fumaça e Gás ----------
  float maiorFumacaGasLida;
  float menorFumacaGasLida;
  float histFumacaGas[128];
  bool fumacaGasEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoFumacaGas;
  unsigned long ultimaAmostraFumacaGas_ms;

  // ---------- Vibração do Painel ----------
  float maiorVibracaoPainelLida;
  float menorVibracaoPainelLida;
  float histVibracaoPainel[128];
  bool vibracaoPainelEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoVibracaoPainel;
  unsigned long ultimaAmostraVibracaoPainel_ms;

  // ---------- Distância da Porta ----------
  float maiorDistPortaLida;
  float menorDistPortaLida;
  float histDistPorta[128];
  bool distPortaEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoDistPorta;
  unsigned long ultimaAmostraDistPorta_ms;

  // ---------- Frequência ESP32-S3 ----------
  float maiorFrequenciaESP32Lida;
  float menorFrequenciaESP32Lida;
  float histFrequenciaESP32[128];
  bool frequenciaESP32EstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoFrequenciaESP32;
  unsigned long ultimaAmostraFrequenciaESP32_ms;

  // ---------- Pico de Aceleração (ADXL) ----------
  float maiorPicoAcelLido;
  float menorPicoAcelLido;
  float histPicoAcel[128];
  bool picoAcelEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoPicoAcel;
  unsigned long ultimaAmostraPicoAcel_ms;

  // ---------- RMS Aceleração (ADXL) ----------
  float maiorRmsAcelLido;
  float menorRmsAcelLido;
  float histRmsAcel[128];
  bool rmsAcelEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoRmsAcel;
  unsigned long ultimaAmostraRmsAcel_ms;

  // ---------- RMS Velocidade (ADXL) ----------
  float maiorRmsVelLido;
  float menorRmsVelLido;
  float histRmsVel[128];
  bool rmsVelEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoRmsVel;
  unsigned long ultimaAmostraRmsVel_ms;

  // ---------- RPM (Sensor Hall) ----------
  float maiorRPMLido;
  float menorRPMLido;
  float histRPM[128];
  bool rpmEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoRPM;
  unsigned long ultimaAmostraRPM_ms;

  // ---------- Temperatura do Torno (Termopar) ----------
  float maiorTempTornoLida;
  float menorTempTornoLida;
  float histTempTorno[128];
  bool tempTornoEstatisticasIniciadas;
  int intervaloParaAtualizacaoDoHistoricoTempTorno;
  unsigned long ultimaAmostraTempTorno_ms;

  const uint8_t frequenciaNominal; // [60] Hz — nominal da rede
  const float fpNominal;           // [1.0] fator de potência unitário ideal
  const float potenciaNominal;     // [ ] depende da carga/motor instalado
  // consumo_PZEM004T é acumulativo — não tem "nominal" natural, ver nota abaixo

  float limitePotencia;
  float limiteConsumo;
};

extern configTorno info;