#include "DisplaySecundario.h"

DisplaySecundario::DisplaySecundario(uint8_t endereco)
  : _display(LARGURA_TELA, ALTURA_TELA, &Wire, -1),
    _endereco(endereco) {
    
    _status = 0; // 0 = OK, 99 = Falha
    
    // Zera apenas as variáveis de texto em memória (SEM COMUNICAÇÃO I2C AQUI!)
    for (int i = 0; i < TOTAL_LINHAS; i++) {
        _bufferMensagens[i] = "";
    }
}

bool DisplaySecundario::iniciar() {
    // Tenta inicializar o display no endereço I2C informado
    if (!_display.begin(SSD1306_SWITCHCAPVCC, _endereco)) {
        _status = 99; // Marca falha de comunicação
        return false;
    }

    _status = 0;
    _display.setTextWrap(false); // Impede que o texto quebre linha desordenadamente
    
    // Agora sim é seguro limpar e atualizar a tela física!
    limpar();

    return true;
}

bool DisplaySecundario::estaOperante() {
    return (_status != 99);
}

// Limpa a tela física e o histórico de mensagens
void DisplaySecundario::limpar() {
    for (int i = 0; i < TOTAL_LINHAS; i++) {
        _bufferMensagens[i] = "";
    }
    
    if (estaOperante()) {
        _display.clearDisplay();
        _display.setTextColor(SSD1306_WHITE);
        _display.setTextSize(1);
        _display.display();
    }
}

// Corta e adiciona pontuação se o texto ultrapassar a largura da tela
String DisplaySecundario::limitarTexto(String texto) {
    if (texto.length() > MAX_CARACTERES) {
        texto = texto.substring(0, MAX_CARACTERES - 1) + ".";
    }
    return texto;
}

// Exibe uma nova mensagem e desloca o histórico anterior para baixo
void DisplaySecundario::mostrarMensagem(String mensagem) {
    if (_status == 99 || !estaOperante()) return;

    mensagem = limitarTexto(mensagem);

    // Desloca o histórico (empurra as mensagens antigas)
    for (int i = TOTAL_LINHAS - 1; i > 0; i--) {
        _bufferMensagens[i] = _bufferMensagens[i - 1];
    }
    _bufferMensagens[0] = mensagem; // Nova mensagem entra no topo

    _display.clearDisplay();
    _display.setTextColor(SSD1306_WHITE);
    _display.setTextSize(1);
    _display.drawRect(0, 0, LARGURA_TELA, ALTURA_TELA, SSD1306_WHITE); // Borda externa

    // Imprime o histórico acumulado
    for (int i = 0; i < TOTAL_LINHAS; i++) {
        _display.setCursor(MARGEM_BORDA, MARGEM_BORDA + (i * 8));
        _display.print(_bufferMensagens[i]);
    }

    _display.display();
}

// Exibe tela de alerta de alta visibilidade com cores invertidas
void DisplaySecundario::telaEmergencia(String mensagemAcima, String mensagemPropria) {
    if (_status == 99 || !estaOperante()) return;

    mensagemAcima = limitarTexto(mensagemAcima);
    mensagemPropria = limitarTexto(mensagemPropria);

    String linhaSuperior = "";
    String linhaInferior = "EMERGENCIA";

    if (mensagemAcima != "" && mensagemPropria != "") {
        linhaSuperior = mensagemAcima;
        linhaInferior = mensagemPropria;
    } else if (mensagemAcima != "" && mensagemPropria == "") {
        linhaSuperior = mensagemAcima;
        linhaInferior = "EMERGENCIA";
    } else if (mensagemAcima == "" && mensagemPropria != "") {
        linhaInferior = mensagemPropria;
    }

    // Inverte o display (fundo branco com letras pretas)
    _display.fillScreen(SSD1306_WHITE);
    _display.setTextColor(SSD1306_BLACK);
    _display.setTextSize(1);
    _display.drawRect(0, 0, LARGURA_TELA, ALTURA_TELA, SSD1306_BLACK);

    int16_t x1, y1;
    uint16_t w, h;

    if (linhaSuperior != "") {
        _display.getTextBounds(linhaSuperior, 0, 0, &x1, &y1, &w, &h);
        _display.setCursor((LARGURA_TELA - w) / 2, 22);
        _display.print(linhaSuperior);

        _display.getTextBounds(linhaInferior, 0, 0, &x1, &y1, &w, &h);
        _display.setCursor((LARGURA_TELA - w) / 2, 34);
        _display.print(linhaInferior);
    } else {
        _display.getTextBounds(linhaInferior, 0, 0, &x1, &y1, &w, &h);
        _display.setCursor((LARGURA_TELA - w) / 2, 28);
        _display.print(linhaInferior);
    }

    _display.display();
}