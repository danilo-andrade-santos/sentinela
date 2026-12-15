// u8g2_font_5x8_mf - fonte pequena e fofinha
// OBS: as tentativas são zeradas automaticamente quando o contador chega a 0 e quando o usuario acerta a senha; 
// OBS: info.L1 L2 L3 L4 N1 N2 são zerados automaticamente após o acesso ser concedido ao usuário; 

#include "DisplayPrincipal.h"

char Texto[30];
char TextoData[30];
int excluirChar = 0; // variavel
const char* status[10] = {"Desconec.", "Operante", "Desligado", "Ausente", "Corrompido", "Cheio", "Invalido", "Falha", "OK", "!"};

String textoTemporario = "";
String textoTemporarioData = "";
String textoCompilacao = String("Comp.: ") + __DATE__; // String que guarda a data de compilação automaticamente para o Display

DisplayPrincipal::DisplayPrincipal(uint8_t clock, uint8_t data, uint8_t cs)
  : u8g2(U8G2_R0, clock, data, cs, U8X8_PIN_NONE) {
  tempoAnterior = 0;
  tempoAtual = 0;
  tempoAnteriorInterno = 0;
  piscarMensagem = true;
  tamanho = 0;
  distancia = 0;
}

void DisplayPrincipal::desenhaCabecalho(const char *titulo, const char *infoDireita, bool tituloCentralizado) {
  u8g2.setDrawColor(1);
  u8g2.drawBox(0, 0, 128, 13);
  u8g2.setDrawColor(0);
  u8g2.setFont(u8g2_font_pressstart2p_8f);

  if (tituloCentralizado) {
    // Centraliza em relação à largura total do display (128 px)
    int wTitulo = u8g2.getStrWidth(titulo);
    int xTitulo = (128 - wTitulo) / 2;
    if (xTitulo < 0) xTitulo = 0;
    u8g2.drawStr(xTitulo, 11, titulo);
  } else {
    u8g2.drawStr(3, 11, titulo);  // comportamento original: à esquerda
  }

  if (infoDireita != nullptr && infoDireita[0] != '\0') {
    int w = u8g2.getStrWidth(infoDireita);
    u8g2.drawStr(125 - w, 11, infoDireita);
  }

  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_6x10_mf);
}

void DisplayPrincipal::iniciar() {
  u8g2.begin();
}

bool DisplayPrincipal::estaOperando() {
  return true;
}

void DisplayPrincipal::atualizar(int tela) {
  tempoAtual = millis();
  if (tempoAtual - tempoAnteriorInterno >= 500 && piscarMensagem) {
    tempoAnteriorInterno = tempoAtual;
    piscarMensagem = !piscarMensagem;
  } else if (tempoAtual - tempoAnteriorInterno >= 300 && !piscarMensagem){
    tempoAnteriorInterno = tempoAtual;
    piscarMensagem = !piscarMensagem;
  }
  if (tempoAtual - tempoAnterior >= 100) {
    tempoAnterior = tempoAtual;
    u8g2.clearBuffer();
    switch (tela) {
      case TelaInicial:
        u8g2.setDrawColor(1);
        u8g2.drawFrame(0, 0, 128, 64);
        u8g2.drawFrame(1, 1, 126, 62);
        u8g2.setFont(u8g2_font_helvR08_tf);
        u8g2.setFontDirection(0);
        tamanho = u8g2.getUTF8Width("SENTINELA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 13, "SENTINELA");
        u8g2.setFont(u8g2_font_helvB18_tf);
        tamanho = u8g2.getUTF8Width(info.horaFormatada_RTC.c_str());
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, info.horaFormatada_RTC.c_str());
        u8g2.setFont(u8g2_font_nokiafc22_tf);
        tamanho = u8g2.getUTF8Width(info.dataFormatada_RTC.c_str());
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 46, info.dataFormatada_RTC.c_str());
        if (piscarMensagem) {
          u8g2.setFont(u8g2_font_4x6_tf);
          tamanho = u8g2.getUTF8Width(">> Pressione Qualquer Botao <<");
          distancia = (128 - tamanho) / 2;
          u8g2.drawUTF8(distancia, 57, ">> Pressione Qualquer Botao <<");
        }
        break;
      case MenuPrincipal_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MENU PRINCIPAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MENU PRINCIPAL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Monitoramento");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Configurações");
        u8g2.drawUTF8(6, 49, "3. Sobre o Projeto");
        u8g2.drawUTF8(6, 61, "4. Calculadora");
        break;
      case MenuPrincipal_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MENU PRINCIPAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MENU PRINCIPAL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Configurações");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Monitoramento");
        u8g2.drawUTF8(6, 49, "3. Sobre o Projeto");
        u8g2.drawUTF8(6, 61, "4. Calculadora");
        break;
      case MenuPrincipal_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MENU PRINCIPAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MENU PRINCIPAL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Sobre o Projeto");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Monitoramento");
        u8g2.drawUTF8(6, 37, "2. Configurações");
        u8g2.drawUTF8(6, 61, "4. Calculadora");
        break;
      case MenuPrincipal_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MENU PRINCIPAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MENU PRINCIPAL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Calculadora");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Monitoramento");
        u8g2.drawUTF8(6, 37, "2. Configurações");
        u8g2.drawUTF8(6, 49, "3. Sobre o Projeto");
        break;
      case MenuPrincipal_op5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MENU PRINCIPAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MENU PRINCIPAL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "5. Segurança");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "6. Status Geral");
        u8g2.drawUTF8(6, 49, "7. Rede WI-FI");
        break;
      case MenuPrincipal_op6:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MENU PRINCIPAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MENU PRINCIPAL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "6. Status Geral");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Segurança");
        u8g2.drawUTF8(6, 49, "7. Rede WI-FI");
        break;
      case MenuPrincipal_op7:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MENU PRINCIPAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MENU PRINCIPAL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "7. Rede WI-FI");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Segurança");
        u8g2.drawUTF8(6, 37, "6. Status Geral");
        break;
      case TelaSenhaDeAcessoC1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SENHA DE ACESSO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SENHA DE ACESSO");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(16, 25, 11, 11);
        if (piscarMensagem) u8g2.drawUTF8(18, 35, info.L1);
        u8g2.drawFrame(30, 25, 11, 11);
        // u8g2.drawUTF8(32, 35, info.L2);
        u8g2.drawFrame(44, 25, 11, 11);
        // u8g2.drawUTF8(46, 35, info.L3);
        u8g2.drawFrame(58, 25, 11, 11);
        // u8g2.drawUTF8(60, 35, info.L4);
        u8g2.drawUTF8(74, 35, "-");
        u8g2.drawFrame(86, 25, 11, 11);
        // u8g2.drawUTF8(88, 35, info.N1);
        u8g2.drawFrame(100, 25, 11, 11);
        // u8g2.drawUTF8(102, 35, info.N2);
        u8g2.setFont(u8g2_font_6x10_mf);
        Texto[0] = caracteres[info.tentativas + 26];
        Texto[1] = '\0'; // Mantém como uma string válida para a U8G2
        strcat(Texto, " Tentativas...");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 54, Texto);
        break;
      case TelaSenhaDeAcessoC2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SENHA DE ACESSO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SENHA DE ACESSO");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(16, 25, 11, 11);
        u8g2.drawUTF8(18, 35, info.L1);
        u8g2.drawFrame(30, 25, 11, 11);
        if (piscarMensagem) u8g2.drawUTF8(32, 35, info.L2);
        u8g2.drawFrame(44, 25, 11, 11);
        // u8g2.drawUTF8(46, 35, info.L3);
        u8g2.drawFrame(58, 25, 11, 11);
        // u8g2.drawUTF8(60, 35, info.L4);
        u8g2.drawUTF8(74, 35, "-");
        u8g2.drawFrame(86, 25, 11, 11);
        // u8g2.drawUTF8(88, 35, info.N1);
        u8g2.drawFrame(100, 25, 11, 11);
        // u8g2.drawUTF8(102, 35, info.N2);
        u8g2.setFont(u8g2_font_6x10_mf);
        Texto[0] = caracteres[info.tentativas + 26];
        Texto[1] = '\0'; // Mantém como uma string válida para a U8G2
        strcat(Texto, " Tentativas...");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 54, Texto);
        break;
      case TelaSenhaDeAcessoC3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SENHA DE ACESSO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SENHA DE ACESSO");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(16, 25, 11, 11);
        u8g2.drawUTF8(18, 35, info.L1);
        u8g2.drawFrame(30, 25, 11, 11);
        u8g2.drawUTF8(32, 35, info.L2);
        u8g2.drawFrame(44, 25, 11, 11);
        if (piscarMensagem) u8g2.drawUTF8(46, 35, info.L3);
        u8g2.drawFrame(58, 25, 11, 11);
        // u8g2.drawUTF8(60, 35, info.L4);
        u8g2.drawUTF8(74, 35, "-");
        u8g2.drawFrame(86, 25, 11, 11);
        // u8g2.drawUTF8(88, 35, info.N1);
        u8g2.drawFrame(100, 25, 11, 11);
        // u8g2.drawUTF8(102, 35, info.N2);
        u8g2.setFont(u8g2_font_6x10_mf);
        Texto[0] = caracteres[info.tentativas + 26];
        Texto[1] = '\0'; // Mantém como uma string válida para a U8G2
        strcat(Texto, " Tentativas...");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 54, Texto);
        break;
      case TelaSenhaDeAcessoC4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SENHA DE ACESSO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SENHA DE ACESSO");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(16, 25, 11, 11);
        u8g2.drawUTF8(18, 35, info.L1);
        u8g2.drawFrame(30, 25, 11, 11);
        u8g2.drawUTF8(32, 35, info.L2);
        u8g2.drawFrame(44, 25, 11, 11);
        u8g2.drawUTF8(46, 35, info.L3);
        u8g2.drawFrame(58, 25, 11, 11);
        if (piscarMensagem) u8g2.drawUTF8(60, 35, info.L4);
        u8g2.drawUTF8(74, 35, "-");
        u8g2.drawFrame(86, 25, 11, 11);
        // u8g2.drawUTF8(88, 35, info.N1);
        u8g2.drawFrame(100, 25, 11, 11);
        // u8g2.drawUTF8(102, 35, info.N2);
        u8g2.setFont(u8g2_font_6x10_mf);
        Texto[0] = caracteres[info.tentativas + 26];
        Texto[1] = '\0'; // Mantém como uma string válida para a U8G2
        strcat(Texto, " Tentativas...");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 54, Texto);
        break;
      case TelaSenhaDeAcessoC5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SENHA DE ACESSO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SENHA DE ACESSO");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(16, 25, 11, 11);
        u8g2.drawUTF8(18, 35, info.L1);
        u8g2.drawFrame(30, 25, 11, 11);
        u8g2.drawUTF8(32, 35, info.L2);
        u8g2.drawFrame(44, 25, 11, 11);
        u8g2.drawUTF8(46, 35, info.L3);
        u8g2.drawFrame(58, 25, 11, 11);
        u8g2.drawUTF8(60, 35, info.L4);
        u8g2.drawUTF8(74, 35, "-");
        u8g2.drawFrame(86, 25, 11, 11);
        if (piscarMensagem) u8g2.drawUTF8(88, 35, info.N1);
        u8g2.drawFrame(100, 25, 11, 11);
        // u8g2.drawUTF8(102, 35, info.N2);
        u8g2.setFont(u8g2_font_6x10_mf);
        Texto[0] = caracteres[info.tentativas + 26];
        Texto[1] = '\0'; // Mantém como uma string válida para a U8G2
        strcat(Texto, " Tentativas...");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 54, Texto);
        break;
      case TelaSenhaDeAcessoC6:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SENHA DE ACESSO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SENHA DE ACESSO");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(16, 25, 11, 11);
        u8g2.drawUTF8(18, 35, info.L1);
        u8g2.drawFrame(30, 25, 11, 11);
        u8g2.drawUTF8(32, 35, info.L2);
        u8g2.drawFrame(44, 25, 11, 11);
        u8g2.drawUTF8(46, 35, info.L3);
        u8g2.drawFrame(58, 25, 11, 11);
        u8g2.drawUTF8(60, 35, info.L4);
        u8g2.drawUTF8(74, 35, "-");
        u8g2.drawFrame(86, 25, 11, 11);
        u8g2.drawUTF8(88, 35, info.N1);
        u8g2.drawFrame(100, 25, 11, 11);
        if (piscarMensagem) u8g2.drawUTF8(102, 35, info.N2);
        u8g2.setFont(u8g2_font_6x10_mf);
        Texto[0] = caracteres[info.tentativas + 26];
        Texto[1] = '\0'; // Mantém como uma string válida para a U8G2
        strcat(Texto, " Tentativas...");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 54, Texto);
        break;
      case AcessoNegado:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawFrame(0, 0, 128, 64);
        u8g2.drawFrame(1, 1, 126, 62);
        u8g2.drawBox(0, 18, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("ACESSO NEGADO!");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 18 + 11, "ACESSO NEGADO!");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (info.tentativas != 0) {
          Texto[0] = caracteres[info.tentativas + 26];
          Texto[1] = '\0'; // Mantém como uma string válida para a U8G2
          strcat(Texto, " Tentativas!!!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho) / 2;
          u8g2.drawUTF8(distancia, 50, Texto);
        } else {
          if (info.tempoDeEsperaSenha <= 999) {
            if (info.tempoDeEsperaSenha >= 100) {
              Texto[0] = caracteres[ (info.tempoDeEsperaSenha - (info.tempoDeEsperaSenha % 100))/100 + 26];
            } else {
              excluirChar = 1;
            }
            if (info.tempoDeEsperaSenha >= 10) {
              Texto[1 - excluirChar] = caracteres[ ((info.tempoDeEsperaSenha % 100) - (info.tempoDeEsperaSenha % 10))/10 + 26];
            } else {
              excluirChar = 2;
            }
            Texto[2 - excluirChar] = caracteres[ (info.tempoDeEsperaSenha % 10) + 26];
            Texto[3 - excluirChar] = '\0'; // Mantém como uma string válida para a U8G2
            strcat(Texto, "s de Espera!");
            tamanho = u8g2.getUTF8Width(Texto);
            distancia = (128 - tamanho) / 2;
            u8g2.drawUTF8(distancia, 50, Texto);
          } else {
            strcpy(Texto, "+999s de Espera!");
            tamanho = u8g2.getUTF8Width(Texto);
            distancia = (128 - tamanho) / 2;
            u8g2.drawUTF8(distancia, 50, Texto);
          }
          // tempoDeEsperaSenha não pode passar de 999 segundos
          if (((info.tempoDeEsperaSenha - (info.tempoDeEsperaSenha % 100))/100)==0 && 
             (((info.tempoDeEsperaSenha % 100) - (info.tempoDeEsperaSenha % 10))/10)==0 && 
             ((info.tempoDeEsperaSenha % 10))==0) {
            info.tentativas = 3;
            excluirChar = 0;
          }
        }
        break;
      case AcessoConcedido:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawFrame(0, 0, 128, 64);
        u8g2.drawFrame(1, 1, 126, 62);
        u8g2.drawBox(0, 15, 128, 13);
        u8g2.drawBox(0, 30, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("ACESSO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 15 + 11, "ACESSO");
        tamanho = u8g2.getUTF8Width("CONCEDIDO!");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30 + 11, "CONCEDIDO!");
        strcpy(info.L1, "0");
        strcpy(info.L2, "0");
        strcpy(info.L3, "0");
        strcpy(info.L4, "0");
        strcpy(info.N1, "0");
        strcpy(info.N2, "0");
        info.tentativas = 3;
        break;
      case Configuracao_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONFIGURAÇÃO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONFIGURAÇÃO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Ajustar Relógio");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Ajustar Encoder");
        u8g2.drawUTF8(6, 49, "3. Config. Histerese");
        u8g2.drawUTF8(6, 61, "4. Atualização SD");
        break;
      case Configuracao_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONFIGURAÇÃO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONFIGURAÇÃO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Ajustar Encoder");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Ajustar Relógio");
        u8g2.drawUTF8(6, 49, "3. Config. Histerese");
        u8g2.drawUTF8(6, 61, "4. Atualização SD");
        break;
      case Configuracao_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONFIGURAÇÃO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONFIGURAÇÃO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Config. Histerese");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Ajustar Relógio");
        u8g2.drawUTF8(6, 37, "2. Ajustar Encoder");
        u8g2.drawUTF8(6, 61, "4. Atualização SD");
        break;
      case Configuracao_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONFIGURAÇÃO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONFIGURAÇÃO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Atualização SD");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Ajustar Relógio");
        u8g2.drawUTF8(6, 37, "2. Ajustar Encoder");
        u8g2.drawUTF8(6, 49, "3. Config. Histerese");
        break;
      case AjustarRelogioHORA:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR RELÓGIO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR RELÓGIO");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_courB14_tf);
        if (piscarMensagem) {
            if (String(info.formatarHora).length() == 1) {
                textoTemporario = "0" + String(info.formatarHora) + ":00:00";
            } else {
                textoTemporario = String(info.formatarHora) + ":00:00";
            }
        } else {
            textoTemporario = "--:00:00"; 
        }
        strncpy(Texto, textoTemporario.c_str(), sizeof(Texto) - 1);
        Texto[sizeof(Texto) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia , 33, Texto);
        tamanho = u8g2.getUTF8Width("00/00/2000");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 53, "00/00/2000");
        break;
      case AjustarRelogioMINUTO:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR RELÓGIO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR RELÓGIO");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_courB14_tf);
        if (piscarMensagem) {
          if (String(info.formatarMinuto).length() == 1) {
            if (String(info.formatarHora).length() == 1) {
                textoTemporario = "0" + String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
            } else {
                textoTemporario = String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
            }
          } else {
            if (String(info.formatarHora).length() == 1) {
                textoTemporario = "0" + String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
            } else {
                textoTemporario = String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
            }
          }
        } else {
            if (String(info.formatarHora).length() == 1) {
                textoTemporario = "0" + String(info.formatarHora) + ":--:00";
            } else {
                textoTemporario = String(info.formatarHora) + ":--:00";
            }
        }
        strncpy(Texto, textoTemporario.c_str(), sizeof(Texto) - 1);
        Texto[sizeof(Texto) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia , 33, Texto);
        tamanho = u8g2.getUTF8Width("00/00/2000");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 53, "00/00/2000");
        break;
      case AjustarRelogioDIA:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR RELÓGIO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR RELÓGIO");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_courB14_tf);
        if (String(info.formatarMinuto).length() == 1) {
          if (String(info.formatarHora).length() == 1) {
              textoTemporario = "0" + String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
          } else {
              textoTemporario = String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
          }
        } else {
          if (String(info.formatarHora).length() == 1) {
              textoTemporario = "0" + String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
          } else {
              textoTemporario = String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
          }
        }
        strncpy(Texto, textoTemporario.c_str(), sizeof(Texto) - 1);
        Texto[sizeof(Texto) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia , 33, Texto);
        
        if (piscarMensagem) {
            if (String(info.formatarDia).length() == 1) {
                textoTemporarioData = "0" + String(info.formatarDia) + "/00/2000";
            } else {
                textoTemporarioData = String(info.formatarDia) + "/00/2000";
            }
        } else {
            textoTemporarioData = "--/00/2000"; 
        }
        strncpy(TextoData, textoTemporarioData.c_str(), sizeof(TextoData) - 1);
        TextoData[sizeof(TextoData) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(TextoData);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 53, TextoData);
        break;
      case AjustarRelogioMES:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR RELÓGIO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR RELÓGIO");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_courB14_tf);
        if (String(info.formatarMinuto).length() == 1) {
          if (String(info.formatarHora).length() == 1) {
              textoTemporario = "0" + String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
          } else {
              textoTemporario = String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
          }
        } else {
          if (String(info.formatarHora).length() == 1) {
              textoTemporario = "0" + String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
          } else {
              textoTemporario = String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
          }
        }
        strncpy(Texto, textoTemporario.c_str(), sizeof(Texto) - 1);
        Texto[sizeof(Texto) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia , 33, Texto);
        
        if (piscarMensagem) {
          if (String(info.formatarMes).length() == 1) {
            if (String(info.formatarDia).length() == 1) {
                textoTemporarioData = "0" + String(info.formatarDia) + "/0" + String(info.formatarMes) + "/2000";
            } else {
                textoTemporarioData = String(info.formatarDia) + "/0" + String(info.formatarMes) + "/2000";
            }
          } else {
            if (String(info.formatarDia).length() == 1) {
                textoTemporarioData = "0" + String(info.formatarDia) + "/" + String(info.formatarMes) + "/2000";
            } else {
                textoTemporarioData = String(info.formatarDia) + "/" + String(info.formatarMes) + "/2000";
            }
          }
        } else {
            if (String(info.formatarDia).length() == 1) {
                textoTemporarioData = "0" + String(info.formatarDia) + "/--/2000";
            } else {
                textoTemporarioData = String(info.formatarDia) + "/--/2000";
            }
        }
        strncpy(TextoData, textoTemporarioData.c_str(), sizeof(TextoData) - 1);
        TextoData[sizeof(TextoData) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(TextoData);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 53, TextoData);
        break;
      case AjustarRelogioANO:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR RELÓGIO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR RELÓGIO");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_courB14_tf);
        if (String(info.formatarMinuto).length() == 1) {
          if (String(info.formatarHora).length() == 1) {
              textoTemporario = "0" + String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
          } else {
              textoTemporario = String(info.formatarHora) + ":0" + String(info.formatarMinuto) + ":00";
          }
        } else {
          if (String(info.formatarHora).length() == 1) {
              textoTemporario = "0" + String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
          } else {
              textoTemporario = String(info.formatarHora) + ":" + String(info.formatarMinuto) + ":00";
          }
        }
        strncpy(Texto, textoTemporario.c_str(), sizeof(Texto) - 1);
        Texto[sizeof(Texto) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia , 33, Texto);
        
        if (piscarMensagem) {
          if (String(info.formatarAno).length() == 1) {
            if (String(info.formatarMes).length() == 1) {
              if (String(info.formatarDia).length() == 1) {
                  textoTemporarioData = "0" + String(info.formatarDia) + "/0" + String(info.formatarMes) + "/200" + String(info.formatarAno);
              } else {
                  textoTemporarioData = String(info.formatarDia) + "/0" + String(info.formatarMes) + "/200" + String(info.formatarAno);
              }
            } else {
              if (String(info.formatarDia).length() == 1) {
                  textoTemporarioData = "0" + String(info.formatarDia) + "/" + String(info.formatarMes) + "/200" + String(info.formatarAno);
              } else {
                  textoTemporarioData = String(info.formatarDia) + "/" + String(info.formatarMes) + "/200" + String(info.formatarAno);
              }
            }
          } else {
            if (String(info.formatarMes).length() == 1) {
              if (String(info.formatarDia).length() == 1) {
                  textoTemporarioData = "0" + String(info.formatarDia) + "/0" + String(info.formatarMes) + "/20" + String(info.formatarAno);
              } else {
                  textoTemporarioData = String(info.formatarDia) + "/0" + String(info.formatarMes) + "/20" + String(info.formatarAno);
              }
            } else {
              if (String(info.formatarDia).length() == 1) {
                  textoTemporarioData = "0" + String(info.formatarDia) + "/" + String(info.formatarMes) + "/20" + String(info.formatarAno);
              } else {
                  textoTemporarioData = String(info.formatarDia) + "/" + String(info.formatarMes) + "/20" + String(info.formatarAno);
              }
            }  
          }
        } else {
          if (String(info.formatarMes).length() == 1) {
            if (String(info.formatarDia).length() == 1) {
                textoTemporarioData = "0" + String(info.formatarDia) + "/0" + String(info.formatarMes) + "/20--";
            } else {
                textoTemporarioData = String(info.formatarDia) + "/0" + String(info.formatarMes) + "/20--";
            }
          } else {
            if (String(info.formatarDia).length() == 1) {
                textoTemporarioData = "0" + String(info.formatarDia) + "/" + String(info.formatarMes) + "/20--";
            } else {
                textoTemporarioData = String(info.formatarDia) + "/" + String(info.formatarMes) + "/20--";
            }
          }
        }
        strncpy(TextoData, textoTemporarioData.c_str(), sizeof(TextoData) - 1);
        TextoData[sizeof(TextoData) - 1] = '\0';
        tamanho = u8g2.getUTF8Width(TextoData);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 53, TextoData);
        break;
      case HorarioCorrigido:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawFrame(0, 0, 128, 64);
        u8g2.drawFrame(1, 1, 126, 62);
        u8g2.drawBox(0, 15, 128, 13);
        u8g2.drawBox(0, 30, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HORÁRIO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 15 + 11, "HORÁRIO");
        tamanho = u8g2.getUTF8Width("CORRIGIDO!");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30 + 11, "CORRIGIDO!");
        break;
      case FalhaAoCorrigirHorario:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawFrame(0, 0, 128, 64);
        u8g2.drawFrame(1, 1, 126, 62);
        u8g2.drawBox(0, 15, 128, 13);
        u8g2.drawBox(0, 30, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("FALHA, HORÁRIO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 15 + 11, "FALHA, HORÁRIO");
        tamanho = u8g2.getUTF8Width("NÃO CORRIGIDO!");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30 + 11, "NÃO CORRIGIDO!");
        break;
      case AjustarEncoderGiro:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR ENCODER");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR ENCODER");
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 23, 128, 12);
        u8g2.setDrawColor(0);
        strcpy(Texto, "Giro Invertido: ");
        strcat(Texto, info.direcaoDeGiroEncoder ? "Sim" : "Não");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 32, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "Pulsos Por Ação: ");
        strcat(Texto, String(info.pulsosPorAcaoEncoder).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 47, Texto);
        break;
      case AjustarEncoderGiroPiscante:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR ENCODER");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR ENCODER");
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem){
          u8g2.setDrawColor(1);
          u8g2.drawBox(0, 23, 128, 12);
          u8g2.setDrawColor(0);
        } else {
          u8g2.setDrawColor(1);
        }
        strcpy(Texto, "Giro Invertido: ");
        strcat(Texto, info.direcaoDeGiroEncoder ? "Sim" : "Não");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 32, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "Pulsos Por Ação: ");
        strcat(Texto, String(info.pulsosPorAcaoEncoder).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 47, Texto);
        break;
      case AjustarEncoderPPA:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR ENCODER");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR ENCODER");
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.setDrawColor(1);
        strcpy(Texto, "Giro Invertido: ");
        strcat(Texto, info.direcaoDeGiroEncoder ? "Sim" : "Não");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 32, Texto);
        u8g2.drawBox(0, 38, 128, 12);
        u8g2.setDrawColor(0);
        strcpy(Texto, "Pulsos Por Ação: ");
        strcat(Texto, String(info.pulsosPorAcaoEncoder).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 47, Texto);
        break;
      case AjustarEncoderPPAPiscante:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AJUSTAR ENCODER");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AJUSTAR ENCODER");
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.setDrawColor(1);
        strcpy(Texto, "Giro Invertido: ");
        strcat(Texto, info.direcaoDeGiroEncoder ? "Sim" : "Não");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 32, Texto);
        if (piscarMensagem){
          u8g2.drawBox(0, 38, 128, 12);
          u8g2.setDrawColor(0);
        } else {
          u8g2.setDrawColor(1);
        }
        strcpy(Texto, "Pulsos Por Ação: ");
        strcat(Texto, String(info.pulsosPorAcaoEncoder).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 47, Texto);
        break;
      case AtualizacaoSD:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("ATUALIZAÇÃO SD");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "ATUALIZAÇÃO SD");
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 28, 128, 12);
        u8g2.setDrawColor(0);
        strcpy(Texto, "Intervalo(ms): ");
        strcat(Texto, String(info.intervaloSD).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, Texto);
        break;
      case AtualizacaoSDPiscante:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("ATUALIZAÇÃO SD");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "ATUALIZAÇÃO SD");
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.setDrawColor(1);
        if (piscarMensagem) {
          u8g2.drawBox(0, 28, 128, 12);
          u8g2.setDrawColor(0);
        }
        strcpy(Texto, "Intervalo(ms): ");
        strcat(Texto, String(info.intervaloSD).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, Texto);
        break;
      case SobreOProjeto_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SOBRE O PROJETO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SOBRE O PROJETO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Os Autores");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Orientadores");
        u8g2.drawUTF8(6, 49, "3. Versão Firmware");
        u8g2.drawUTF8(6, 61, "4. Sobre o TCC");
        break;
      case SobreOProjeto_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SOBRE O PROJETO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SOBRE O PROJETO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Orientadores");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Os Autores");
        u8g2.drawUTF8(6, 49, "3. Versão Firmware");
        u8g2.drawUTF8(6, 61, "4. Sobre o TCC");
        break;
      case SobreOProjeto_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SOBRE O PROJETO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SOBRE O PROJETO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Versão Firmware");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Os Autores");
        u8g2.drawUTF8(6, 37, "2. Orientadores");
        u8g2.drawUTF8(6, 61, "4. Sobre o TCC");
        break;
      case SobreOProjeto_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SOBRE O PROJETO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SOBRE O PROJETO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Sobre o TCC");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Os Autores");
        u8g2.drawUTF8(6, 37, "2. Orientadores");
        u8g2.drawUTF8(6, 49, "3. Versão Firmware");
        break;
      case Orientadores:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("ORIENTADORES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "ORIENTADORES");
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.setDrawColor(1);
        tamanho = u8g2.getUTF8Width("Prof. M.e Eng.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Prof. M.e Eng.");
        tamanho = u8g2.getUTF8Width("José Antônio Meire");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 36, "José Antônio Meire");
        tamanho = u8g2.getUTF8Width("Prof. Coord.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 50, "Prof. Coord.");
        tamanho = u8g2.getUTF8Width("Luis Carlos da Silva");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Luis Carlos da Silva");
        break;
      case Danilo:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("OS AUTORES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "OS AUTORES");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Danilo Andrade");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Danilo Andrade");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        tamanho = u8g2.getUTF8Width("Sistemas Embarcados");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, "Sistemas Embarcados");
        tamanho = u8g2.getUTF8Width("Design 3D/Acrílico");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, "Design 3D/Acrílico");
        tamanho = u8g2.getUTF8Width("Comando Elétrico");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Comando Elétrico");
        break;
      case Gabriel:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("OS AUTORES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "OS AUTORES");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 30, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Gabriel Nunes");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Gabriel Nunes");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        tamanho = u8g2.getUTF8Width("Dashboard Power-BI");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, "Dashboard Power-BI");
        tamanho = u8g2.getUTF8Width("Análise Elétrica");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, "Análise Elétrica");
        tamanho = u8g2.getUTF8Width("Gestão de Projeto");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Gestão de Projeto");
        break;
      case Livia:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("OS AUTORES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "OS AUTORES");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 46, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Livia Santana");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Livia Santana");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        tamanho = u8g2.getUTF8Width("Escrita Técnica");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, "Escrita Técnica");
        tamanho = u8g2.getUTF8Width("Revisão do TCC");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, "Revisão do TCC");
        tamanho = u8g2.getUTF8Width("NORMAS NR12/ABNT");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "NORMAS NR12/ABNT");
        break;
      case VersaoFirmware:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("VERSÃO FIRMWARE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "VERSÃO FIRMWARE");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Firmware: v1.0.0");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Firmware: v1.0.0");
        tamanho = u8g2.getUTF8Width("Hardware: ESP32-S3");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, "Hardware: ESP32-S3");
        tamanho = u8g2.getUTF8Width(textoCompilacao.c_str());
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, textoCompilacao.c_str());
        tamanho = u8g2.getUTF8Width("Core ESP32: v3.0.2");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Core ESP32: v3.0.2");
        break;
      case SobreOTCCT1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SOBRE O TCC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SOBRE O TCC");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("ETEC Lauro Gomes");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "ETEC Lauro Gomes");
        tamanho = u8g2.getUTF8Width("3X - Mecânica");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, "3X - Mecânica");
        tamanho = u8g2.getUTF8Width("São Bernardo, SP");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, "São Bernardo, SP");
        tamanho = u8g2.getUTF8Width("2026");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "2026");
        break;
      case SobreOTCCT2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SOBRE O TCC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SOBRE O TCC");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 30, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Projeto:");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Projeto:");
        tamanho = u8g2.getUTF8Width("RETROFIT E");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, "RETROFIT E");
        tamanho = u8g2.getUTF8Width("MONITORAMENTO");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, "MONITORAMENTO");
        tamanho = u8g2.getUTF8Width("PREDITIVO DE TORNO");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "PREDITIVO DE TORNO");
        break;
      case SobreOTCCT3:
        /* 
        "COMO VIABILIZAR O RETROFITTING DE
        TORNOS MECANICOS, UNINDO SEGURANCA
        OPERACIONAL E ANALISE PREDITIVA
        DE BAIXO CUSTO?"
        */
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SOBRE O TCC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SOBRE O TCC");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 46, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Pergunta:");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 23, "Pergunta:");
        u8g2.setFont(u8g2_font_4x6_tf); // 23 caracteres
        tamanho = u8g2.getUTF8Width("'COMO VIABILIZAR O RETRO-");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 33, "'COMO VIABILIZAR O RETRO-");
        tamanho = u8g2.getUTF8Width("FITTING DE TORNOS MECANICOS");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 40, "FITTING DE TORNOS MECANICOS");
        tamanho = u8g2.getUTF8Width("UNINDO SEGURANCA OPERACIONAL");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 47, "UNINDO SEGURANCA OPERACIONAL");
        tamanho = u8g2.getUTF8Width("E ANALISE PREDITIVA DE");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 54, "E ANALISE PREDITIVA DE");
        tamanho = u8g2.getUTF8Width("BAIXO CUSTO?'");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "BAIXO CUSTO?'");
        break;
      case RedeWIFI:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE WI-FI");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE WI-FI");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        strcpy(Texto, info.nomeRedeWifi);
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, Texto);
        strcpy(Texto, "SENHA: ");
        strcat(Texto, info.senhaRedeWifi);
        u8g2.drawUTF8(3, 37, Texto);
        strcpy(Texto, "IP: ");
        strcat(Texto, info.ipRedeWifi);
        u8g2.drawUTF8(3, 49, Texto);
        strcpy(Texto, "SINAL: ");
        strcat(Texto, String(info.sinalRedeWifi).c_str());
        strcat(Texto, " dBm");
        u8g2.drawUTF8(3, 61, Texto);
        break;
      case ConfigHistereseT1_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Temp. Esp32-S3");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Temp. RTC");
        u8g2.drawUTF8(6, 49, "3. Temp. Painel");
        u8g2.drawUTF8(6, 61, "4. Temp. Torno");
        break;
      case ConfigHistereseT1_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Temp. RTC");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Temp. Esp32-S3");
        u8g2.drawUTF8(6, 49, "3. Temp. Painel");
        u8g2.drawUTF8(6, 61, "4. Temp. Torno");
        break;
      case ConfigHistereseT1_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Temp. Painel");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Temp. Esp32-S3");
        u8g2.drawUTF8(6, 37, "2. Temp. RTC");
        u8g2.drawUTF8(6, 61, "4. Temp. Torno");
        break;
      case ConfigHistereseT1_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Temp. Torno");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Temp. Esp32-S3");
        u8g2.drawUTF8(6, 37, "2. Temp. RTC");
        u8g2.drawUTF8(6, 49, "3. Temp. Painel");
        break;
      case ConfigHistereseT2_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "5. Fumaça e Gás");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "6. Umidade Painel");
        u8g2.drawUTF8(6, 49, "7. Vibração Painel");
        u8g2.drawUTF8(6, 61, "8. Vibração Torno");
        break;
      case ConfigHistereseT2_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "6. Umidade Painel");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Fumaça e Gás");
        u8g2.drawUTF8(6, 49, "7. Vibração Painel");
        u8g2.drawUTF8(6, 61, "8. Vibração Torno");
        break;
      case ConfigHistereseT2_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "7. Vibração Painel");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Fumaça e Gás");
        u8g2.drawUTF8(6, 37, "6. Umidade Painel");
        u8g2.drawUTF8(6, 61, "8. Vibração Torno");
        break;
      case ConfigHistereseT2_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "8. Vibração Torno");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Fumaça e Gás");
        u8g2.drawUTF8(6, 37, "6. Umidade Painel");
        u8g2.drawUTF8(6, 49, "7. Vibração Painel");
        break;
      case ConfigHistereseT3_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "9. Tensao PZEM");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "10. Corrente PZEM");
        u8g2.drawUTF8(6, 49, "11. FP PZEM");
        u8g2.drawUTF8(6, 61, "12. Frequencia PZEM");
        break;
      case ConfigHistereseT3_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "10. Corrente PZEM");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "9. Tensao PZEM");
        u8g2.drawUTF8(6, 49, "11. FP PZEM");
        u8g2.drawUTF8(6, 61, "12. Frequencia PZEM");
        break;
      case ConfigHistereseT3_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "11. FP PZEM");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "9. Tensao PZEM");
        u8g2.drawUTF8(6, 37, "10. Corrente PZEM");
        u8g2.drawUTF8(6, 61, "12. Frequencia PZEM");
        break;
      case ConfigHistereseT3_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("HISTERESE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "HISTERESE");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "12. Frequencia PZEM");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "9. Tensao PZEM");
        u8g2.drawUTF8(6, 37, "10. Corrente PZEM");
        u8g2.drawUTF8(6, 49, "11. FP PZEM");
        break;
      case HistereseTempEsp32S3Dis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. ESP32");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. ESP32");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempEsp32S3DisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. ESP32");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. ESP32");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempEsp32S3Ret:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. ESP32");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. ESP32");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempEsp32S3RetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. ESP32");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. ESP32");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempEsp).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempRTCDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. RTC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. RTC");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempRTCDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. RTC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. RTC");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempRTCRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. RTC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. RTC");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempRTCRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. RTC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. RTC");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempRTC).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempPainelDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Painel");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempPainelDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Painel");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempPainelRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Painel");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempPainelRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Painel");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempPainel).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempTornoDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Torno");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempTornoDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Torno");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempTornoRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Torno");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTempTornoRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Temp. Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Temp. Torno");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseTempTorno).c_str());
        strcat(Texto, "ºC");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFumacaEGasDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fumaça e Gás");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fumaça e Gás");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFumacaEGasDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fumaça e Gás");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fumaça e Gás");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFumacaEGasRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fumaça e Gás");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fumaça e Gás");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFumacaEGasRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fumaça e Gás");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fumaça e Gás");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFumacaEGas).c_str());
        strcat(Texto, "ppm");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseUmidadePainelDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Umidade Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Umidade Painel");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseUmidadePainelDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Umidade Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Umidade Painel");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseUmidadePainelRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Umidade Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Umidade Painel");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseUmidadePainelRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Umidade Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Umidade Painel");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseUmidadePainel).c_str());
        strcat(Texto, "%");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoPainelDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Painel");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoPainelDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Painel");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoPainelRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Painel");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoPainelRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Painel");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Painel");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoPainel).c_str());
        strcat(Texto, "mm/s²");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoTornoDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Torno");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoTornoDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Torno");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoTornoRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Torno");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseVibracaoTornoRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Vibração Torno");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Vibração Torno");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseVibracaoTorno).c_str());
        strcat(Texto, "mm/s");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTensaoDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Tensão");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Tensão");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTensaoDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Tensão");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Tensão");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTensaoRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Tensão");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Tensão");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseTensaoRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Tensão");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Tensão");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseTensao).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseCorrenteDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Corrente");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Corrente");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseCorrenteDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Corrente");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Corrente");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseCorrenteRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Corrente");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Corrente");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseCorrenteRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Corrente");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Corrente");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseCorrente).c_str());
        strcat(Texto, "A");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFPDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fator de Potên.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fator de Potên.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFPDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fator de Potên.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fator de Potên.");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFPRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fator de Potên.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fator de Potên.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFPRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Fator de Potên.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Fator de Potên.");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFP).c_str());
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFrequenciaDis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Frequência");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Frequência");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 33, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFrequenciaDisPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Frequência");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Frequência");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        if (piscarMensagem) u8g2.drawBox(0, 33, 128, 12);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 42, Texto);
        u8g2.setDrawColor(1);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFrequenciaRet:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Frequência");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Frequência");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: +- ");
        strcat(Texto, String(info.limiteFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: +- ");
        strcat(Texto, String(info.histereseFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(0);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;
      case HistereseFrequenciaRetPiscando:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("Frequência");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "Frequência");
        u8g2.setDrawColor(1);
        if (piscarMensagem) u8g2.drawBox(0, 47, 128, 12);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Histerese:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, "Histerese:");
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "DISPARO: > ");
        strcat(Texto, String(info.limiteFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 42, Texto);
        strcpy(Texto, "RETORNO: < ");
        strcat(Texto, String(info.histereseFrequencia).c_str());
        strcat(Texto, "Hz");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.setDrawColor(piscarMensagem ? 0 : 1);
        u8g2.drawUTF8(distancia, 56, Texto);
        break;      
      case Calculadora_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CALCULADORA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CALCULADORA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Cálculo de RPM");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Tempo de Usinagem");
        u8g2.drawUTF8(6, 49, "3. Conicidade");
        u8g2.drawUTF8(6, 61, "4. Tabela Vc");
        break;
      case Calculadora_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CALCULADORA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CALCULADORA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Tempo de Usinagem");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Cálculo de RPM");
        u8g2.drawUTF8(6, 49, "3. Conicidade");
        u8g2.drawUTF8(6, 61, "4. Tabela Vc");
        break;
      case Calculadora_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CALCULADORA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CALCULADORA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Conicidade");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Cálculo de RPM");
        u8g2.drawUTF8(6, 37, "2. Tempo de Usinagem");
        u8g2.drawUTF8(6, 61, "4. Tabela Vc");
        break;
      case Calculadora_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CALCULADORA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CALCULADORA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Tabela Vc");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Cálculo de RPM");
        u8g2.drawUTF8(6, 37, "2. Tempo de Usinagem");
        u8g2.drawUTF8(6, 49, "3. Conicidade");
        break;
      case CalculoDeRPM:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CÁLCULO DE RPM");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CÁLCULO DE RPM");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 30, 2, 16);
        u8g2.setFont(u8g2_font_7x14_mf);
        u8g2.drawUTF8(9, 43, "RPM = ");
        tamanho = u8g2.getUTF8Width("RPM = ");
        u8g2.drawUTF8(6 + tamanho + 3, 36, "Vc x 1000");
        u8g2.drawLine(45 + 3, 38, 110 + 5, 38);
        u8g2.drawUTF8(5 + tamanho + 3, 51, "    x D "); 
        u8g2.drawLine(16 + tamanho + 3 + 3, 50, 16 + tamanho + 3 + 3, 42);
        u8g2.drawLine(15 + tamanho + 3 + 3, 42, 22 + tamanho + 3 + 3, 42);
        u8g2.drawLine(21 + tamanho + 3 + 3, 50, 21 + tamanho + 3 + 3, 42);
        break;
      case CalculadoraDeRPM_opNeutro:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CÁLCULO DE RPM");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CÁLCULO DE RPM");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_7x14_mf);
        tamanho = u8g2.getUTF8Width("Vc = 999,9 m/min");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30, "Vc =       m/min");
        distancia = distancia + u8g2.getUTF8Width("Vc = ") + ((u8g2.getUTF8Width("999,9") - u8g2.getUTF8Width(String(info.calculoRPM_Vc, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 30, String(info.calculoRPM_Vc, 1).c_str());
        tamanho = u8g2.getUTF8Width("D  = 99,99 mm---");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 45, "D  =       mm");
        distancia = distancia + u8g2.getUTF8Width("D  = ") + ((u8g2.getUTF8Width("99,99") - u8g2.getUTF8Width(String(info.calculoRPM_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 45, String(info.calculoRPM_D, 2).c_str());
        tamanho = u8g2.getUTF8Width("RPM = 9999");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "RPM = ");
        distancia = distancia + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("9999") - u8g2.getUTF8Width(String(info.calculoRPM_Resultado, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 61, String(info.calculoRPM_Resultado, 0).c_str());
        u8g2.drawLine(66, 62, 96, 62);
        u8g2.drawFrame(37, 18, 40, 14);
        u8g2.drawFrame(37, 33, 40, 14);
        break;
      case CalculadoraDeRPM_opVC:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CÁLCULO DE RPM");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CÁLCULO DE RPM");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_7x14_mf);
        tamanho = u8g2.getUTF8Width("Vc = 999,9 m/min");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30, "Vc =       m/min");
        distancia = distancia + u8g2.getUTF8Width("Vc = ") + ((u8g2.getUTF8Width("999,9") - u8g2.getUTF8Width(String(info.calculoRPM_Vc, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 30, String(info.calculoRPM_Vc, 1).c_str());
        tamanho = u8g2.getUTF8Width("D  = 99,99 mm---");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 45, "D  =       mm");
        distancia = distancia + u8g2.getUTF8Width("D  = ") + ((u8g2.getUTF8Width("99,99") - u8g2.getUTF8Width(String(info.calculoRPM_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 45, String(info.calculoRPM_D, 2).c_str());
        tamanho = u8g2.getUTF8Width("RPM = 9999");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "RPM = ");
        distancia = distancia + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("9999") - u8g2.getUTF8Width(String(info.calculoRPM_Resultado, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 61, String(info.calculoRPM_Resultado, 0).c_str());
        u8g2.drawLine(66, 62, 96, 62);
        if (piscarMensagem) u8g2.drawFrame(37, 18, 40, 14);
        u8g2.drawFrame(37, 33, 40, 14);
        break;
      case CalculadoraDeRPM_opD:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CÁLCULO DE RPM");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CÁLCULO DE RPM");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_7x14_mf);
        tamanho = u8g2.getUTF8Width("Vc = 999,9 m/min");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30, "Vc =       m/min");
        distancia = distancia + u8g2.getUTF8Width("Vc = ") + ((u8g2.getUTF8Width("999,9") - u8g2.getUTF8Width(String(info.calculoRPM_Vc, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 30, String(info.calculoRPM_Vc, 1).c_str());
        tamanho = u8g2.getUTF8Width("D  = 99,99 mm---");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 45, "D  =       mm");
        distancia = distancia + u8g2.getUTF8Width("D  = ") + ((u8g2.getUTF8Width("99,99") - u8g2.getUTF8Width(String(info.calculoRPM_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 45, String(info.calculoRPM_D, 2).c_str());
        tamanho = u8g2.getUTF8Width("RPM = 9999");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "RPM = ");
        distancia = distancia + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("9999") - u8g2.getUTF8Width(String(info.calculoRPM_Resultado, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 61, String(info.calculoRPM_Resultado, 0).c_str());
        u8g2.drawLine(66, 62, 96, 62);
        u8g2.drawFrame(37, 18, 40, 14);
        if (piscarMensagem) u8g2.drawFrame(37, 33, 40, 14);
        break;
      case CalculadoraDeRPM_VCSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CÁLCULO DE RPM");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CÁLCULO DE RPM");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_7x14_mf);
        tamanho = u8g2.getUTF8Width("Vc = 999,9 m/min");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30, "Vc =       m/min");
        distancia = distancia + u8g2.getUTF8Width("Vc = ") + ((u8g2.getUTF8Width("999,9") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculoRPM_Vc, 1) : "---.-").c_str()))/2);
        u8g2.drawUTF8(distancia, 30, (piscarMensagem ? String(info.calculoRPM_Vc, 1) : "---.-").c_str());
        tamanho = u8g2.getUTF8Width("D  = 99,99 mm---");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 45, "D  =       mm");
        distancia = distancia + u8g2.getUTF8Width("D  = ") + ((u8g2.getUTF8Width("99,99") - u8g2.getUTF8Width(String(info.calculoRPM_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 45, String(info.calculoRPM_D, 2).c_str());
        tamanho = u8g2.getUTF8Width("RPM = 9999");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "RPM = ");
        distancia = distancia + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("9999") - u8g2.getUTF8Width(String(info.calculoRPM_Resultado, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 61, String(info.calculoRPM_Resultado, 0).c_str());
        u8g2.drawLine(66, 62, 96, 62);
        u8g2.drawFrame(37, 33, 40, 14);
        u8g2.drawFrame(37, 18, 40, 14);
        break;
      case CalculadoraDeRPM_DSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CÁLCULO DE RPM");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CÁLCULO DE RPM");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_7x14_mf);
        tamanho = u8g2.getUTF8Width("Vc = 999,9 m/min");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30, "Vc =       m/min");
        distancia = distancia + u8g2.getUTF8Width("Vc = ") + ((u8g2.getUTF8Width("999,9") - u8g2.getUTF8Width(String(info.calculoRPM_Vc, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 30, String(info.calculoRPM_Vc, 1).c_str());
        tamanho = u8g2.getUTF8Width("D  = 99,99 mm---");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 45, "D  =       mm");
        distancia = distancia + u8g2.getUTF8Width("D  = ") + ((u8g2.getUTF8Width("99,99") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculoRPM_D, 2) : "--.--").c_str()))/2);
        u8g2.drawUTF8(distancia, 45, (piscarMensagem ? String(info.calculoRPM_D, 2) : "--.--").c_str());
        tamanho = u8g2.getUTF8Width("RPM = 9999");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "RPM = ");
        distancia = distancia + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("9999") - u8g2.getUTF8Width(String(info.calculoRPM_Resultado, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 61, String(info.calculoRPM_Resultado, 0).c_str());
        u8g2.drawLine(66, 62, 96, 62);
        u8g2.drawFrame(37, 33, 40, 14);
        u8g2.drawFrame(37, 18, 40, 14);
        break;
      case CalculadoraDeRPM_NomeVariaveis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CÁLCULO DE RPM");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CÁLCULO DE RPM");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 46, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Vc = Vel. de Corte");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25 + 4, "Vc = Vel. de Corte");
        tamanho = u8g2.getUTF8Width("D = Diâmetro");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37 + 4, "D = Diâmetro");
        tamanho = u8g2.getUTF8Width("RPM = Rotações/Min");
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49 + 4, "RPM = Rotações/Min");
        break;
      case CalculoDeTempoUsinagem:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 30, 2, 16);
        u8g2.setFont(u8g2_font_7x14_mf);
        u8g2.drawUTF8(9, 43, "Min = ");
        tamanho = u8g2.getUTF8Width("Min = ");
        u8g2.drawUTF8(6 + tamanho + 3, 36, "    L");
        u8g2.drawLine(45 + 3, 38, 110 + 5, 38);
        u8g2.drawUTF8(5 + tamanho + 3, 51, " RPM x f "); 
        break;
      case CalculoDeTempoUsinagem_opNeutro:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "L   =       mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.9") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_L, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculotempoDeUsinagem_L, 1).c_str());

        u8g2.drawUTF8(6, 37, "RPM =       rpm");
        distancia = 6 + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("99999") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_RPM, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculotempoDeUsinagem_RPM, 0).c_str());

        u8g2.drawUTF8(6, 49, "f   =       mm/v");
        distancia = 6 + u8g2.getUTF8Width("f   = ") + ((u8g2.getUTF8Width("9.99") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_f, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculotempoDeUsinagem_f, 2).c_str());

        u8g2.drawFrame(40, 16, 33, 11);
        u8g2.drawFrame(40, 28, 33, 11);
        u8g2.drawFrame(40, 40, 33, 11);

        strcpy(Texto, "Tempo = ");
        strcat(Texto, String(info.calculotempoDeUsinagem_Resultado, 1).c_str());
        strcat(Texto, " Min");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Tempo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeTempoUsinagem_opL:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "L   =       mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.9") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_L, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculotempoDeUsinagem_L, 1).c_str());

        u8g2.drawUTF8(6, 37, "RPM =       rpm");
        distancia = 6 + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("99999") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_RPM, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculotempoDeUsinagem_RPM, 0).c_str());

        u8g2.drawUTF8(6, 49, "f   =       mm/v");
        distancia = 6 + u8g2.getUTF8Width("f   = ") + ((u8g2.getUTF8Width("9.99") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_f, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculotempoDeUsinagem_f, 2).c_str());

        if (piscarMensagem) u8g2.drawFrame(40, 16, 33, 11);
        u8g2.drawFrame(40, 28, 33, 11);
        u8g2.drawFrame(40, 40, 33, 11);

        strcpy(Texto, "Tempo = ");
        strcat(Texto, String(info.calculotempoDeUsinagem_Resultado, 1).c_str());
        strcat(Texto, " Min");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Tempo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeTempoUsinagem_opRPM:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "L   =       mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.9") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_L, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculotempoDeUsinagem_L, 1).c_str());

        u8g2.drawUTF8(6, 37, "RPM =       rpm");
        distancia = 6 + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("99999") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_RPM, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculotempoDeUsinagem_RPM, 0).c_str());

        u8g2.drawUTF8(6, 49, "f   =       mm/v");
        distancia = 6 + u8g2.getUTF8Width("f   = ") + ((u8g2.getUTF8Width("9.99") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_f, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculotempoDeUsinagem_f, 2).c_str());

        u8g2.drawFrame(40, 16, 33, 11);
        if (piscarMensagem) u8g2.drawFrame(40, 28, 33, 11);
        u8g2.drawFrame(40, 40, 33, 11);

        strcpy(Texto, "Tempo = ");
        strcat(Texto, String(info.calculotempoDeUsinagem_Resultado, 1).c_str());
        strcat(Texto, " Min");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Tempo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeTempoUsinagem_opf:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "L   =       mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.9") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_L, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculotempoDeUsinagem_L, 1).c_str());

        u8g2.drawUTF8(6, 37, "RPM =       rpm");
        distancia = 6 + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("99999") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_RPM, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculotempoDeUsinagem_RPM, 0).c_str());

        u8g2.drawUTF8(6, 49, "f   =       mm/v");
        distancia = 6 + u8g2.getUTF8Width("f   = ") + ((u8g2.getUTF8Width("9.99") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_f, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculotempoDeUsinagem_f, 2).c_str());

        u8g2.drawFrame(40, 16, 33, 11);
        u8g2.drawFrame(40, 28, 33, 11);
        if (piscarMensagem) u8g2.drawFrame(40, 40, 33, 11);

        strcpy(Texto, "Tempo = ");
        strcat(Texto, String(info.calculotempoDeUsinagem_Resultado, 1).c_str());
        strcat(Texto, " Min");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Tempo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeTempoUsinagem_LSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "L   =       mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.9") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculotempoDeUsinagem_L, 1) : "---.-").c_str()))/2);
        u8g2.drawUTF8(distancia, 25, (piscarMensagem ? String(info.calculotempoDeUsinagem_L, 1) : "---.-").c_str());

        u8g2.drawUTF8(6, 37, "RPM =       rpm");
        distancia = 6 + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("99999") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_RPM, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculotempoDeUsinagem_RPM, 0).c_str());

        u8g2.drawUTF8(6, 49, "f   =       mm/v");
        distancia = 6 + u8g2.getUTF8Width("f   = ") + ((u8g2.getUTF8Width("9.99") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_f, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculotempoDeUsinagem_f, 2).c_str());

        u8g2.drawFrame(40, 16, 33, 11);
        u8g2.drawFrame(40, 28, 33, 11);
        u8g2.drawFrame(40, 40, 33, 11);

        strcpy(Texto, "Tempo = ");
        strcat(Texto, String(info.calculotempoDeUsinagem_Resultado, 1).c_str());
        strcat(Texto, " Min");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Tempo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeTempoUsinagem_RPMSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "L   =       mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.9") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_L, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculotempoDeUsinagem_L, 1).c_str());

        u8g2.drawUTF8(6, 37, "RPM =       rpm");
        distancia = 6 + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("9999") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculotempoDeUsinagem_RPM, 0) : "-----").c_str()))/2);
        u8g2.drawUTF8(distancia, 37, (piscarMensagem ? String(info.calculotempoDeUsinagem_RPM, 0) : "----").c_str());

        u8g2.drawUTF8(6, 49, "f   =       mm/v");
        distancia = 6 + u8g2.getUTF8Width("f   = ") + ((u8g2.getUTF8Width("9.99") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_f, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculotempoDeUsinagem_f, 2).c_str());

        u8g2.drawFrame(40, 16, 33, 11);
        u8g2.drawFrame(40, 28, 33, 11);
        u8g2.drawFrame(40, 40, 33, 11);

        strcpy(Texto, "Tempo = ");
        strcat(Texto, String(info.calculotempoDeUsinagem_Resultado, 1).c_str());
        strcat(Texto, " Min");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Tempo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeTempoUsinagem_fSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "L   =       mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.9") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_L, 1).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculotempoDeUsinagem_L, 1).c_str());

        u8g2.drawUTF8(6, 37, "RPM =       rpm");
        distancia = 6 + u8g2.getUTF8Width("RPM = ") + ((u8g2.getUTF8Width("99999") - u8g2.getUTF8Width(String(info.calculotempoDeUsinagem_RPM, 0).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculotempoDeUsinagem_RPM, 0).c_str());

        u8g2.drawUTF8(6, 49, "f   =       mm/v");
        distancia = 6 + u8g2.getUTF8Width("f   = ") + ((u8g2.getUTF8Width("9.99") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculotempoDeUsinagem_f, 2) : "-.--").c_str()))/2);
        u8g2.drawUTF8(distancia, 49, (piscarMensagem ? String(info.calculotempoDeUsinagem_f, 2) : "-.--").c_str());

        u8g2.drawFrame(40, 16, 33, 11);
        u8g2.drawFrame(40, 28, 33, 11);
        u8g2.drawFrame(40, 40, 33, 11);

        strcpy(Texto, "Tempo = ");
        strcat(Texto, String(info.calculotempoDeUsinagem_Resultado, 1).c_str());
        strcat(Texto, " Min");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Tempo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeTempoUsinagem_NomeVariaveis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TEMPO DE USINA.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TEMPO DE USINA.");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 46, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("L = Comprimento(mm)");
        distancia = (124 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25 + 4, "L = Comprimento(mm)");
        tamanho = u8g2.getUTF8Width("RPM = Rotações/min");
        distancia = (124 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37 + 4, "RPM = Rotações/min");
        tamanho = u8g2.getUTF8Width("Avanço(f) = mm/volta");
        distancia = (124 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49 + 4, "Avanço(f) = mm/volta");
        break;
      case CalculoDeAnguloDeConicidade:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 30, 2, 16);
        u8g2.setFont(u8g2_font_7x14_mf);
        u8g2.drawUTF8(4, 43, "tg(Â) = ");
        tamanho = u8g2.getUTF8Width("tg(Â) = ");
        u8g2.drawUTF8(4 + tamanho + 3, 36, " D - d");
        u8g2.drawLine(55 + 3, 38, 110 + 5, 38);
        u8g2.drawUTF8(5 + tamanho + 3, 51, " 2 x L"); 
        break;
      case CalculoDeAnguloDeConicidade_opNeutro:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "D   =        mm");
        distancia = 6 + u8g2.getUTF8Width("D   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculoDeAnguloDeConicidade_D, 2).c_str());

        u8g2.drawUTF8(6, 37, "d   =        mm");
        distancia = 6 + u8g2.getUTF8Width("d   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_d, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculoDeAnguloDeConicidade_d, 2).c_str());

        u8g2.drawUTF8(6, 49, "L   =        mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_L, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculoDeAnguloDeConicidade_L, 2).c_str());

        u8g2.drawFrame(40, 16, 40, 11);
        u8g2.drawFrame(40, 28, 40, 11);
        u8g2.drawFrame(40, 40, 40, 11);

        strcpy(Texto, "Ângulo = ");
        strcat(Texto, String(info.calculoDeAnguloDeConicidade_Resultado, 1).c_str());
        strcat(Texto, "º");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Ângulo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeAnguloDeConicidade_opD:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "D   =        mm");
        distancia = 6 + u8g2.getUTF8Width("D   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculoDeAnguloDeConicidade_D, 2).c_str());

        u8g2.drawUTF8(6, 37, "d   =        mm");
        distancia = 6 + u8g2.getUTF8Width("d   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_d, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculoDeAnguloDeConicidade_d, 2).c_str());

        u8g2.drawUTF8(6, 49, "L   =        mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_L, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculoDeAnguloDeConicidade_L, 2).c_str());

        if (piscarMensagem) u8g2.drawFrame(40, 16, 40, 11);
        u8g2.drawFrame(40, 28, 40, 11);
        u8g2.drawFrame(40, 40, 40, 11);

        strcpy(Texto, "Ângulo = ");
        strcat(Texto, String(info.calculoDeAnguloDeConicidade_Resultado, 1).c_str());
        strcat(Texto, "º");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Ângulo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeAnguloDeConicidade_opd:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "D   =        mm");
        distancia = 6 + u8g2.getUTF8Width("D   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculoDeAnguloDeConicidade_D, 2).c_str());

        u8g2.drawUTF8(6, 37, "d   =        mm");
        distancia = 6 + u8g2.getUTF8Width("d   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_d, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculoDeAnguloDeConicidade_d, 2).c_str());

        u8g2.drawUTF8(6, 49, "L   =        mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_L, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculoDeAnguloDeConicidade_L, 2).c_str());

        u8g2.drawFrame(40, 16, 40, 11);
        if (piscarMensagem) u8g2.drawFrame(40, 28, 40, 11);
        u8g2.drawFrame(40, 40, 40, 11);

        strcpy(Texto, "Ângulo = ");
        strcat(Texto, String(info.calculoDeAnguloDeConicidade_Resultado, 1).c_str());
        strcat(Texto, "º");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Ângulo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeAnguloDeConicidade_opL:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "D   =        mm");
        distancia = 6 + u8g2.getUTF8Width("D   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculoDeAnguloDeConicidade_D, 2).c_str());

        u8g2.drawUTF8(6, 37, "d   =        mm");
        distancia = 6 + u8g2.getUTF8Width("d   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_d, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculoDeAnguloDeConicidade_d, 2).c_str());

        u8g2.drawUTF8(6, 49, "L   =        mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_L, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculoDeAnguloDeConicidade_L, 2).c_str());

        u8g2.drawFrame(40, 16, 40, 11);
        u8g2.drawFrame(40, 28, 40, 11);
        if (piscarMensagem) u8g2.drawFrame(40, 40, 40, 11);

        strcpy(Texto, "Ângulo = ");
        strcat(Texto, String(info.calculoDeAnguloDeConicidade_Resultado, 1).c_str());
        strcat(Texto, "º");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Ângulo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeAnguloDeConicidade_DSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "D   =        mm");
        distancia = 6 + u8g2.getUTF8Width("D   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculoDeAnguloDeConicidade_D, 2) : "---.--").c_str()))/2);
        u8g2.drawUTF8(distancia, 25, (piscarMensagem ? String(info.calculoDeAnguloDeConicidade_D, 2) : "---.--").c_str());

        u8g2.drawUTF8(6, 37, "d   =        mm");
        distancia = 6 + u8g2.getUTF8Width("d   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_d, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculoDeAnguloDeConicidade_d, 2).c_str());

        u8g2.drawUTF8(6, 49, "L   =        mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_L, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculoDeAnguloDeConicidade_L, 2).c_str());

        u8g2.drawFrame(40, 16, 40, 11);
        u8g2.drawFrame(40, 28, 40, 11);
        u8g2.drawFrame(40, 40, 40, 11);

        strcpy(Texto, "Ângulo = ");
        strcat(Texto, String(info.calculoDeAnguloDeConicidade_Resultado, 1).c_str());
        strcat(Texto, "º");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Ângulo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeAnguloDeConicidade_dSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "D   =        mm");
        distancia = 6 + u8g2.getUTF8Width("D   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculoDeAnguloDeConicidade_D, 2).c_str());

        u8g2.drawUTF8(6, 37, "d   =        mm");
        distancia = 6 + u8g2.getUTF8Width("d   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculoDeAnguloDeConicidade_d, 2) : "---.--").c_str()))/2);
        u8g2.drawUTF8(distancia, 37, (piscarMensagem ? String(info.calculoDeAnguloDeConicidade_d, 2) : "---.--").c_str());

        u8g2.drawUTF8(6, 49, "L   =        mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_L, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 49, String(info.calculoDeAnguloDeConicidade_L, 2).c_str());

        u8g2.drawFrame(40, 16, 40, 11);
        u8g2.drawFrame(40, 28, 40, 11);
        u8g2.drawFrame(40, 40, 40, 11);

        strcpy(Texto, "Ângulo = ");
        strcat(Texto, String(info.calculoDeAnguloDeConicidade_Resultado, 1).c_str());
        strcat(Texto, "º");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Ângulo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeAnguloDeConicidade_LSelec:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);

        u8g2.drawUTF8(6, 25, "D   =        mm");
        distancia = 6 + u8g2.getUTF8Width("D   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_D, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 25, String(info.calculoDeAnguloDeConicidade_D, 2).c_str());

        u8g2.drawUTF8(6, 37, "d   =        mm");
        distancia = 6 + u8g2.getUTF8Width("d   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width(String(info.calculoDeAnguloDeConicidade_d, 2).c_str()))/2);
        u8g2.drawUTF8(distancia, 37, String(info.calculoDeAnguloDeConicidade_d, 2).c_str());

        u8g2.drawUTF8(6, 49, "L   =        mm");
        distancia = 6 + u8g2.getUTF8Width("L   = ") + ((u8g2.getUTF8Width("999.99") - u8g2.getUTF8Width((piscarMensagem ? String(info.calculoDeAnguloDeConicidade_L, 2) : "---.--").c_str()))/2);
        u8g2.drawUTF8(distancia, 49, (piscarMensagem ? String(info.calculoDeAnguloDeConicidade_L, 2) : "---.--").c_str());

        u8g2.drawFrame(40, 16, 40, 11);
        u8g2.drawFrame(40, 28, 40, 11);
        u8g2.drawFrame(40, 40, 40, 11);

        strcpy(Texto, "Ângulo = ");
        strcat(Texto, String(info.calculoDeAnguloDeConicidade_Resultado, 1).c_str());
        strcat(Texto, "º");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (123 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        u8g2.drawLine(distancia + u8g2.getUTF8Width("Ângulo = ") - 2, 62, distancia + tamanho, 62);
        break;
      case CalculoDeAnguloDeConicidade_NomeVariaveis:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CONICIDADE");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CONICIDADE");
        u8g2.setDrawColor(1);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 46, 2, 16);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("L = Comprimento(mm)");
        distancia = (124 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25 + 4, "L = Comprimento(mm)");
        tamanho = u8g2.getUTF8Width("D = Diâm. Maior(mm)");
        distancia = (124 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37 + 4, "D = Diâm. Maior(mm)");
        tamanho = u8g2.getUTF8Width("d = Diâm. Menor(mm)");
        distancia = (124 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49 + 4, "d = Diâm. Menor(mm)");
        break;
      case TabelaVc_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TABELA VC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TABELA VC");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "1. Aço Rápido(HSS)");
        u8g2.setDrawColor(1);
        tamanho = u8g2.getUTF8Width("Ferramenta de Corte:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 23, "Ferramenta de Corte:");
        u8g2.drawLine(distancia, 24, distancia + tamanho - 2, 24);
        u8g2.drawUTF8(6, 49, "2. Metal Duro(Desb.)");
        u8g2.drawUTF8(6, 61, "3. Metal Duro(Acab.)");
        break;
      case TabelaVc_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TABELA VC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TABELA VC");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "2. Metal Duro(Desb.)");
        u8g2.setDrawColor(1);
        tamanho = u8g2.getUTF8Width("Ferramenta de Corte:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 23, "Ferramenta de Corte:");
        u8g2.drawLine(distancia, 24, distancia + tamanho - 2, 24);
        u8g2.drawUTF8(6, 37, "1. Aço Rápido(HSS)");
        u8g2.drawUTF8(6, 61, "3. Metal Duro(Acab.)");
        break;
      case TabelaVc_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TABELA VC");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TABELA VC");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "3. Metal Duro(Acab.)");
        u8g2.setDrawColor(1);
        tamanho = u8g2.getUTF8Width("Ferramenta de Corte:");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 23, "Ferramenta de Corte:");
        u8g2.drawLine(distancia, 24, distancia + tamanho - 2, 24);
        u8g2.drawUTF8(6, 37, "1. Aço Rápido(HSS)");
        u8g2.drawUTF8(6, 49, "2. Metal Duro(Desb.)");
        break;
      case TabelaVc_AcoRapidoT1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 9);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AÇO RÁPIDO(HSS)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AÇO RÁPIDO(HSS)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("MATERIAL");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "MATERIAL"); 
        tamanho = u8g2.getUTF8Width("AÇO 1020");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "AÇO 1020"); 
        tamanho = u8g2.getUTF8Width("AÇO 1045");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "AÇO 1045"); 
        tamanho = u8g2.getUTF8Width("AÇO 4340");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "AÇO 4340"); 

        tamanho = u8g2.getUTF8Width("VC");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "VC"); 
        tamanho = u8g2.getUTF8Width("30");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "30"); 
        tamanho = u8g2.getUTF8Width("25");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "25"); 
        tamanho = u8g2.getUTF8Width("18");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "18");
        break;
      case TabelaVc_AcoRapidoT2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 9, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AÇO RÁPIDO(HSS)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AÇO RÁPIDO(HSS)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("INOX 304");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "INOX 304"); 
        tamanho = u8g2.getUTF8Width("Ferro Fundido");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Ferro Fundido"); 
        tamanho = u8g2.getUTF8Width("Titânio (Geral)");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Titânio (Geral)"); 
        tamanho = u8g2.getUTF8Width("Alumínio Puro");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Alumínio Puro"); 

        tamanho = u8g2.getUTF8Width("15");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "15"); 
        tamanho = u8g2.getUTF8Width("18");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "18"); 
        tamanho = u8g2.getUTF8Width("12");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "12"); 
        tamanho = u8g2.getUTF8Width("80");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "80");
        break;
      case TabelaVc_AcoRapidoT3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 19, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AÇO RÁPIDO(HSS)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AÇO RÁPIDO(HSS)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("Duralumínio");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Duralumínio"); 
        tamanho = u8g2.getUTF8Width("Latão");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Latão"); 
        tamanho = u8g2.getUTF8Width("Bronze");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Bronze"); 
        tamanho = u8g2.getUTF8Width("Cobre");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Cobre"); 

        tamanho = u8g2.getUTF8Width("60");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "60"); 
        tamanho = u8g2.getUTF8Width("50");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "50"); 
        tamanho = u8g2.getUTF8Width("45");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "45"); 
        tamanho = u8g2.getUTF8Width("40");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "40");
        break;
      case TabelaVc_AcoRapidoT4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 29, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AÇO RÁPIDO(HSS)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AÇO RÁPIDO(HSS)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("Nylon");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Nylon"); 
        tamanho = u8g2.getUTF8Width("Polyacetal");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Polyacetal"); 
        tamanho = u8g2.getUTF8Width("Teflon (PTFE)");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Teflon (PTFE)"); 
        tamanho = u8g2.getUTF8Width("Acrílico");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Acrílico"); 

        tamanho = u8g2.getUTF8Width("40");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "40"); 
        tamanho = u8g2.getUTF8Width("45");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "45"); 
        tamanho = u8g2.getUTF8Width("50");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "50"); 
        tamanho = u8g2.getUTF8Width("25");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "25");
        break;
      case TabelaVc_AcoRapidoT5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 39, 2, 9);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("AÇO RÁPIDO(HSS)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "AÇO RÁPIDO(HSS)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("PVC");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "PVC"); 
        tamanho = u8g2.getUTF8Width("Celeron");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Celeron"); 
        tamanho = u8g2.getUTF8Width("Metais Leves");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Metais Leves"); 
        tamanho = u8g2.getUTF8Width("Plásticos");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Plásticos"); 

        tamanho = u8g2.getUTF8Width("40");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "40"); 
        tamanho = u8g2.getUTF8Width("40");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "40"); 
        tamanho = u8g2.getUTF8Width("50");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "50"); 
        tamanho = u8g2.getUTF8Width("30");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "30");
        break;
      case TabelaVc_MetalDuroDesbasteT1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 9);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (DESBASTE)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (DESBASTE)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("MATERIAL");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "MATERIAL"); 
        tamanho = u8g2.getUTF8Width("AÇO 1020");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "AÇO 1020"); 
        tamanho = u8g2.getUTF8Width("AÇO 1045");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "AÇO 1045"); 
        tamanho = u8g2.getUTF8Width("AÇO 4340");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "AÇO 4340"); 

        tamanho = u8g2.getUTF8Width("VC");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "VC"); 
        tamanho = u8g2.getUTF8Width("100");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "100"); 
        tamanho = u8g2.getUTF8Width("85");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "85"); 
        tamanho = u8g2.getUTF8Width("65");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "65");
        break;
      case TabelaVc_MetalDuroDesbasteT2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 9, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (DESBASTE)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (DESBASTE)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("INOX 304");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "INOX 304"); 
        tamanho = u8g2.getUTF8Width("Ferro Fundido");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Ferro Fundido"); 
        tamanho = u8g2.getUTF8Width("Titânio (Geral)");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Titânio (Geral)"); 
        tamanho = u8g2.getUTF8Width("Alumínio Puro");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Alumínio Puro"); 

        tamanho = u8g2.getUTF8Width("75");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "75"); 
        tamanho = u8g2.getUTF8Width("70");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "70"); 
        tamanho = u8g2.getUTF8Width("45");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "45"); 
        tamanho = u8g2.getUTF8Width("300");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "300");
        break;
      case TabelaVc_MetalDuroDesbasteT3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 19, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (DESBASTE)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (DESBASTE)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("Duralumínio");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Duralumínio"); 
        tamanho = u8g2.getUTF8Width("Latão");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Latão"); 
        tamanho = u8g2.getUTF8Width("Bronze");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Bronze"); 
        tamanho = u8g2.getUTF8Width("Cobre");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Cobre"); 

        tamanho = u8g2.getUTF8Width("250");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "250"); 
        tamanho = u8g2.getUTF8Width("180");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "180"); 
        tamanho = u8g2.getUTF8Width("150");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "150"); 
        tamanho = u8g2.getUTF8Width("120");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "120");
        break;
      case TabelaVc_MetalDuroDesbasteT4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 29, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (DESBASTE)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (DESBASTE)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("Nylon");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Nylon"); 
        tamanho = u8g2.getUTF8Width("Polyacetal");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Polyacetal"); 
        tamanho = u8g2.getUTF8Width("Teflon (PTFE)");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Teflon (PTFE)"); 
        tamanho = u8g2.getUTF8Width("Acrílico");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Acrílico"); 

        tamanho = u8g2.getUTF8Width("120");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "120"); 
        tamanho = u8g2.getUTF8Width("130");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "130"); 
        tamanho = u8g2.getUTF8Width("150");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "150"); 
        tamanho = u8g2.getUTF8Width("80");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "80");
        break;
      case TabelaVc_MetalDuroDesbasteT5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 39, 2, 9);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (DESBASTE)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (DESBASTE)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("PVC");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "PVC"); 
        tamanho = u8g2.getUTF8Width("Celeron");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Celeron"); 
        tamanho = u8g2.getUTF8Width("Metais Leves");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Metais Leves"); 
        tamanho = u8g2.getUTF8Width("Plásticos");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Plásticos"); 

        tamanho = u8g2.getUTF8Width("120");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "120"); 
        tamanho = u8g2.getUTF8Width("100");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "100"); 
        tamanho = u8g2.getUTF8Width("200");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "200"); 
        tamanho = u8g2.getUTF8Width("100");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "100");
        break;
      case TabelaVc_MetalDuroAcabamentoT1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 9);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (ACABAMENTO)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (ACABAMENTO)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("MATERIAL");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "MATERIAL"); 
        tamanho = u8g2.getUTF8Width("AÇO 1020");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "AÇO 1020"); 
        tamanho = u8g2.getUTF8Width("AÇO 1045");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "AÇO 1045"); 
        tamanho = u8g2.getUTF8Width("AÇO 4340");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "AÇO 4340"); 

        tamanho = u8g2.getUTF8Width("VC");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "VC"); 
        tamanho = u8g2.getUTF8Width("130");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "130"); 
        tamanho = u8g2.getUTF8Width("110");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "110"); 
        tamanho = u8g2.getUTF8Width("85");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "85");
        break;
      case TabelaVc_MetalDuroAcabamentoT2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 9, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (ACABAMENTO)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (ACABAMENTO)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("INOX 304");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "INOX 304"); 
        tamanho = u8g2.getUTF8Width("Ferro Fundido");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Ferro Fundido"); 
        tamanho = u8g2.getUTF8Width("Titânio (Geral)");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Titânio (Geral)"); 
        tamanho = u8g2.getUTF8Width("Alumínio Puro");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Alumínio Puro"); 

        tamanho = u8g2.getUTF8Width("100");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "100"); 
        tamanho = u8g2.getUTF8Width("90");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "90"); 
        tamanho = u8g2.getUTF8Width("60");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "60"); 
        tamanho = u8g2.getUTF8Width("450");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "450");
        break;
      case TabelaVc_MetalDuroAcabamentoT3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 19, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (ACABAMENTO)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (ACABAMENTO)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("Duralumínio");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Duralumínio"); 
        tamanho = u8g2.getUTF8Width("Latão");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Latão"); 
        tamanho = u8g2.getUTF8Width("Bronze");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Bronze"); 
        tamanho = u8g2.getUTF8Width("Cobre");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Cobre"); 

        tamanho = u8g2.getUTF8Width("350");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "350"); 
        tamanho = u8g2.getUTF8Width("250");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "250"); 
        tamanho = u8g2.getUTF8Width("200");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "200"); 
        tamanho = u8g2.getUTF8Width("180");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "180");
        break;
      case TabelaVc_MetalDuroAcabamentoT4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 29, 2, 10);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (ACABAMENTO)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (ACABAMENTO)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("Nylon");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Nylon"); 
        tamanho = u8g2.getUTF8Width("Polyacetal");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Polyacetal"); 
        tamanho = u8g2.getUTF8Width("Teflon (PTFE)");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Teflon (PTFE)"); 
        tamanho = u8g2.getUTF8Width("Acrílico");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Acrílico"); 

        tamanho = u8g2.getUTF8Width("180");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "180"); 
        tamanho = u8g2.getUTF8Width("180");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "180"); 
        tamanho = u8g2.getUTF8Width("200");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "200"); 
        tamanho = u8g2.getUTF8Width("120");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "120");
        break;
      case TabelaVc_MetalDuroAcabamentoT5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14 + 39, 2, 9);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MD (ACABAMENTO)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MD (ACABAMENTO)");
        u8g2.setDrawColor(1);
        u8g2.drawLine(99, 14, 99, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);

        tamanho = u8g2.getUTF8Width("PVC");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "PVC"); 
        tamanho = u8g2.getUTF8Width("Celeron");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Celeron"); 
        tamanho = u8g2.getUTF8Width("Metais Leves");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Metais Leves"); 
        tamanho = u8g2.getUTF8Width("Plásticos");
        distancia = (98 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Plásticos"); 

        tamanho = u8g2.getUTF8Width("160");
        distancia = 101 + ((22 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 22, "160"); 
        tamanho = u8g2.getUTF8Width("150");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "150"); 
        tamanho = u8g2.getUTF8Width("300");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "300"); 
        tamanho = u8g2.getUTF8Width("150");
        distancia = 101 + ((22 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "150");
        break;
      case AnaliseStatusT1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("STATUS GERAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "STATUS GERAL");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("ESP32 S3");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "ESP32 S3"); 
        tamanho = u8g2.getUTF8Width("IHM");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "IHM"); 
        tamanho = u8g2.getUTF8Width("Termopar");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Termopar"); 
        tamanho = u8g2.getUTF8Width("DHT11");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "DHT11"); 

        tamanho = u8g2.getUTF8Width("Operante");
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, "Operante"); 
        tamanho = u8g2.getUTF8Width("Operante");
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "Operante"); 
        tamanho = u8g2.getUTF8Width(status[info.statusTermopar]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, status[info.statusTermopar]);
        tamanho = u8g2.getUTF8Width(status[info.statusDHT11]);
        distancia = 65 + ((60 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 61, status[info.statusDHT11]); 
        break;
      case AnaliseStatusT2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 26, 2, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("STATUS GERAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "STATUS GERAL");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("ZMPT(RS)");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "ZMPT(RS)"); 
        tamanho = u8g2.getUTF8Width("ZMPT(ST)");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "ZMPT(ST)"); 
        tamanho = u8g2.getUTF8Width("PZEM-004T");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "PZEM-004T"); 
        tamanho = u8g2.getUTF8Width("S. HALL");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "S. HALL"); 

        tamanho = u8g2.getUTF8Width(status[info.statusZMPT_RS]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, status[info.statusZMPT_RS]); 
        tamanho = u8g2.getUTF8Width(status[info.statusZMPT_ST]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, status[info.statusZMPT_ST]); 
        tamanho = u8g2.getUTF8Width(status[info.statusPZEM004T]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, status[info.statusPZEM004T]);
        tamanho = u8g2.getUTF8Width(status[info.statusSensorHALL]);
        distancia = 65 + ((60 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 61, status[info.statusSensorHALL]); 
        break;
      case AnaliseStatusT3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 38, 2, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("STATUS GERAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "STATUS GERAL");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("Micro SD");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Micro SD"); 
        tamanho = u8g2.getUTF8Width("VL53L0X");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "VL53L0X"); 
        tamanho = u8g2.getUTF8Width("ADXL Torno");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "ADXL Torno"); 
        tamanho = u8g2.getUTF8Width("ADXL Pain.");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "ADXL Pain."); 

        tamanho = u8g2.getUTF8Width(status[info.statusMicroSD]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, status[info.statusMicroSD]); 
        tamanho = u8g2.getUTF8Width(status[info.statusVL53L0X]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, status[info.statusVL53L0X]); 
        tamanho = u8g2.getUTF8Width(status[info.statusADXL_Torno]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, status[info.statusADXL_Torno]);
        tamanho = u8g2.getUTF8Width(status[info.statusADXL_Painel]);
        distancia = 65 + ((60 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 61, status[info.statusADXL_Painel]); 
        break;
      case AnaliseStatusT4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 49, 2, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("STATUS GERAL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "STATUS GERAL");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("RTC");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "RTC"); 
        tamanho = u8g2.getUTF8Width("FC22");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "FC22"); 
        tamanho = u8g2.getUTF8Width("WIFI");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "WIFI"); 
        tamanho = u8g2.getUTF8Width("");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, ""); 

        tamanho = u8g2.getUTF8Width(status[info.statusRTC]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, status[info.statusRTC]); 
        tamanho = u8g2.getUTF8Width(status[info.statusFC22]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, status[info.statusFC22]); 
        tamanho = u8g2.getUTF8Width(status[info.statusWIFI]);
        distancia = 65 + ((60 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, status[info.statusWIFI]);
        tamanho = u8g2.getUTF8Width("");
        distancia = 65 + ((60 - tamanho) / 2) ;
        u8g2.drawUTF8(distancia, 61, ""); 
        break;
      case Seguranca_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SEGURANÇA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SEGURANÇA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Últimas Falhas");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Cartão SD");
        u8g2.drawUTF8(6, 49, "");
        strcpy(Texto, "Intertrava.: ");
        // strcat(Texto, info.estadoContatores[0] ? "aberto" : "fechado"); // nessa versão do código o intertravamento com o torno nn foi conectado
        strcat(Texto, "descon.");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case Seguranca_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("SEGURANÇA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "SEGURANÇA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Cartão SD");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Últimas Falhas");
        u8g2.drawUTF8(6, 49, "");
        strcpy(Texto, "Intertrava.: ");
        // strcat(Texto, info.estadoContatores[0] ? "aberto" : "fechado"); // nessa versão do código o intertravamento com o torno nn foi conectado
        strcat(Texto, "descon.");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case LimitesT1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 14, 2, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("LIMITES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "LIMITES");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.drawLine(95, 14, 95, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("COMPONENTE");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "COMPONENTE"); 
        tamanho = u8g2.getUTF8Width("T. RTC");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "T. RTC"); 
        tamanho = u8g2.getUTF8Width("T. Painel");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "T. Painel"); 
        tamanho = u8g2.getUTF8Width("T. Torno");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "T. Torno"); 

        tamanho = u8g2.getUTF8Width("MÍN");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, "MÍN"); 
        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "---"); 
        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "---");
        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "---"); 

        tamanho = u8g2.getUTF8Width("MÁX");
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, "MÁX"); 
        tamanho = u8g2.getUTF8Width(String(info.limiteTempRTC, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, String(info.limiteTempRTC, 0).c_str()); 
        tamanho = u8g2.getUTF8Width(String(info.limiteTempPainel, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, String(info.limiteTempPainel, 0).c_str());
        tamanho = u8g2.getUTF8Width(String(info.limiteTempTorno, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, String(info.limiteTempTorno, 0).c_str()); 
        break;
      case LimitesT2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 26, 2, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("LIMITES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "LIMITES");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.drawLine(95, 14, 95, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("Fumaça");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Fumaça"); 
        tamanho = u8g2.getUTF8Width("Umidade");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Umidade"); 
        tamanho = u8g2.getUTF8Width("Vibra. P.");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "Vibra. P."); 
        tamanho = u8g2.getUTF8Width("Vibra. T.");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Vibra. T."); 

        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, "---"); 
        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, "---"); 
        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "---");
        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, "---"); 

        tamanho = u8g2.getUTF8Width(String(info.limiteFumacaEGas, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, String(info.limiteFumacaEGas, 0).c_str()); 
        tamanho = u8g2.getUTF8Width(String(info.limiteUmidadePainel, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, String(info.limiteUmidadePainel, 0).c_str()); 
        tamanho = u8g2.getUTF8Width(String(info.limiteVibracaoPainel, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, String(info.limiteVibracaoPainel, 0).c_str());
        tamanho = u8g2.getUTF8Width(String(info.limiteVibracaoTorno, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, String(info.limiteVibracaoTorno, 0).c_str()); 
        break;
      case LimitesT3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 38, 2, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("LIMITES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "LIMITES");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.drawLine(95, 14, 95, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("Tensão");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "Tensão"); 
        tamanho = u8g2.getUTF8Width("Corrente");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 35, "Corrente"); 
        tamanho = u8g2.getUTF8Width("FP");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 48, "FP"); 
        tamanho = u8g2.getUTF8Width("Frequência");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, "Frequência"); 

        tamanho = u8g2.getUTF8Width(String(220 - info.limiteTensao, 0).c_str());
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, String(220 - info.limiteTensao, 0).c_str()); 
        tamanho = u8g2.getUTF8Width(String(info.correnteNominal - info.limiteCorrente, 0).c_str());
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, String(info.correnteNominal - info.limiteCorrente, 0).c_str()); 
        tamanho = u8g2.getUTF8Width(String(info.limiteFP, 0).c_str());
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, String(info.limiteFP, 0).c_str());
        tamanho = u8g2.getUTF8Width(String(60 - info.limiteFrequencia, 0).c_str());
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, String(60 - info.limiteFrequencia, 0).c_str()); 

        tamanho = u8g2.getUTF8Width(String(220 + info.limiteTensao, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, String(220 + info.limiteTensao, 0).c_str()); 
        tamanho = u8g2.getUTF8Width(String(info.correnteNominal + info.limiteCorrente, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 35, String(info.correnteNominal + info.limiteCorrente, 0).c_str()); 
        tamanho = u8g2.getUTF8Width("---");
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 48, "---");
        tamanho = u8g2.getUTF8Width(String(60 + info.limiteFrequencia, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 61, String(60 + info.limiteFrequencia, 0).c_str()); 
        break;
      case LimitesT4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.drawFrame(123, 14, 4, 49);
        u8g2.drawFrame(124, 49, 2, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("LIMITES");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "LIMITES");
        u8g2.setDrawColor(1);
        u8g2.drawLine(65, 14, 65, 62);
        u8g2.drawLine(95, 14, 95, 62);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawLine(1, 25, 121, 25);
        u8g2.drawLine(1, 38, 121, 38);
        u8g2.drawLine(1, 51, 121, 51);
        
        tamanho = u8g2.getUTF8Width("T. ESP32");
        distancia = (66 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 22, "T. ESP32"); 

        tamanho = u8g2.getUTF8Width("---");
        distancia = 65 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, "---"); 
        tamanho = u8g2.getUTF8Width(String(info.limiteTempEsp, 0).c_str());
        distancia = 95 + ((30 - tamanho) / 2);
        u8g2.drawUTF8(distancia, 22, String(info.limiteTempEsp, 0).c_str()); 
        break;
      case SegurancaCartaoSD:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("CARTÃO SD");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "CARTÃO SD");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);
        strcpy(Texto, "Retrofit Torno");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, Texto);
        u8g2.drawLine(distancia, 26, distancia + tamanho - 2, 26);
        strcpy(Texto, "Tamanho SD: ");
        strcat(Texto, String(info.tamanhoSD).c_str());
        strcat(Texto, " MB");
        u8g2.drawUTF8(5, 37, Texto);
        strcpy(Texto, "Espaço: ");
        strcat(Texto, String(info.espacoLivreSD).c_str());
        strcat(Texto, " MB");
        u8g2.drawUTF8(5, 49, Texto);
        strcpy(Texto, "Status: ");
        strcat(Texto, status[info.statusEspecificoSD]);
        u8g2.drawUTF8(5, 61, Texto);
        break;
      case UltimasFalhas:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("ULTIMAS FALHAS");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "ULTIMAS FALHAS");
        u8g2.setDrawColor(1);
        u8g2.setFont(u8g2_font_6x10_mf);

        if (info.ultimosErros[0] != 0) {
          strcpy(Texto, "ERRO ");
          strcat(Texto, String(info.ultimosErros[0]).c_str());
          strcat(Texto, " (");
          strcat(Texto, info.horarioDosUltimosErros[0].c_str());
          strcat(Texto, ")");
        } else { strcpy(Texto, "ERRO --- (--:--:--)"); }
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 25, Texto);

        if (info.ultimosErros[1] != 0) {
          strcpy(Texto, "ERRO ");
          strcat(Texto, String(info.ultimosErros[1]).c_str());
          strcat(Texto, " (");
          strcat(Texto, info.horarioDosUltimosErros[1].c_str());
          strcat(Texto, ")");
        } else { strcpy(Texto, "ERRO --- (--:--:--)"); }
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 37, Texto);

        if (info.ultimosErros[2] != 0) {
          strcpy(Texto, "ERRO ");
          strcat(Texto, String(info.ultimosErros[2]).c_str());
          strcat(Texto, " (");
          strcat(Texto, info.horarioDosUltimosErros[2].c_str());
          strcat(Texto, ")");
        } else { strcpy(Texto, "ERRO --- (--:--:--)"); }
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, Texto);

        if (info.ultimosErros[3] != 0) {
          strcpy(Texto, "ERRO ");
          strcat(Texto, String(info.ultimosErros[3]).c_str());
          strcat(Texto, " (");
          strcat(Texto, info.horarioDosUltimosErros[3].c_str());
          strcat(Texto, ")");
        } else { strcpy(Texto, "ERRO --- (--:--:--)"); }
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case Monitoramento_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MONITORAMENTO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MONITORAMENTO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Rede Elétrica");

          strcpy(Texto, info.statusSimplesRedeEletrica ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 24, Texto);

        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Painel Eletrô.");

          strcpy(Texto, info.statusSimplesPainel ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 37, Texto);

        u8g2.drawUTF8(6, 49, "3. Torno Mecânico");

          strcpy(Texto, info.statusSimplesTorno ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 49, Texto);   

        strcpy(Texto, "Painel: ");
        strcat(Texto, info.distancia_mm_VL53L0X > 80 ? "Aberto" : "Fechado");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case Monitoramento_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MONITORAMENTO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MONITORAMENTO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Painel Eletrô.");
          strcpy(Texto, info.statusSimplesPainel ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 37, Texto);
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Rede Elétrica");
          strcpy(Texto, info.statusSimplesRedeEletrica ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 24, Texto);
        u8g2.drawUTF8(6, 49, "3. Torno Mecânico");
          strcpy(Texto, info.statusSimplesTorno ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 49, Texto);  

        strcpy(Texto, "Painel: ");
        strcat(Texto, info.distancia_mm_VL53L0X > 80 ? "Aberto" : "Fechado");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case Monitoramento_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("MONITORAMENTO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "MONITORAMENTO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Torno Mecânico");
          strcpy(Texto, info.statusSimplesTorno ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 49, Texto);  
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Rede Elétrica");
          strcpy(Texto, info.statusSimplesRedeEletrica ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 24, Texto);
        u8g2.drawUTF8(6, 37, "2. Painel Eletrô.");
          strcpy(Texto, info.statusSimplesPainel ? "OK" : "!");
          tamanho = u8g2.getUTF8Width(Texto);
          distancia = (128 - tamanho);
          u8g2.drawUTF8(distancia, 37, Texto);

        strcpy(Texto, "Painel: ");
        strcat(Texto, info.distancia_mm_VL53L0X > 80 ? "Aberto" : "Fechado");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case MonitoramentoTornoMecanico_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MECÂNICO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MECÂNICO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Operação de Corte");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Esforço Eletrom.");
        u8g2.drawUTF8(6, 49, "3. Saúde Mecânica");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoTornoMecanico_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MECÂNICO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MECÂNICO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Esforço Eletrom.");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Operação de Corte");
        u8g2.drawUTF8(6, 49, "3. Saúde Mecânica");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoTornoMecanico_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MECÂNICO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MECÂNICO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Saúde Mecânica");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Operação de Corte");
        u8g2.drawUTF8(6, 37, "2. Esforço Eletrom.");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoTornoMecanico_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MECÂNICO");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MECÂNICO");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Visão Individual");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Operação de Corte");
        u8g2.drawUTF8(6, 37, "2. Esforço Eletrom.");
        u8g2.drawUTF8(6, 49, "3. Saúde Mecânica");
        break;
      case MonitoramentoPainelEletronico_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL ELETRÔ.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL ELETRÔ.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Risco de Incêndio");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Microclima");
        u8g2.drawUTF8(6, 49, "3. Mapa de Entradas");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoPainelEletronico_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL ELETRÔ.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL ELETRÔ.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Microclima");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Risco de Incêndio");
        u8g2.drawUTF8(6, 49, "3. Mapa de Entradas");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoPainelEletronico_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL ELETRÔ.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL ELETRÔ.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Mapa de Entradas");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Risco de Incêndio");
        u8g2.drawUTF8(6, 37, "2. Microclima");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoPainelEletronico_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL ELETRÔ.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL ELETRÔ.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Visão Individual");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Risco de Incêndio");
        u8g2.drawUTF8(6, 37, "2. Microclima");
        u8g2.drawUTF8(6, 49, "3. Mapa de Entradas");
        break;
      case MonitoramentoRedeEletrica_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Trifásico");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Qualidade Energ.");
        u8g2.drawUTF8(6, 49, "3. Estresse Aparente");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoRedeEletrica_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Qualidade Energ.");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Trifásico");
        u8g2.drawUTF8(6, 49, "3. Estresse Aparente");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoRedeEletrica_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Estresse Aparente");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Trifásico");
        u8g2.drawUTF8(6, 37, "2. Qualidade Energ.");
        u8g2.drawUTF8(6, 61, "4. Visão Individual");
        break;
      case MonitoramentoRedeEletrica_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Visão Individual");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Trifásico");
        u8g2.drawUTF8(6, 37, "2. Qualidade Energ.");
        u8g2.drawUTF8(6, 49, "3. Estresse Aparente");
        break;
      case VisaoIndividualRedeEletrica_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Tensão da Rede");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Corrente da Rede");
        u8g2.drawUTF8(6, 49, "3. Potência (W)");
        u8g2.drawUTF8(6, 61, "4. Consumo (kWh)");
        break;
      case VisaoIndividualRedeEletrica_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Corrente da Rede");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Tensão da Rede");
        u8g2.drawUTF8(6, 49, "3. Potência (W)");
        u8g2.drawUTF8(6, 61, "4. Consumo (kWh)");
        break;
      case VisaoIndividualRedeEletrica_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Potência (W)");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Tensão da Rede");
        u8g2.drawUTF8(6, 37, "2. Corrente da Rede");
        u8g2.drawUTF8(6, 61, "4. Consumo (kWh)");
        break;
      case VisaoIndividualRedeEletrica_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Consumo (kWh)");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Tensão da Rede");
        u8g2.drawUTF8(6, 37, "2. Corrente da Rede");
        u8g2.drawUTF8(6, 49, "3. Potência (W)");
        break;
      case VisaoIndividualRedeEletrica_op5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "5. Frequência (Hz)");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "6. Fator de potência");
        strcpy(Texto, "Tensão R-S: ");
        strcat(Texto, String(info.variavelTensao_ZMPT_RS, 1).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, Texto);
        strcpy(Texto, "Tensão S-T: ");
        strcat(Texto, String(info.variavelTensao_ZMPT_ST, 1).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case VisaoIndividualRedeEletrica_op6:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("REDE ELÉTRICA");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "REDE ELÉTRICA");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "6. Fator de potência");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Frequência (Hz)");
        strcpy(Texto, "Tensão R-S: ");
        strcat(Texto, String(info.variavelTensao_ZMPT_RS, 1).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 49, Texto);
        strcpy(Texto, "Tensão S-T: ");
        strcat(Texto, String(info.variavelTensao_ZMPT_ST, 1).c_str());
        strcat(Texto, "V");
        tamanho = u8g2.getUTF8Width(Texto);
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 61, Texto);
        break;
      case TensaoDaRedeIndividual_V1:
        valorReal(
          "TENSAO", (String(info.tensao_PZEM004T, 2) + "V").c_str(),
          info.tensao_PZEM004T, info.menorTensaoLida, info.maiorTensaoLida,
          100, 260, //180
          220 + info.limiteTensao, 220 - info.limiteTensao,
          true, true
        );
        break; 
      case TensaoDaRedeIndividual_V2:
        ociloscopio(
          info.histTensoes,      // 1. Array com o histórico de dados
          "TENSAO",   // 2. Texto Esquerda
          (String(info.tensao_PZEM004T, 2) + "V").c_str(),   // 2. Texto Direita
          100, 250,        // 5. valorMinimo, valorMaximo para mapear o sensor //190
          "260V",         // 6. textoTopo
          "220V",          // 7. textoMeio
          "100V",           // 8. textoBase // 180
          220 + info.limiteTensao,           // 9. limiteSuperior do alarme
          220 - info.limiteTensao,            // 10. limiteInferior do alarme
          true,           // 11. usarLimiteSuperior (true = ativa linha)
          true            // 12. usarLimiteInferior (true = ativa linha)
        );
        break; 
      case TensaoDaRedeIndividual_V3:
        panorama(
          "TENSAO", (String(info.tensao_PZEM004T, 2) + "V").c_str(),
          info.histTensoes, 
          info.tensao_PZEM004T, 100, 260, //180
          220 + info.limiteTensao, 220 - info.limiteTensao,
          true, true
        );
        break; 
      case CorrenteDaRedeIndividual_V1:
        valorReal(
          "CORRENTE", (String(info.corrente_PZEM004T, 2) + "A").c_str(),
          info.corrente_PZEM004T, info.menorCorrenteLida, info.maiorCorrenteLida,
          0, 10,
          5 + info.limiteCorrente, 5 - info.limiteCorrente,
          true, true
        );
        break; 
      case CorrenteDaRedeIndividual_V2:
        ociloscopio(
          info.histCorrentes,      // 1. Array com o histórico de dados
          "CORRENTE",   // 2. Texto Esquerda
          (String(info.corrente_PZEM004T, 2) + "A").c_str(),   // 2. Texto Direita
          0, 10,        // 5. valorMinimo, valorMaximo para mapear o sensor
          "10A",         // 6. textoTopo
          "5A",          // 7. textoMeio
          "0A",           // 8. textoBase
          5 + info.limiteCorrente,           // 9. limiteSuperior do alarme
          5 - info.limiteCorrente,            // 10. limiteInferior do alarme
          true,           // 11. usarLimiteSuperior (true = ativa linha)
          true            // 12. usarLimiteInferior (true = ativa linha)
        );
        break; 
      case CorrenteDaRedeIndividual_V3:
        panorama(
          "CORRENTE", (String(info.corrente_PZEM004T, 2) + "A").c_str(),
          info.histCorrentes, 
          info.corrente_PZEM004T, 0, 10,
          5 + info.limiteCorrente, 5 - info.limiteCorrente,
          true, true
        );
        break; 
      case AindaNaoDesenvolvido:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawFrame(0, 0, 128, 64);
        u8g2.drawFrame(1, 1, 126, 62);
        u8g2.drawBox(0, 15, 128, 13);
        u8g2.drawBox(0, 30, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        tamanho = u8g2.getUTF8Width("Falta Essa Parte");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 15 + 10, "Falta Essa Parte");
        tamanho = u8g2.getUTF8Width("Quer Tentar? :)");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 30 + 10, "Quer Tentar? :)");
      break;
      // ==================== FATOR DE POTÊNCIA ====================
      case FatorPotenciaDaRedeIndividual_V1:
        valorReal(
          "FATOR POT.", (String(info.fp_PZEM004T, 2)).c_str(),
          info.fp_PZEM004T, info.menorFPLido, info.maiorFPLido,
          0, 1,
          1 + info.limiteFP, 1 - info.limiteFP,
          true, true
        );
        break;
      case FatorPotenciaDaRedeIndividual_V2:
        ociloscopio(
          info.histFP,
          "FATOR POT.",
          (String(info.fp_PZEM004T, 2)).c_str(),
          0, 1,
          "1.0",
          "0.5",
          "0.0",
          1 + info.limiteFP,
          1 - info.limiteFP,
          true,
          true
        );
        break;
      case FatorPotenciaDaRedeIndividual_V3:
        panorama(
          "FATOR POT.", (String(info.fp_PZEM004T, 2)).c_str(),
          info.histFP,
          info.fp_PZEM004T, 0, 1,
          1 + info.limiteFP, 1 - info.limiteFP,
          true, true
        );
        break;
      // ==================== FREQUÊNCIA ====================
      case FrequenciaDaRedeIndividual_V1:
        valorReal(
          "FREQUEN.", (String(info.frequencia_PZEM004T, 1) + "Hz").c_str(),
          info.frequencia_PZEM004T, info.menorFrequenciaLida, info.maiorFrequenciaLida,
          55, 65,
          60 + info.limiteFrequencia, 60 - info.limiteFrequencia,
          true, true
        );
        break;
      case FrequenciaDaRedeIndividual_V2:
        ociloscopio(
          info.histFrequencias,
          "FREQUEN.",
          (String(info.frequencia_PZEM004T, 1) + "Hz").c_str(),
          55, 65,
          "65Hz",
          "60Hz",
          "55Hz",
          60 + info.limiteFrequencia,
          60 - info.limiteFrequencia,
          true,
          true
        );
        break;
      case FrequenciaDaRedeIndividual_V3:
        panorama(
          "FREQUEN.", (String(info.frequencia_PZEM004T, 1) + "Hz").c_str(),
          info.histFrequencias,
          info.frequencia_PZEM004T, 55, 65,
          60 + info.limiteFrequencia, 60 - info.limiteFrequencia,
          true, true, 1
        );
        break;

      // ==================== POTÊNCIA (W) ====================
      case PotenciaDaRedeIndividual_V1:
        valorReal(
          "POTENCIA", (String(info.potencia_PZEM004T, 1) + "W").c_str(),
          info.potencia_PZEM004T, info.menorPotenciaLida, info.maiorPotenciaLida,
          0, 2000,
          1000 + info.limitePotencia, 1000 - info.limitePotencia,
          true, true
        );
        break;
      case PotenciaDaRedeIndividual_V2:
        ociloscopio(
          info.histPotencias,
          "POTENCIA",
          (String(info.potencia_PZEM004T, 1) + "W").c_str(),
          0, 2000,
          "2000W",
          "1000W",
          "0W",
          1000 + info.limitePotencia,
          1000 - info.limitePotencia,
          true,
          true
        );
        break;
      case PotenciaDaRedeIndividual_V3:
        panorama(
          "POTENCIA", (String(info.potencia_PZEM004T, 1) + "W").c_str(),
          info.histPotencias,
          info.potencia_PZEM004T, 0, 2000,
          1000 + info.limitePotencia, 1000 - info.limitePotencia,
          true, true
        );
        break;

      // ==================== CONSUMO (kWh) ====================
      case ConsumoDaRedeIndividual_V1:
        valorReal(
          "CONSUMO", (String(info.consumo_PZEM004T, 2) + "kWh").c_str(),
          info.consumo_PZEM004T, info.menorConsumoLido, info.maiorConsumoLido,
          0, 10,
          5 + info.limiteConsumo, 5 - info.limiteConsumo,
          true, true
        );
        break;
      case ConsumoDaRedeIndividual_V2:
        ociloscopio(
          info.histConsumos,
          "CONSUMO",
          (String(info.consumo_PZEM004T, 2) + "kWh").c_str(),
          0, 10,
          "10kWh",
          "5kWh",
          "0kWh",
          5 + info.limiteConsumo,
          5 - info.limiteConsumo,
          true,
          true
        );
        break;
      case ConsumoDaRedeIndividual_V3:
        panorama(
          "CONSUMO", (String(info.consumo_PZEM004T, 2) + "kWh").c_str(),
          info.histConsumos,
          info.consumo_PZEM004T, 0, 10,
          5 + info.limiteConsumo, 5 - info.limiteConsumo,
          true, true
        );
        break;
      case VisaoIndividualPainelEletronico_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. Temp. RTC");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. Temp. ESP32-S3");
        u8g2.drawUTF8(6, 49, "3. Temp. Ambiente");
        u8g2.drawUTF8(6, 61, "4. Umidade");
        break;
      case VisaoIndividualPainelEletronico_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. Temp. ESP32-S3");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Temp. RTC");
        u8g2.drawUTF8(6, 49, "3. Temp. Ambiente");
        u8g2.drawUTF8(6, 61, "4. Umidade");
        break;
      case VisaoIndividualPainelEletronico_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. Temp. Ambiente");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Temp. RTC");
        u8g2.drawUTF8(6, 37, "2. Temp. ESP32-S3");
        u8g2.drawUTF8(6, 61, "4. Umidade");
        break;
      case VisaoIndividualPainelEletronico_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Umidade");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. Temp. RTC");
        u8g2.drawUTF8(6, 37, "2. Temp. ESP32-S3");
        u8g2.drawUTF8(6, 49, "3. Temp. Ambiente");
        break;
      case VisaoIndividualPainelEletronico_op5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "5. Tensao DC");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "6. Corrente DC");
        u8g2.drawUTF8(6, 49, "7. Potencia DC");
        u8g2.drawUTF8(6, 61, "8. Contatores");
        break;
      case VisaoIndividualPainelEletronico_op6:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "6. Corrente DC");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Tensao DC");
        u8g2.drawUTF8(6, 49, "7. Potencia DC");
        u8g2.drawUTF8(6, 61, "8. Contatores");
        break;
      case VisaoIndividualPainelEletronico_op7:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "7. Potencia DC");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Tensao DC");
        u8g2.drawUTF8(6, 37, "6. Corrente DC");
        u8g2.drawUTF8(6, 61, "8. Contatores");
        break;
      case VisaoIndividualPainelEletronico_op8:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "8. Contatores");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "5. Tensao DC");
        u8g2.drawUTF8(6, 37, "6. Corrente DC");
        u8g2.drawUTF8(6, 49, "7. Potencia DC");
        break;
      case VisaoIndividualPainelEletronico_op9:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "9. Fumaca e Gás");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "10. Vibração");
        u8g2.drawUTF8(6, 49, "11. Dist. da Porta");
        u8g2.drawUTF8(6, 61, "12. Frequência ESP");
        break;
      case VisaoIndividualPainelEletronico_op10:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "10. Vibração");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "9. Fumaca e Gás");
        u8g2.drawUTF8(6, 49, "11. Dist. da Porta");
        u8g2.drawUTF8(6, 61, "12. Frequência ESP");
        break;
      case VisaoIndividualPainelEletronico_op11:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "11. Dist. da Porta");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "9. Fumaca e Gás");
        u8g2.drawUTF8(6, 37, "10. Vibração");
        u8g2.drawUTF8(6, 61, "12. Frequência ESP");
        break;
      case VisaoIndividualPainelEletronico_op12:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("PAINEL");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "PAINEL");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "12. Frequência ESP");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "9. Fumaca e Gás");
        u8g2.drawUTF8(6, 37, "10. Vibração");
        u8g2.drawUTF8(6, 49, "11. Dist. da Porta");
        break;
      // ================= TEMPERATURA RTC ================= // concluido
      case TemperaturaRTCIndividual_V1:
        ociloscopio(
          info.histTempRTC, 
          "TEMP RTC", 
          (String(info.temperaturaInterna_RTC, 1) + "C").c_str(),
          0.0f, 
          100.0f,
          "100",  //
          "50",  //
          "0", //
          70.0f, //
          5.0f, //
          true,  //
          true); //
        break;

      case TemperaturaRTCIndividual_V2:
        valorReal("TEMP RTC", (String(info.temperaturaInterna_RTC, 1) + "C").c_str(),
          info.temperaturaInterna_RTC, info.menorTempRTCLida, info.maiorTempRTCLida,
          0.0f, 100.0f,
          70.0f, 5.0f, true, true);
        break;
      case TemperaturaRTCIndividual_V3:
        panorama("TEMP RTC", (String(info.temperaturaInterna_RTC, 1) + "C").c_str(), info.histTempRTC,
          info.temperaturaInterna_RTC, 0.0f, 100.0f,
          70.0f, 5.0f, true, true, 1);
        break;
      // ================= TEMPERATURA ESP32-S3 ================= // concluido
      case TemperaturaESP32S3Individual_V1:
        ociloscopio(info.histTempESP32, "TEMP ESP", (String(info.temperaturaESP32S3, 1) + "C").c_str(),
          0.0f, 100.0f,
          "100", "50", "0",
          80.0f, 5.0f, true, true);
        break;
      case TemperaturaESP32S3Individual_V2:
        valorReal("TEMP ESP", (String(info.temperaturaESP32S3, 1) + "C").c_str(),
          info.temperaturaESP32S3, info.menorTempESP32Lida, info.maiorTempESP32Lida,
          0.0f, 100.0f,
          80.0f, 5.0f, true, true);
        break;
      case TemperaturaESP32S3Individual_V3:
        panorama("TEMP ESP", (String(info.temperaturaESP32S3, 1) + "C").c_str(), info.histTempESP32,
          info.temperaturaESP32S3, 0.0f, 100.0f,
          80.0f, 5.0f, true, true, 1);
        break;

      // ================= TEMPERATURA AMBIENTE ================= // concluido
      case TemperaturaAmbienteIndividual_V1:
        ociloscopio(info.histTempAmbiente, "TEMP AMB", (String(info.variavelTemperatura_DHT11, 1) + "C").c_str(),
          0.0f, 100.0f,
          "100", "50", "0",
          45.0f, 5.0f, true, true);
        break;
      case TemperaturaAmbienteIndividual_V2:
        valorReal("TEMP AMB", (String(info.variavelTemperatura_DHT11, 1) + "C").c_str(),
          info.variavelTemperatura_DHT11, info.menorTempAmbienteLida, info.maiorTempAmbienteLida,
          0.0f, 100.0f,
          45.0f, 5.0f, true, true);
        break;
      case TemperaturaAmbienteIndividual_V3:
        panorama("TEMP AMB", (String(info.variavelTemperatura_DHT11, 1) + "C").c_str(), info.histTempAmbiente,
          info.variavelTemperatura_DHT11, 0.0f, 100.0f,
          45.0f, 5.0f, true, true, 1);
        break;

      // ================= UMIDADE ================= // concluido
      case UmidadeIndividual_V1:
        ociloscopio(info.histUmidade, "UMIDADE", (String(info.variavelUmidade_DHT11, 0) + "%").c_str(),
          0.0f, 100.0,
          "100", "50", "0",
          70.0f, 30.0f, true, true);
        break;
      case UmidadeIndividual_V2:
        valorReal("UMIDADE", (String(info.variavelUmidade_DHT11, 0) + "%").c_str(),
          info.variavelUmidade_DHT11, info.menorUmidadeLida, info.maiorUmidadeLida,
          0.0f, 100.0f,
          70.0f, 30.0f, true, true);
        break;
      case UmidadeIndividual_V3:
        panorama("UMIDADE", (String(info.variavelUmidade_DHT11, 0) + "%").c_str(), info.histUmidade,
          info.variavelUmidade_DHT11, 0.0f, 100.0f,
          70.0f, 30.0f, true, true, 0);
        break;

      // ================= TENSÃO DC ================= // concluido
      case TensaoDCIndividual_V1:
        ociloscopio(info.histTensoesDC, "TENSAO DC", (String(info.vTensaoCarga_INA219, 2) + "V").c_str(),
          0.0f, 10.0f,
          "10", "5", "0",
          6.0f, 4.0f, true, true);
        break;
      case TensaoDCIndividual_V2:
        valorReal("TENSAO DC", (String(info.vTensaoCarga_INA219, 2) + "V").c_str(),
          info.vTensaoCarga_INA219, info.menorTensaoDCLida, info.maiorTensaoDCLida,
          0.0f, 10.0f,
          6.0f, 4.0f, true, true);
        break;
      case TensaoDCIndividual_V3:
        panorama("TENSAO DC", (String(info.vTensaoCarga_INA219, 2) + "V").c_str(), info.histTensoesDC,
          info.vTensaoCarga_INA219, 0.0f, 10.0f,
          6.0f, 4.0f, true, true, 2);
        break;

      // ================= CORRENTE DC ================= // concluido
      case CorrenteDCIndividual_V1:
        ociloscopio(info.histCorrentesDC, "CC", (String(info.vCorrente_INA219, 1) + "mA").c_str(),
          0.0f, 3000.0f,
          "3A", "1.5A", "0A",
          2500.0f, 0.0f, true, false);
        break;
      case CorrenteDCIndividual_V2:
        valorReal("CC", (String(info.vCorrente_INA219, 1) + "mA").c_str(),
          info.vCorrente_INA219, info.menorCorrenteDCLida, info.maiorCorrenteDCLida,
          0.0f, 3000.0f,
          2500.0f, 0.0f, true, false, 1);
        break;
      case CorrenteDCIndividual_V3:
        panorama("CC", (String(info.vCorrente_INA219, 1) + "mA").c_str(), info.histCorrentesDC,
          info.vCorrente_INA219, 0.0f, 3000.0f,
          2500.0f, 0.0f, true, false, 0);
        break;

      // ================= POTÊNCIA DC ================= // concluido
      case PotenciaDCIndividual_V1:
        ociloscopio(info.histPotenciasDC, "POT. CC", (String(info.vPotencia_INA219, 0) + "mW").c_str(),
          0.0f, 5000.0f,
          "5W", "2.5W", "0W",
          2600.0f, 0.0f, true, false);
        break;
      case PotenciaDCIndividual_V2:
        valorReal("POT. CC", (String(info.vPotencia_INA219, 0) + "mW").c_str(),
          info.vPotencia_INA219, info.menorPotenciaDCLida, info.maiorPotenciaDCLida,
          0.0f, 5000.0f,
          2600.0f, 0.0f, true, false, 0);
        break;
      case PotenciaDCIndividual_V3:
        panorama("POT. CC", (String(info.vPotencia_INA219, 0) + "mW").c_str(), info.histPotenciasDC,
          info.vPotencia_INA219, 0.0f, 5000.0f,
          2600.0f, 0.0f, true, false, 0);
        break;

      // ================= FUMAÇA E GÁS =================
        // case FumacaEGasIndividual_V1:
        //   ociloscopio(info.histFumacaGas, "FUMACA/GAS", "V1",
        //     info.menorFumacaGasLida, info.maiorFumacaGasLida,
        //     "4095", "2047", "0",
        //     2500.0f, 0.0f, true, false);
        //   break;
        // case FumacaEGasIndividual_V2:
        //   valorReal("FUMACA/GAS", "V2",
        //     info.fumacaGas, info.menorFumacaGasLida, info.maiorFumacaGasLida,
        //     0.0f, 4095.0f,
        //     2500.0f, 0.0f, true, false);
        //   break;
        // case FumacaEGasIndividual_V3:
        //   panorama("FUMACA/GAS", "V3", info.histFumacaGas,
        //     info.fumacaGas, 0.0f, 4095.0f,
        //     2500.0f, 0.0f, true, false, 0);
        //   break;

      // ================= VIBRAÇÃO DO PAINEL =================
        // case VibracaoPainel_V1:
        //   ociloscopio(info.histVibracaoPainel, "VIBRA PAINEL", "V1",
        //     info.menorVibracaoPainelLida, info.maiorVibracaoPainelLida,
        //     "2", "1", "0",
        //     1.0f, 0.0f, true, false);
        //   break;
        // case VibracaoPainel_V2:
        //   valorReal("VIBRA PAINEL", "V2",
        //     info.vibracaoPainel, info.menorVibracaoPainelLida, info.maiorVibracaoPainelLida,
        //     0.0f, 2.0f,
        //     1.0f, 0.0f, true, false);
        //   break;
        // case VibracaoPainel_V3:
        // panorama("VIBRA PAINEL", "V3", info.histVibracaoPainel,
        //   info.vibracaoPainel, 0.0f, 2.0f,
        //   1.0f, 0.0f, true, false, 2);
        // break;

      // ================= DISTÂNCIA DA PORTA =================
      case DistPortaIndividual_V1:
        ociloscopio(info.histDistPorta, "DIST.", (String(info.distancia_mm_VL53L0X) + "mm").c_str(),
          0.0f, 1000.0f,
          "1m", "50cm", "0mm",
          80.0f, 0.0f, true, false);
        break;
      case DistPortaIndividual_V2:
        valorReal("DIST.", (String(info.distancia_mm_VL53L0X) + "mm").c_str(),
          info.distancia_mm_VL53L0X, info.menorDistPortaLida, info.maiorDistPortaLida,
          0.0f, 1000.0f,
          80.0f, 0.0f, true, false, 0);
        break;
      case DistPortaIndividual_V3:
        panorama("DIST.", (String(info.distancia_mm_VL53L0X) + "mm").c_str(), info.histDistPorta,
          info.distancia_mm_VL53L0X, 0.0f, 1000.0f,
          80.0f, 0.0f, true, false, 0);
        break;

      // ================= FREQUÊNCIA ESP32-S3 =================
      case FrequenciaESP32S3_V1:
        ociloscopio(info.histFrequenciaESP32, "Hz ESP", (String(info.frequenciaESP32S3) + "MHz").c_str(),
          0.0f, 240.0f,
          "240", "120", "0",
          240.0f, 80.0f, false, true);
        break;
      case FrequenciaESP32S3_V2:
        valorReal("Hz ESP", (String(info.frequenciaESP32S3) + "MHz").c_str(),
          info.frequenciaESP32S3, info.menorFrequenciaESP32Lida, info.maiorFrequenciaESP32Lida,
          0.0f, 240.0f,
          240.0f, 80.0f, false, true, 0);
        break;
      case FrequenciaESP32S3_V3:
        panorama("Hz ESP", (String(info.frequenciaESP32S3) + "MHz").c_str(), info.histFrequenciaESP32,
          info.frequenciaESP32S3, 0.0f, 240.0f,
          240.0f, 80.0f, false, true, 0);
        break;




        
      case VisaoIndividualTornoMecanico_op1:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MEC.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MEC.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "1. RMS Acel.");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 37, "2. RMS Vel.");
        u8g2.drawUTF8(6, 49, "3. RPM Torno");
        u8g2.drawUTF8(6, 61, "4. Temp. Torno");
        break;
      case VisaoIndividualTornoMecanico_op2:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MEC.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MEC.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 27, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 36, "2. RMS Vel.");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. RMS Acel.");
        u8g2.drawUTF8(6, 49, "3. RPM Torno");
        u8g2.drawUTF8(6, 61, "4. Temp. Torno");
        break;
      case VisaoIndividualTornoMecanico_op3:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MEC.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MEC.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 39, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 48, "3. RPM Torno");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. RMS Acel.");
        u8g2.drawUTF8(6, 37, "2. RMS Vel.");
        u8g2.drawUTF8(6, 61, "4. Temp. Torno");
        break;
      case VisaoIndividualTornoMecanico_op4:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MEC.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MEC.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 51, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 60, "4. Temp. Torno");
        u8g2.setDrawColor(1);
        u8g2.drawUTF8(6, 25, "1. RMS Acel.");
        u8g2.drawUTF8(6, 37, "2. RMS Vel.");
        u8g2.drawUTF8(6, 49, "3. RPM Torno");
        break;
      case VisaoIndividualTornoMecanico_op5:
        u8g2.setFontDirection(0);
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 0, 128, 13);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_pressstart2p_8f);
        tamanho = u8g2.getUTF8Width("TORNO MEC.");
        distancia = (128 - tamanho) / 2;
        u8g2.drawUTF8(distancia, 11, "TORNO MEC.");
        u8g2.setDrawColor(1);
        u8g2.drawBox(0, 15, 128, 12);
        u8g2.setDrawColor(0);
        u8g2.setFont(u8g2_font_6x10_mf);
        u8g2.drawUTF8(3, 24, "5. Pico Acel.");
        break;
      // ================= PICO DE ACELERAÇÃO =================
      case PicoAceleracao_V1:
        ociloscopio(info.histPicoAcel, "PICO ACEL", (String(info.picoAcel_ADXL_Torno, 0)).c_str(),
          0, 4,
          "4", "2", "0",
          3.0f, 0.0f, true, false);
        break;
      case PicoAceleracao_V2:
        valorReal("PICO ACEL", (String(info.picoAcel_ADXL_Torno, 0)).c_str(),
          info.picoAcel_ADXL_Torno, info.menorPicoAcelLido, info.maiorPicoAcelLido,
          0.0f, 4.0f,
          3.0f, 0.0f, true, false, 0);
        break;
      case PicoAceleracao_V3:
        panorama("PICO ACEL", (String(info.picoAcel_ADXL_Torno, 0)).c_str(), info.histPicoAcel,
          info.picoAcel_ADXL_Torno, 0.0f, 4.0f,
          3.0f, 0.0f, true, false, 0);
        break;

      // ================= RMS ACELERAÇÃO =================
      case RMSAceleracao_V1:
        ociloscopio(info.histRmsAcel, "RMS ACEL", (String(info.rmsAcel_ADXL_Torno, 1)).c_str(),
          0, 20,
          "20", "10", "0",
          5.0f, 0.0f, true, false);
        break;
      case RMSAceleracao_V2:
        valorReal("RMS ACEL", (String(info.rmsAcel_ADXL_Torno, 1)).c_str(),
          info.rmsAcel_ADXL_Torno, info.menorRmsAcelLido, info.maiorRmsAcelLido,
          0.0f, 20.0f,
          2.2f, 0.0f, true, false, 1);
        break;
      case RMSAceleracao_V3:
        panorama("RMS ACEL", (String(info.rmsAcel_ADXL_Torno, 1)).c_str(), info.histRmsAcel,
          info.rmsAcel_ADXL_Torno, 0.0f, 20.0f,
          2.2f, 0.0f, true, false, 0);
        break;

      // ================= RMS VELOCIDADE =================
      case RMSVelocidade_V1:
        ociloscopio(info.histRmsVel, "RMS VEL", (String(info.rmsVel_ADXL_Torno, 1)).c_str(),
          0, 40,
          "40", "20", "0",
          20.0f, 0.0f, true, false);
        break;
      case RMSVelocidade_V2:
        valorReal("RMS VEL", (String(info.rmsVel_ADXL_Torno, 1)).c_str(),
          info.rmsVel_ADXL_Torno, info.menorRmsVelLido, info.maiorRmsVelLido,
          0.0f, 40.0f,
          20.0f, 0.0f, true, false, 0);
        break;
      case RMSVelocidade_V3:
        panorama("RMS VEL", (String(info.rmsVel_ADXL_Torno, 1)).c_str(), info.histRmsVel,
          info.rmsVel_ADXL_Torno, 0.0f, 40.0f,
          20.0f, 0.0f, true, false, 0);
        break;

      // ================= RPM =================
      case RPM_V1:
        ociloscopio(info.histRPM, "ROTACAO", (String(info.variavelRPM_SensorHALL)).c_str(),
          0.0f, 2000.0f,
          "2000", "1000", "0",
          1800.0f, 0.0f, false, false);
        break;
      case RPM_V2:
        valorReal("ROTACAO", (String(info.variavelRPM_SensorHALL)).c_str(),
          (float)info.variavelRPM_SensorHALL, info.menorRPMLido, info.maiorRPMLido,
          0.0f, 2000.0f,
          1800.0f, 0.0f, false, false, 0);
        break;
      case RPM_V3:
        panorama("ROTACAO", (String(info.variavelRPM_SensorHALL)).c_str(), info.histRPM,
          (float)info.variavelRPM_SensorHALL, 0.0f, 2000.0f,
          1800.0f, 0.0f, false, false, 0);
        break;

      // ================= TEMPERATURA DO TORNO =================
      case TemperaturaTorno_V1:
        ociloscopio(info.histTempTorno, "TEMP TORNO", (String(info.temperatura_Termopar, 0) + "C").c_str(),
          0.0f, 100.0f,
          "100", "50", "0",
          50.0f, 5.0f, true, true);
        break;
      case TemperaturaTorno_V2:
        valorReal("TEMP TORNO", (String(info.temperatura_Termopar, 0) + "C").c_str(),
          info.temperatura_Termopar, info.menorTempTornoLida, info.maiorTempTornoLida,
          0.0f, 100.0f,
          50.0f, 5.0f, true, true, 1);
        break;
      case TemperaturaTorno_V3:
        panorama("TEMP TORNO", (String(info.temperatura_Termopar, 0) + "C").c_str(), info.histTempTorno,
          info.temperatura_Termopar, 0.0f, 100.0f,
          50.0f, 5.0f, true, true, 1);
        break;
      // ===================== REDE ELÉTRICA =====================
      case GrupoTrifasico: {
        char tensaoTrifChar[16], correnteTrifChar[16], potenciaTrifChar[16], consumoTrifChar[16];
        snprintf(tensaoTrifChar,   sizeof(tensaoTrifChar),   "%.1f V",   info.tensao_PZEM004T);
        snprintf(correnteTrifChar, sizeof(correnteTrifChar), "%.2f A",   info.corrente_PZEM004T);
        snprintf(potenciaTrifChar, sizeof(potenciaTrifChar), "%.1f W",   info.potencia_PZEM004T);
        snprintf(consumoTrifChar,  sizeof(consumoTrifChar),  "%.3f kWh", info.consumo_PZEM004T);

        comparacaoA4("TRIFASICO",
                    "TENSAO",   tensaoTrifChar,
                    "CORRENTE", correnteTrifChar,
                    "POTENCIA", potenciaTrifChar,
                    "CONSUMO",  consumoTrifChar);
        break;
      }
      case GrupoQualidadeEnergia: {
        char tensaoQualChar[16], frequenciaQualChar[16], fpQualChar[16], correnteQualChar[16];
        snprintf(tensaoQualChar,     sizeof(tensaoQualChar),     "%.1f V",  info.tensao_PZEM004T);
        snprintf(frequenciaQualChar, sizeof(frequenciaQualChar), "%.1f Hz", info.frequencia_PZEM004T);
        snprintf(fpQualChar,         sizeof(fpQualChar),         "%.2f",    info.fp_PZEM004T);
        snprintf(correnteQualChar,   sizeof(correnteQualChar),   "%.2f A",  info.corrente_PZEM004T);

        comparacaoA4("QUALI. ENERGIA",
                    "TENSAO",   tensaoQualChar,
                    "FREQ.",    frequenciaQualChar,
                    "FP",       fpQualChar,
                    "CORRENTE", correnteQualChar);
        break;
      }
      case GrupoEstresseAparente: {
        char tensaoEstrChar[16], correnteEstrChar[16], potenciaEstrChar[16], fpEstrChar[16];
        snprintf(tensaoEstrChar,   sizeof(tensaoEstrChar),   "%.1f V", info.tensao_PZEM004T);
        snprintf(correnteEstrChar, sizeof(correnteEstrChar), "%.2f A", info.corrente_PZEM004T);
        snprintf(potenciaEstrChar, sizeof(potenciaEstrChar), "%.1f W", info.potencia_PZEM004T);
        snprintf(fpEstrChar,       sizeof(fpEstrChar),       "%.2f",   info.fp_PZEM004T);

        comparacaoA4("ESTRESSE APAREN.",
                    "TENSAO",   tensaoEstrChar,
                    "CORRENTE", correnteEstrChar,
                    "POTENCIA", potenciaEstrChar,
                    "FP",       fpEstrChar);
        break;
      }
      // ===================== PAINEL ELETRÔNICO =====================
      case GrupoRiscoDeIncendio: {
        char correnteDCRiscoChar[16], potenciaDCRiscoChar[16], tempESPRiscoChar[16], tempAmbRiscoChar[16];
        // TODO: confirmar unidades do INA219 (assumido mA e mW)
        snprintf(correnteDCRiscoChar, sizeof(correnteDCRiscoChar), "%.1f mA", info.vCorrente_INA219);
        snprintf(potenciaDCRiscoChar, sizeof(potenciaDCRiscoChar), "%.1f mW", info.vPotencia_INA219);
        snprintf(tempESPRiscoChar,    sizeof(tempESPRiscoChar),    "%.1f C",  info.temperaturaESP32S3);
        snprintf(tempAmbRiscoChar,    sizeof(tempAmbRiscoChar),    "%.1f C",  info.variavelTemperatura_DHT11);

        comparacaoA4("RISCO DE FOGO",
                    "CORRENTE DC",    correnteDCRiscoChar,
                    "POTENCIA DC",    potenciaDCRiscoChar,
                    "TEMP. ESP32", tempESPRiscoChar,
                    "TEMP. AMBI.",   tempAmbRiscoChar);
        break;
      }
      case GrupoMicroclima: {
        char tempAmbMicroChar[16], umidadeMicroChar[16], tempRTCMicroChar[16];
        snprintf(tempAmbMicroChar, sizeof(tempAmbMicroChar), "%.1f C",  info.variavelTemperatura_DHT11);
        snprintf(umidadeMicroChar, sizeof(umidadeMicroChar), "%.0f %%", info.variavelUmidade_DHT11);
        snprintf(tempRTCMicroChar, sizeof(tempRTCMicroChar), "%.1f C",  info.temperaturaInterna_RTC);
        const char* portaMicroChar = (unsigned)info.distancia_mm_VL53L0X >= 80 ? "Aberto" : "Fechado";

        comparacaoA4("MICROCLIMA",
                    "TEMP. AMBI.",   tempAmbMicroChar,
                    "UMIDADE", umidadeMicroChar,
                    "TEMP. RTC",   tempRTCMicroChar,
                    "PORTA",   portaMicroChar);
        break;
      }
      case GrupoMapadeEntradas: {
        const char* k1char = info.estadoContatores[0] ? "LIG." : "DESLIG.";
        const char* k2char = info.estadoContatores[1] ? "LIG." : "DESLIG.";
        const char* k3char = info.estadoContatores[2] ? "LIG." : "DESLIG.";
        const char* k4char = info.estadoContatores[3] ? "LIG." : "DESLIG.";

        comparacaoA4("MAPA ENTRADAS",
                    "K1", k1char,
                    "K2", k2char,
                    "K3", k3char,
                    "K4", k4char);
        break;
      }
      // ===================== TORNO MECÂNICO =====================
      case GrupoOperacaoDeCorte: {
        char rpmCorteChar[16], potenciaCorteChar[16], rmsVelCorteChar[16], picoAcelCorteChar[16];
        // TODO: confirmar unidades do ADXL (assumido mm/s e g)
        snprintf(rpmCorteChar,       sizeof(rpmCorteChar),       "%d",        info.variavelRPM_SensorHALL);
        snprintf(potenciaCorteChar,  sizeof(potenciaCorteChar),  "%.1f W",    info.potencia_PZEM004T);
        snprintf(rmsVelCorteChar,    sizeof(rmsVelCorteChar),    "%.2f mm/s", info.rmsVel_ADXL_Torno);
        snprintf(picoAcelCorteChar,  sizeof(picoAcelCorteChar),  "%.2f g",    info.picoAcel_ADXL_Torno);

        comparacaoA4("OP. DE CORTE",
                    "RPM",       rpmCorteChar,
                    "POTENCIA",  potenciaCorteChar,
                    "RMS VEL",   rmsVelCorteChar,
                    "PICO ACEL", picoAcelCorteChar);
        break;
      }
      case GrupoEsforcoEletromecanico: {
        char correnteEsfChar[16], fpEsfChar[16], rpmEsfChar[16], tempTornoEsfChar[16];
        snprintf(correnteEsfChar,  sizeof(correnteEsfChar),  "%.2f A", info.corrente_PZEM004T);
        snprintf(fpEsfChar,        sizeof(fpEsfChar),        "%.2f",   info.fp_PZEM004T);
        snprintf(rpmEsfChar,       sizeof(rpmEsfChar),       "%d",     info.variavelRPM_SensorHALL);
        snprintf(tempTornoEsfChar, sizeof(tempTornoEsfChar), "%.1f C", info.temperatura_Termopar);

        comparacaoA4("ELETROMECANICO",
                    "CORRENTE", correnteEsfChar,
                    "FP",       fpEsfChar,
                    "RPM",      rpmEsfChar,
                    "T TORNO",  tempTornoEsfChar);
        break;
      }
      case GrupoSaudeMecanica: {
        char rmsAcelSaudeChar[16], rmsVelSaudeChar[16], picoAcelSaudeChar[16], tempTornoSaudeChar[16];
        snprintf(rmsAcelSaudeChar,   sizeof(rmsAcelSaudeChar),   "%.2f g",    info.rmsAcel_ADXL_Torno);
        snprintf(rmsVelSaudeChar,    sizeof(rmsVelSaudeChar),    "%.2f mm/s", info.rmsVel_ADXL_Torno);
        snprintf(picoAcelSaudeChar,  sizeof(picoAcelSaudeChar),  "%.2f g",    info.picoAcel_ADXL_Torno);
        snprintf(tempTornoSaudeChar, sizeof(tempTornoSaudeChar), "%.1f C",    info.temperatura_Termopar);

        comparacaoA4("SAUDE MECANICA",
                    "RMS ACEL",  rmsAcelSaudeChar,
                    "RMS VEL",   rmsVelSaudeChar,
                    "PICO ACEL", picoAcelSaudeChar,
                    "T TORNO",   tempTornoSaudeChar);
        break;
      }
      default:
        break;
    }
  u8g2.sendBuffer();
  }
}

void DisplayPrincipal::ociloscopio(
  const float* historico,
  const char* textoEsquerda,
  const char* textoDireita,
  float valorMinimo, float valorMaximo,        // ALTERADO: era int
  const char* textoTopo,
  const char* textoMeio,
  const char* textoBase,
  float limiteSuperior, float limiteInferior,  // ALTERADO: era int
  bool usarLimiteSuperior, bool usarLimiteInferior
) {
  const int NUM_AMOSTRAS   = 128;
  const int margemEsquerda = 2;
  const int folgaTextoEixo = 2;
  const int margemDireita  = 2;
  const int yInicial       = 15;
  const int altura         = 50;

  u8g2.setFont(u8g2_font_4x6_tf);
  desenhaCabecalho(textoEsquerda, textoDireita);

  int larguraTexto = u8g2.getStrWidth(textoTopo);
  if (u8g2.getStrWidth(textoMeio) > larguraTexto) larguraTexto = u8g2.getStrWidth(textoMeio);
  if (u8g2.getStrWidth(textoBase) > larguraTexto) larguraTexto = u8g2.getStrWidth(textoBase);

  int xEixoY   = margemEsquerda + larguraTexto + folgaTextoEixo;
  int xInicial = xEixoY + 1;
  int largura  = 128 - xInicial - margemDireita;
  if (largura < 2) largura = 2;

  if (valorMaximo == valorMinimo) valorMaximo = valorMinimo + 1.0f;

  // ---------- Mapeamento em float (ALTERADO: antes truncava pra int aqui dentro) ----------
  auto mapeiaY = [&](float valor) -> int {
    float yFloat = (yInicial + altura - 1) - (valor - valorMinimo) * (altura - 2) / (valorMaximo - valorMinimo);
    int y = (int)(yFloat + 0.5f);
    if (y < yInicial + 1) y = yInicial + 1;
    if (y > yInicial + altura - 1) y = yInicial + altura - 1;
    return y;
  };

  u8g2.drawVLine(xEixoY, yInicial, altura);

  int y75  = yInicial + 1 + ((altura - 2) * 25) / 100;
  int y50  = yInicial + 1 + ((altura - 2) * 50) / 100;
  int y25  = yInicial + 1 + ((altura - 2) * 75) / 100;

  for (int x = xInicial; x < xInicial + largura; x += 20) {
    u8g2.drawPixel(x, y75);
    u8g2.drawPixel(x, y50);
    u8g2.drawPixel(x, y25);
  }

  u8g2.drawStr(xEixoY - folgaTextoEixo - u8g2.getStrWidth(textoTopo), yInicial + 7, textoTopo);
  u8g2.drawStr(xEixoY - folgaTextoEixo - u8g2.getStrWidth(textoMeio), y50 + 2, textoMeio);
  u8g2.drawStr(xEixoY - folgaTextoEixo - u8g2.getStrWidth(textoBase), yInicial + altura - 1, textoBase);

  if (usarLimiteSuperior) {
    int yLimiteSuperior = mapeiaY(limiteSuperior); // ALTERADO: recebe float direto, sem perder casas decimais
    for (int x = xInicial; x < xInicial + largura; x += 5) {
      int tamTraco = (x + 3 > xInicial + largura) ? (xInicial + largura - x) : 3;
      u8g2.drawHLine(x, yLimiteSuperior, tamTraco);
    }
  }
  if (usarLimiteInferior) {
    int yLimiteInferior = mapeiaY(limiteInferior);
    for (int x = xInicial; x < xInicial + largura; x += 5) {
      int tamTraco = (x + 3 > xInicial + largura) ? (xInicial + largura - x) : 3;
      u8g2.drawHLine(x, yLimiteInferior, tamTraco);
    }
  }

  for (int i = 0; i < largura - 1; i++) {
    int idx1 = (int)(((long)(largura - 1 - i) * (NUM_AMOSTRAS - 1)) / (largura - 1));
    int idx2 = (int)(((long)(largura - 2 - i) * (NUM_AMOSTRAS - 1)) / (largura - 1));

    int y1 = mapeiaY(historico[idx1]); // ALTERADO: sem (int) — mantém a resolução real do histórico
    int y2 = mapeiaY(historico[idx2]); // ALTERADO: idem

    u8g2.drawLine(xInicial + i, y1, xInicial + i + 1, y2);
  }
}

void DisplayPrincipal::valorReal(
  const char* textoEsquerda, const char* textoDireita,
  float valorAtual, float valorMin, float valorMax,
  float barraMinima, float barraMaxima,
  float limiteSuperior, float limiteInferior,
  bool usarLimiteSuperior, bool usarLimiteInferior, int casasDec
) {
  // ---------- Conversão Dinâmica (Valores com 2 casas, Limites com 0) ----------
  String sVal = String(valorAtual, casasDec);
  String sMin = String(valorMin, casasDec); 
  String sMax = String(valorMax, casasDec); 

  // ---------- Cabeçalho ----------
  desenhaCabecalho(textoEsquerda, textoDireita);

  // ---------- Linhas Divisórias ----------
  u8g2.drawVLine(66, 13, 51); 
  u8g2.drawHLine(66, 38, 62); 

  // ---------- Quadrante Esquerdo: Valor Real ----------
  u8g2.setFont(u8g2_font_6x10_tf);
  int xTextoReal = 33 - (u8g2.getStrWidth("VALOR REAL") / 2);
  u8g2.drawStr(xTextoReal, 26, "VALOR REAL");

  u8g2.setFont(u8g2_font_10x20_tn);
  int xValorReal = 33 - (u8g2.getStrWidth(sVal.c_str()) / 2);
  u8g2.drawStr(xValorReal, 52, sVal.c_str());

  // ---------- Quadrante Direito: Mínimo e Máximo Super Centralizados ----------
  u8g2.setFont(u8g2_font_5x7_tf);
  
  // Bloco Superior (MIN) - Ajustado +2 pixels para baixo
  int xLabelMin = 97 - (u8g2.getStrWidth("MIN") / 2);
  int xNumMin   = 97 - (u8g2.getStrWidth(sMin.c_str()) / 2);
  u8g2.drawStr(xLabelMin, 24, "MIN");   // Antes era 22
  u8g2.drawStr(xNumMin, 34, sMin.c_str()); // Antes era 32

  // Bloco Inferior (MAX) - Ajustado +3 pixels para baixo
  int xLabelMax = 97 - (u8g2.getStrWidth("MAX") / 2);
  int xNumMax   = 97 - (u8g2.getStrWidth(sMax.c_str()) / 2);
  u8g2.drawStr(xLabelMax, 50, "MAX");   // Antes era 47
  u8g2.drawStr(xNumMax, 60, sMax.c_str()); // Antes era 57

  // ---------- Barra Gráfica (Usando o valorAtual diretamente) ----------
  u8g2.drawFrame(4, 57, 58, 6);
  
  auto mapeiaBarra = [&](float val) -> int {
    if (barraMaxima == barraMinima) return 0;
    int w = map((int)val, (int)barraMinima, (int)barraMaxima, 0, 54);
    if (w < 0)  w = 0;
    if (w > 54) w = 54;
    return w;
  };

  int barraLargura = mapeiaBarra(valorAtual);
  u8g2.drawBox(6, 59, barraLargura, 2);

  if (usarLimiteSuperior) {
    int xAlarmeSup = 6 + mapeiaBarra(limiteSuperior);
    u8g2.drawVLine(xAlarmeSup, 56, 8); 
  }
  if (usarLimiteInferior) {
    int xAlarmeInf = 6 + mapeiaBarra(limiteInferior);
    u8g2.drawVLine(xAlarmeInf, 56, 8);
  }
}

void DisplayPrincipal::panorama(
  const char* textoEsquerda, const char* textoDireita,
  const float* hist,
  float valorAtual, float barraMinima, float barraMaxima,
  float limiteSuperior, float limiteInferior,
  bool usarLimiteSuperior, bool usarLimiteInferior,
  int casasDecimais // NOVO: quantas casas decimais aparecem em MIN/MAX — 0 = "128", 1 = "128.1", 2 = "128.10"
) {
  // ---------- Cálculo Automático de Min/Max do Histórico (ALTERADO: fica em float, sem truncar) ----------
  float localMin = hist[0];
  float localMax = hist[0];

  for (int i = 1; i < 128; i++) {
    if (hist[i] < localMin) localMin = hist[i];
    if (hist[i] > localMax) localMax = hist[i];
  }

  if (localMax == localMin) localMax = localMin + 1.0f; // ALTERADO: evita divisão por zero sem forçar pra int

  // ---------- Legendas Laterais (ALTERADO: respeitam casasDecimais agora) ----------
  String sMinL = String(localMin, casasDecimais);
  String sMaxL = String(localMax, casasDecimais);

  // ---------- Versão float do map() do Arduino (que só trabalha com long) ----------
  auto mapeiaFloat = [](float valor, float inMin, float inMax, float outMin, float outMax) -> float {
    if (inMax == inMin) return outMin;
    return outMin + (valor - inMin) * (outMax - outMin) / (inMax - inMin);
  };

  // ---------- Cálculo da Porcentagem (ALTERADO: usa mapeamento em float) ----------
  int pct = 0;
  if (barraMaxima != barraMinima) {
    float pctF = mapeiaFloat(valorAtual, barraMinima, barraMaxima, 0.0f, 100.0f);
    if (pctF < 0)   pctF = 0;
    if (pctF > 100) pctF = 100;
    pct = (int)(pctF + 0.5f);
  }
  String sPercent = String(pct) + "%";

  desenhaCabecalho(textoEsquerda, textoDireita);

  u8g2.drawFrame(4, 15, 76, 31);

  auto mapeiaYPanorama = [&](float valor) -> int {
    float y = mapeiaFloat(valor, localMin, localMax, 43, 17);
    if (y < 17) y = 17;
    if (y > 43) y = 43;
    return (int)(y + 0.5f);
  };

  int lastY = mapeiaYPanorama(hist[0]); // começa no mais antigo (esquerda)
  for (int x = 6; x <= 78; x++) {
    int idx = ((x - 5) * 127 / 73);     // esquerda = antigo (hist[0]), direita = novo (hist[127])
    int y = mapeiaYPanorama(hist[idx]);
    u8g2.drawLine(x - 1, lastY, x, y);
    lastY = y;
  }

  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(84, 25, "MAX");
  u8g2.drawStr(106, 25, sMaxL.c_str());
  u8g2.drawStr(84, 41, "MIN");
  u8g2.drawStr(106, 41, sMinL.c_str());

  u8g2.drawFrame(4, 48, 120, 8);

  auto mapeiaBarraLonga = [&](float val) -> int {
    float w = mapeiaFloat(val, barraMinima, barraMaxima, 0.0f, 116.0f); // ALTERADO: float, sem passar pelo map() inteiro
    if (w < 0)   w = 0;
    if (w > 116) w = 116;
    return (int)(w + 0.5f);
  };

  int bl = mapeiaBarraLonga(valorAtual);
  u8g2.drawBox(6, 50, bl, 4);

  if (usarLimiteSuperior) {
    int xAlarmeSup = 6 + mapeiaBarraLonga(limiteSuperior);
    u8g2.drawVLine(xAlarmeSup, 47, 10);
  }
  if (usarLimiteInferior) {
    int xAlarmeInf = 6 + mapeiaBarraLonga(limiteInferior);
    u8g2.drawVLine(xAlarmeInf, 47, 10);
  }

  u8g2.setFont(u8g2_font_4x6_tf);
  u8g2.drawStr(4, 62, sPercent.c_str());
}

// ============================================================
// COMPARAÇÃO A4 — 4 valores em grade 2x2, cada texto centralizado no seu bloco
// Valor igual a zero (ex.: "0.0", "0", "0.00V") é exibido como "N/D"
// ============================================================
void DisplayPrincipal::comparacaoA4(const char* titulo,
           const char* rotulo1, const char* valor1,   // superior esquerdo
           const char* rotulo2, const char* valor2,   // superior direito
           const char* rotulo3, const char* valor3,   // inferior esquerdo
           const char* rotulo4, const char* valor4) { // inferior direito
  desenhaCabecalho(titulo, "", true);
  u8g2.drawVLine(64, 13, 51);
  u8g2.drawHLine(0, 38, 128);

  // Dados de cada bloco (índices 0..3 = sup. esq., sup. dir., inf. esq., inf. dir.)
  const char* rotulos[4] = { rotulo1, rotulo2, rotulo3, rotulo4 };
  const char* valores[4] = { valor1,  valor2,  valor3,  valor4  };
  const int xBloco[4]       = { 0,  65, 0,  65 };  // início do bloco
  const int larguraBloco[4] = { 64, 63, 64, 63 };  // largura do bloco
  const int yRotulo[4]      = { 24, 24, 49, 49 };
  const int yValor[4]       = { 35, 35, 61, 61 };

  for (int i = 0; i < 4; i++) {
    // Rótulo centralizado no bloco
    if (rotulos[i] != nullptr) {
      u8g2.setFont(u8g2_font_5x7_tf);
      int wR = u8g2.getStrWidth(rotulos[i]);
      int xR = xBloco[i] + (larguraBloco[i] - wR) / 2;
      if (xR < xBloco[i]) xR = xBloco[i];
      u8g2.drawStr(xR, yRotulo[i], rotulos[i]);
    }

    // Valor centralizado no bloco
    if (valores[i] != nullptr) {
      // Se o texto for um número igual a zero, mostra "N/D" no lugar
      const char* textoValor = valores[i];
      char* fimNumero;
      double numero = strtod(valores[i], &fimNumero);
      if (fimNumero != valores[i] && numero == 0.0) textoValor = "N/D";

      u8g2.setFont(u8g2_font_6x10_tf);
      int wV = u8g2.getStrWidth(textoValor);
      int xV = xBloco[i] + (larguraBloco[i] - wV) / 2;
      if (xV < xBloco[i]) xV = xBloco[i];
      u8g2.drawStr(xV, yValor[i], textoValor);
    }
  }
}

// Exemplo de uso:
// comparacaoA4("4 VALORES", "ADC", "2048", "TENSAO", "1.65V", "NIVEL", "50%", "MEDIA", "0.0");
// -> o bloco MEDIA mostra "N/D"

// ============================================================
// COMPARAÇÃO SIMPLES — dois blocos (esquerdo/direito), rótulo + valor grande centralizados
// Valor igual a zero é exibido como "N/D"
// ============================================================
void DisplayPrincipal::comparacaoSimples(const char* titulo,
           const char* rotulo1, const char* valorTexto1,
           const char* rotulo2, const char* valorTexto2) {
  desenhaCabecalho(titulo, "", true);
  u8g2.drawVLine(64, 13, 51);

  // Índice 0 = bloco esquerdo, 1 = bloco direito
  const char* rotulos[2] = { rotulo1, rotulo2 };
  const char* valores[2] = { valorTexto1, valorTexto2 };
  const int xBloco[2]       = { 0,  65 };
  const int larguraBloco[2] = { 64, 63 };

  for (int i = 0; i < 2; i++) {
    // Rótulo centralizado no bloco
    if (rotulos[i] != nullptr) {
      u8g2.setFont(u8g2_font_5x7_tf);
      int wR = u8g2.getStrWidth(rotulos[i]);
      int xR = xBloco[i] + (larguraBloco[i] - wR) / 2;
      if (xR < xBloco[i]) xR = xBloco[i];
      u8g2.drawStr(xR, 26, rotulos[i]);
    }

    // Valor grande centralizado no bloco
    if (valores[i] != nullptr) {
      // Se o texto for um número igual a zero, mostra "N/D" no lugar
      const char* textoValor = valores[i];
      bool indisponivel = false;
      char* fimNumero;
      double numero = strtod(valores[i], &fimNumero);
      if (fimNumero != valores[i] && numero == 0.0) {
        textoValor = "N/D";
        indisponivel = true;
      }

      // A fonte _tn só tem números; para "N/D" usa a _tf (mesmo tamanho 10x20, com letras)
      u8g2.setFont(indisponivel ? u8g2_font_10x20_tf : u8g2_font_10x20_tn);
      int wV = u8g2.getStrWidth(textoValor);
      int xV = xBloco[i] + (larguraBloco[i] - wV) / 2;
      if (xV < xBloco[i]) xV = xBloco[i];
      u8g2.drawStr(xV, 52, textoValor);
    }
  }
}

// ============================================================
// COMPARAÇÃO BARRAS — dois valores com barras proporcionais
//   Valor 1: texto à esquerda + barra à esquerda
//   Valor 2: texto à direita (colado na barra) + barra à direita
//   Cada barra usa seu próprio min/max: a altura reflete o valor exato.
//   Se o valor (float) for 0.0: texto vira "N/D" e a barra fica vazia.
// ============================================================
void DisplayPrincipal::comparacaoBarras(const char* titulo,
           const char* rotulo1, const char* valorTexto1, float valor1, float minimo1, float maximo1,
           const char* rotulo2, const char* valorTexto2, float valor2, float minimo2, float maximo2) {
  desenhaCabecalho(titulo, "", true);

  // ---------- Indisponibilidade: valor zero vira "N/D" ----------
  bool indisponivel1 = (valor1 == 0.0f);
  bool indisponivel2 = (valor2 == 0.0f);
  const char* textoValor1 = indisponivel1 ? "N/D" : valorTexto1;
  const char* textoValor2 = indisponivel2 ? "N/D" : valorTexto2;

  // ---------- Altura da barra 1 (mapeamento em float, limitado a 0..40) ----------
  float h1 = 0.0f;
  if (maximo1 != minimo1) h1 = (valor1 - minimo1) * 40.0f / (maximo1 - minimo1);
  if (h1 < 0)  h1 = 0;
  if (h1 > 40) h1 = 40;
  int altura1 = indisponivel1 ? 0 : (int)(h1 + 0.5f);

  // ---------- Altura da barra 2 ----------
  float h2 = 0.0f;
  if (maximo2 != minimo2) h2 = (valor2 - minimo2) * 40.0f / (maximo2 - minimo2);
  if (h2 < 0)  h2 = 0;
  if (h2 > 40) h2 = 40;
  int altura2 = indisponivel2 ? 0 : (int)(h2 + 0.5f);

  // Barra 1 (esquerda)
  u8g2.drawFrame(4, 18, 12, 44);
  if (altura1 > 0) u8g2.drawBox(6, 60 - altura1, 8, altura1);

  // Barra 2 (direita)
  u8g2.drawFrame(112, 18, 12, 44);
  if (altura2 > 0) u8g2.drawBox(114, 60 - altura2, 8, altura2);

  // Valor 1 — alinhado à esquerda (ao lado da barra 1)
  u8g2.setFont(u8g2_font_5x7_tf);
  if (rotulo1 != nullptr) u8g2.drawStr(22, 26, rotulo1);
  u8g2.setFont(u8g2_font_6x10_tf);
  if (textoValor1 != nullptr) u8g2.drawStr(22, 38, textoValor1);

  // Valor 2 — alinhado à direita (último pixel em x = 108, ao lado da barra 2)
  if (rotulo2 != nullptr) {
    u8g2.setFont(u8g2_font_5x7_tf);
    int xR2 = 108 - u8g2.getStrWidth(rotulo2);
    if (xR2 < 0) xR2 = 0;
    u8g2.drawStr(xR2, 48, rotulo2);
  }
  if (textoValor2 != nullptr) {
    u8g2.setFont(u8g2_font_6x10_tf);
    int xV2 = 108 - u8g2.getStrWidth(textoValor2);
    if (xV2 < 0) xV2 = 0;
    u8g2.drawStr(xV2, 60, textoValor2);
  }
}

// Exemplo de uso:
// comparacaoBarras("COMPARA", "TEMP",  "62C",    62.0f, 0.0f, 100.0f,
//                             "PRESS", "0.0bar", 0.0f,  0.0f, 10.0f);
// -> PRESS mostra "N/D" e a barra da direita fica vazia