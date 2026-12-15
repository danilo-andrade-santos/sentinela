/* =========================================================================
   SENTINELA — script.js
   Vanilla JS puro. Sem dependências externas.
   ========================================================================= */
'use strict';

/* ---------------------------------------------------------------------
   1. NAVEGAÇÃO (header fixo, presente em todas as páginas)
   --------------------------------------------------------------------- */
(function initNav() {
  var toggle = document.getElementById('navToggle');
  var nav = document.getElementById('mainNav');

  if (toggle && nav) {
    toggle.addEventListener('click', function () {
      var isOpen = nav.classList.toggle('open');
      toggle.classList.toggle('open', isOpen);
      toggle.setAttribute('aria-expanded', String(isOpen));
    });
    // Fecha o menu ao clicar em qualquer link (útil em telas pequenas)
    nav.querySelectorAll('a').forEach(function (link) {
      link.addEventListener('click', function () {
        nav.classList.remove('open');
        toggle.classList.remove('open');
        toggle.setAttribute('aria-expanded', 'false');
      });
    });
  }
})();

/* ---------------------------------------------------------------------
   2. CALCULADORA DO TORNO (calculadora.html)
   Fórmulas clássicas de usinagem — 100% client-side, sem ESP32.
   --------------------------------------------------------------------- */

function mostrarResultado(id, valor, casasDecimais) {
  var el = document.querySelector('#' + id + ' .result-value');
  if (!el) return;
  if (!isFinite(valor)) {
    el.textContent = '--';
    return;
  }
  el.textContent = valor.toFixed(casasDecimais == null ? 2 : casasDecimais);
}

// Ângulo de conicidade: alfa = atan((D - d) / (2 * L)), em graus (semi-ângulo)
function calcularConicidade() {
  var D = parseFloat(document.getElementById('conD').value);
  var d = parseFloat(document.getElementById('cond').value);
  var L = parseFloat(document.getElementById('conL').value);
  var alfaRad = Math.atan((D - d) / (2 * L));
  var alfaGraus = alfaRad * (180 / Math.PI);
  mostrarResultado('resultConicidade', alfaGraus, 3);
}

// Tempo de usinagem: t (min) = (L * numPasses) / (f * n)
function calcularTempo() {
  var L = parseFloat(document.getElementById('tL').value);
  var f = parseFloat(document.getElementById('tF').value);
  var n = parseFloat(document.getElementById('tN').value);
  var passes = parseFloat(document.getElementById('tPasses').value) || 1;
  var tempo = (L * passes) / (f * n);
  mostrarResultado('resultTempo', tempo, 2);
}

// RPM: n = (1000 * Vc) / (pi * D)
function calcularRPM() {
  var Vc = parseFloat(document.getElementById('rVc').value);
  var D = parseFloat(document.getElementById('rD').value);
  var n = (1000 * Vc) / (Math.PI * D);
  mostrarResultado('resultRPM', n, 0);
}

/* ---------------------------------------------------------------------
   3. SUPERVISÓRIO (supervisorio.html)
   --------------------------------------------------------------------- */

// ATENÇÃO: esta senha é só uma trava visual. Ela fica escrita neste arquivo,
// que qualquer aparelho conectado à rede do painel consegue baixar e ler.
var SUP_SENHA = 'oficina123'; // troque aqui a senha padrão de acesso

// Configuração das cadeias de sensores (cada uma vira um painel na página).
var CADEIAS = [
  { id: 'temp', nome: 'Cadeia de Temperatura', cor: 'var(--chain-temp)' },
  { id: 'vib',  nome: 'Cadeia de Vibração / Aceleração', cor: 'var(--chain-vib)' },
  { id: 'elecac', nome: 'Cadeia Elétrica AC (Rede)', cor: 'var(--chain-elec)' },
  { id: 'elecdc', nome: 'Cadeia Elétrica CC (Fonte)', cor: 'var(--chain-elec-dc)' },
  { id: 'proc', nome: 'Cadeia de Processo / Corte', cor: 'var(--chain-proc)' },
  { id: 'amb',  nome: 'Cadeia Ambiental / Estrutural', cor: 'var(--chain-amb)' },
  { id: 'sys',  nome: 'Cadeia de Sistema (ESP32-S3)', cor: 'var(--chain-sys)' }
];

// Lista de variáveis — os "id" abaixo são EXATAMENTE as chaves que o ESP32
// devolve em /api/dados (veja ModuloWebServer.cpp::_tratarApiDados()).
// Para adicionar uma variável nova: crie a chave lá no .cpp E uma linha aqui
// com o MESMO nome em "id", senão ela nunca aparece no supervisório.
//   min/max = faixa normal | alerta = limite crítico | dec = casas decimais
//   grafico:true = a cadeia desenha uma tendência com essa variável
//   zeroSemLeitura:true = o valor 0 significa "sem leitura" e aparece como "--"
var SENSORES = [
  // -- Temperatura --
  { id: 'temperatura_Termopar',       cadeia: 'temp', label: 'Temperatura da Carcaça do Torno (Termopar)', unidade: '°C', min: 25, max: 70, alerta: 80, dec: 1, grafico: true },
  { id: 'variavelTemperatura_DHT11',  cadeia: 'temp', label: 'Temperatura do Painel Elétrico (DHT11)',    unidade: '°C', min: 18, max: 40, alerta: 50, dec: 1 },
  { id: 'temperaturaInterna_RTC',     cadeia: 'temp', label: 'Temperatura Interna do RTC',                unidade: '°C', min: 15, max: 40, alerta: 55, dec: 1 },

  // -- Vibração / Aceleração (ADXL345 do Torno) --
  { id: 'picoAcel_ADXL_Torno', cadeia: 'vib', label: 'Pico de Aceleração do Torno',  unidade: 'g',    min: 0, max: 2,   alerta: 3,   dec: 2 },
  { id: 'rmsAcel_ADXL_Torno',  cadeia: 'vib', label: 'Aceleração RMS do Torno',      unidade: 'g',    min: 0, max: 1.5, alerta: 2.5, dec: 2, grafico: true },
  { id: 'rmsVel_ADXL_Torno',   cadeia: 'vib', label: 'Velocidade RMS do Torno',      unidade: 'mm/s', min: 0, max: 4.5, alerta: 7,   dec: 2 },

  // -- Elétrica AC (PZEM-004T, rede) --
  { id: 'tensao_PZEM004T',      cadeia: 'elecac', label: 'Tensão da Rede (PZEM-004T)',        unidade: 'V',   min: 200, max: 240,  alerta: 250,  dec: 1 },
  { id: 'corrente_PZEM004T',    cadeia: 'elecac', label: 'Corrente do Motor (PZEM-004T)',     unidade: 'A',   min: 0,   max: 10,   alerta: 15,   dec: 2, grafico: true },
  { id: 'potencia_PZEM004T',    cadeia: 'elecac', label: 'Potência Ativa (PZEM-004T)',        unidade: 'W',   min: 0,   max: 2500, alerta: 3200, dec: 0 },
  { id: 'consumo_PZEM004T',     cadeia: 'elecac', label: 'Consumo Acumulado (PZEM-004T)',     unidade: 'kWh', min: 0,   max: 999,  alerta: 9999, dec: 2 },
  { id: 'frequencia_PZEM004T',  cadeia: 'elecac', label: 'Frequência da Rede (PZEM-004T)',    unidade: 'Hz',  min: 59,  max: 61,   alerta: 62,   dec: 2 },
  { id: 'fp_PZEM004T',          cadeia: 'elecac', label: 'Fator de Potência (PZEM-004T)',     unidade: '',    min: 0.7, max: 1,    alerta: 0.6,  dec: 2 },

  // -- Elétrica CC (INA219, fonte) --
  { id: 'vTensaoCarga_INA219',  cadeia: 'elecdc', label: 'Tensão da Carga (INA219)',          unidade: 'V',   min: 0,   max: 26,   alerta: 27,   dec: 2, grafico: true },
  { id: 'vCorrente_INA219',     cadeia: 'elecdc', label: 'Corrente (INA219)',                 unidade: 'mA',  min: 0,   max: 2000, alerta: 2500, dec: 1 },
  { id: 'vPotencia_INA219',     cadeia: 'elecdc', label: 'Potência (INA219)',                 unidade: 'mW',  min: 0,   max: 10000, alerta: 12000, dec: 1 },

  // -- Processo / Corte --
  { id: 'variavelRPM_SensorHALL', cadeia: 'proc', label: 'Rotação do Fuso (Sensor Hall)', unidade: 'rpm', min: 200, max: 2200, alerta: 3000, dec: 0, grafico: true },

  // -- Ambiental / Estrutural --
  { id: 'variavelUmidade_DHT11',  cadeia: 'amb', label: 'Umidade do Painel Elétrico (DHT11)', unidade: '%',  min: 35, max: 70,  alerta: 85, dec: 0, grafico: true },
  { id: 'ppmFumaca_FC22',         cadeia: 'amb', label: 'Fumaça / Gás (FC-22)',               unidade: 'ppm', min: 0,  max: 200, alerta: 400, dec: 0 },
  { id: 'distancia_mm_VL53L0X',   cadeia: 'amb', label: 'Distância de Segurança (VL53L0X)',   unidade: 'mm', min: 50, max: 600, alerta: 30, dec: 0 },

  // -- Sistema (ESP32-S3) --
  { id: 'temperaturaESP32S3',  cadeia: 'sys', label: 'Temperatura do ESP32-S3',        unidade: '°C',  min: 20, max: 70, alerta: 85, dec: 1, grafico: true },
  { id: 'frequenciaESP32S3',   cadeia: 'sys', label: 'Frequência da CPU do ESP32-S3',  unidade: 'MHz', dec: 0 }
];

var HIST_TAMANHO = 60;       // pontos mantidos no histórico de cada gráfico (60 x 0,5 s = 30 s)
var INTERVALO_MS = 500;      // ciclo de atualização: 500 ms (0,5 segundo)
var TEMPO_LIMITE_MS = 4000;  // desiste de uma requisição que demorar mais que isso
var MODO_LOCAL = (location.protocol === 'file:'); // aberto direto no computador (teste do layout)
var historico = {};          // { sensorId: [valores...] }
var graficoSelecionado = {}; // { cadeiaId: sensorId } variável mostrada no gráfico de cada grupo
var extremos = {};           // { sensorId: { min, max } } desde que a página abriu

function statusDoSensor(sensor, valor) {
  if (sensor.alerta == null) return 'ok';
  var acimaEhRuim = sensor.alerta >= sensor.max;
  if (acimaEhRuim) {
    if (valor >= sensor.alerta) return 'crit';
    if (valor >= sensor.max) return 'warn';
  } else {
    if (valor <= sensor.alerta) return 'crit';
    if (valor <= sensor.min) return 'warn';
  }
  return 'ok';
}

// Nome da variável CSS de uma cadeia (ex.: 'var(--chain-elec)' -> '--chain-elec')
function nomeVarCor(cadeia) { return cadeia.cor.replace(/^var\((.*)\)$/, '$1'); }

// Constrói os painéis e as tabelas uma única vez.
function renderSupervisorio() {
  var root = document.getElementById('categoriesRoot');
  if (!root) return;

  CADEIAS.forEach(function (cadeia) {
    var sensoresDaCadeia = SENSORES.filter(function (s) { return s.cadeia === cadeia.id; });
    if (!sensoresDaCadeia.length) return;

    // Variável que começa no gráfico: a marcada com grafico:true (ou a primeira)
    var inicial = sensoresDaCadeia.find(function (s) { return s.grafico; }) || sensoresDaCadeia[0];
    graficoSelecionado[cadeia.id] = inicial.id;

    var panel = document.createElement('section');
    panel.className = 'cadeia-panel';
    panel.style.setProperty('--cadeia-color', cadeia.cor);

    var head = document.createElement('div');
    head.className = 'cadeia-head';
    head.innerHTML =
      '<span class="cadeia-swatch"></span><h2>' + cadeia.nome + '</h2>' +
      '<span class="cadeia-count">' + sensoresDaCadeia.length + ' variáveis</span>';
    panel.appendChild(head);

    var grid = document.createElement('div');
    grid.className = 'var-grid';

    sensoresDaCadeia.forEach(function (sensor) {
      var un = sensor.unidade ? '<span class="val-unidade">' + sensor.unidade + '</span>' : '';
      var card = document.createElement('article');
      card.className = 'var-table';
      card.id = 'card-' + sensor.id;
      card.style.setProperty('--cadeia-color', cadeia.cor);
      card.setAttribute('tabindex', '0');
      card.setAttribute('role', 'button');
      card.setAttribute('aria-pressed', 'false');
      card.setAttribute('title', 'Toque para ver esta variável no gráfico');
      card.innerHTML =
        '<table>' +
          '<thead><tr><th colspan="2"><div class="var-titulo">' +
            '<span>' + sensor.label + '<span class="tag-grafico">no gráfico</span></span>' +
            '<span class="sensor-badge" id="badge-' + sensor.id + '"></span>' +
          '</div></th></tr></thead>' +
          '<tbody>' +
            '<tr><th>Atual</th><td><span class="val-atual" id="valor-' + sensor.id + '">--</span>' + un + '</td></tr>' +
            '<tr><th>Mínimo</th><td id="min-' + sensor.id + '">--</td></tr>' +
            '<tr><th>Máximo</th><td id="max-' + sensor.id + '">--</td></tr>' +
          '</tbody>' +
        '</table>';

      // Clique (ou Enter/Espaço) escolhe a variável mostrada no gráfico do grupo
      card.addEventListener('click', function () { selecionarGrafico(cadeia.id, sensor.id); });
      card.addEventListener('keydown', function (e) {
        if (e.key === 'Enter' || e.key === ' ') { e.preventDefault(); selecionarGrafico(cadeia.id, sensor.id); }
      });

      grid.appendChild(card);
      historico[sensor.id] = [];
    });

    panel.appendChild(grid);

    // Um gráfico por grupo; a variável exibida muda ao clicar numa tabela
    var chartWrap = document.createElement('div');
    chartWrap.className = 'chart-container';
    chartWrap.innerHTML =
      '<div class="chart-caption" id="legenda-' + cadeia.id + '"></div>' +
      '<canvas id="chart-' + cadeia.id + '"></canvas>' +
      '<div class="chart-dica">Toque em uma tabela acima para ver a tendência dela neste gráfico.</div>';
    panel.appendChild(chartWrap);

    root.appendChild(panel);
    marcarSelecao(cadeia.id);
  });
}

// Destaca a tabela escolhida e atualiza a legenda do gráfico do grupo.
function marcarSelecao(cadeiaId) {
  var escolhida = graficoSelecionado[cadeiaId];
  SENSORES.forEach(function (s) {
    if (s.cadeia !== cadeiaId) return;
    var card = document.getElementById('card-' + s.id);
    if (!card) return;
    var ativa = (s.id === escolhida);
    card.classList.toggle('selecionada', ativa);
    card.setAttribute('aria-pressed', ativa ? 'true' : 'false');
    if (ativa) {
      var legenda = document.getElementById('legenda-' + cadeiaId);
      if (legenda) legenda.innerHTML = 'Tendência — ' + s.label + (s.unidade ? ' <span class="caption-un">(' + s.unidade + ')</span>' : '');
    }
  });
}

function selecionarGrafico(cadeiaId, sensorId) {
  graficoSelecionado[cadeiaId] = sensorId;
  marcarSelecao(cadeiaId);
  desenharGraficoDaCadeia(cadeiaId);
}

// Redesenha o gráfico de um grupo com o histórico da variável escolhida.
function desenharGraficoDaCadeia(cadeiaId) {
  var canvas = document.getElementById('chart-' + cadeiaId);
  if (!canvas) return;
  var hist = historico[graficoSelecionado[cadeiaId]] || [];
  var cadeia = CADEIAS.filter(function (c) { return c.id === cadeiaId; })[0];
  var cor = (cadeia && getComputedStyle(document.documentElement).getPropertyValue(nomeVarCor(cadeia)).trim()) || '#39ff8a';
  if (hist.length < 2) {
    var ctx = canvas.getContext('2d');
    ctx.setTransform(1, 0, 0, 1, 0, 0);
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    return;
  }
  desenharGrafico(canvas, hist, cor);
}

// Desenha um gráfico de linha simples num <canvas>, sem bibliotecas externas.
function desenharGrafico(canvas, valores, cor) {
  if (!canvas || valores.length < 2) return;
  var dpr = window.devicePixelRatio || 1;
  var w = canvas.clientWidth, h = canvas.clientHeight;
  if (canvas.width !== w * dpr || canvas.height !== h * dpr) {
    canvas.width = w * dpr;
    canvas.height = h * dpr;
  }
  var ctx = canvas.getContext('2d');
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.clearRect(0, 0, w, h);

  var min = Math.min.apply(null, valores);
  var max = Math.max.apply(null, valores);
  if (min === max) { min -= 1; max += 1; }
  var pad = 8;

  // Grade horizontal discreta
  ctx.strokeStyle = 'rgba(255,255,255,0.06)';
  ctx.lineWidth = 1;
  for (var g = 0; g <= 2; g++) {
    var gy = pad + (h - pad * 2) * (g / 2);
    ctx.beginPath(); ctx.moveTo(0, gy); ctx.lineTo(w, gy); ctx.stroke();
  }

  // Linha de dados
  ctx.beginPath();
  valores.forEach(function (v, i) {
    var x = (i / (valores.length - 1)) * w;
    var y = pad + (h - pad * 2) * (1 - (v - min) / (max - min));
    if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
  });
  ctx.strokeStyle = cor;
  ctx.lineWidth = 2;
  ctx.lineJoin = 'round';
  ctx.stroke();

  // Área sob a linha
  ctx.lineTo(w, h); ctx.lineTo(0, h); ctx.closePath();
  ctx.globalAlpha = 0.08;
  ctx.fillStyle = cor;
  ctx.fill();
  ctx.globalAlpha = 1;
}

// Leitura simulada, usada SÓ quando a página é aberta direto no computador
// (file://) para testar o layout. Na rede do painel ela nunca é usada.
function simularValor(sensor) {
  var min = (sensor.min == null) ? 0 : sensor.min;
  var max = (sensor.max == null) ? 100 : sensor.max;
  var amplitude = (max - min) || 1;
  var base = min + amplitude * 0.5;
  var ruido = (Math.random() - 0.5) * amplitude * 0.6;
  var deriva = Math.sin(Date.now() / 20000 + min) * amplitude * 0.25;
  return Math.max(min - amplitude * 0.1, base + ruido + deriva);
}

function gerarDadosSimulados() {
  var dados = {};
  SENSORES.forEach(function (s) { dados[s.id] = simularValor(s); });
  return dados;
}

// Mostra no topo a data e a hora do RTC da última leitura recebida.
function atualizarCabecalhoHora(dados) {
  var el = document.getElementById('lastUpdate');
  if (!el) return;
  if (dados.dataFormatada_RTC && dados.horaFormatada_RTC) {
    var dia = dados.diaDaSemana_RTC ? dados.diaDaSemana_RTC + ', ' : '';
    el.textContent = dia + dados.dataFormatada_RTC + ' · ' + dados.horaFormatada_RTC;
  } else if (MODO_LOCAL) {
    el.textContent = new Date().toLocaleString('pt-BR') + ' (simulação)';
  } else {
    el.textContent = 'RTC sem leitura';
  }
}

// Aplica um objeto de leituras { sensorId: valor } nas tabelas.
function aplicarLeituras(dados) {
  SENSORES.forEach(function (sensor) {
    if (!(sensor.id in dados)) return;
    var valor = Number(dados[sensor.id]);
    if (!isFinite(valor)) return;

    var valorEl = document.getElementById('valor-' + sensor.id);
    var minEl   = document.getElementById('min-' + sensor.id);
    var maxEl   = document.getElementById('max-' + sensor.id);
    var badgeEl = document.getElementById('badge-' + sensor.id);
    var cardEl  = document.getElementById('card-' + sensor.id);

    // Variável que ainda não tem leitura real
    if (sensor.zeroSemLeitura && valor === 0) {
      if (valorEl) valorEl.textContent = '--';
      if (badgeEl) badgeEl.className = 'sensor-badge';
      return;
    }

    var ext = extremos[sensor.id];
    if (!ext) {
      ext = extremos[sensor.id] = { min: valor, max: valor };
    } else {
      if (valor < ext.min) ext.min = valor;
      if (valor > ext.max) ext.max = valor;
    }

    if (valorEl) valorEl.textContent = valor.toFixed(sensor.dec);
    if (minEl) minEl.textContent = ext.min.toFixed(sensor.dec);
    if (maxEl) maxEl.textContent = ext.max.toFixed(sensor.dec);

    var status = statusDoSensor(sensor, valor);
    if (badgeEl) badgeEl.className = 'sensor-badge' + (status !== 'ok' ? ' ' + status : '');
    if (cardEl) {
      cardEl.classList.add('updated');
      setTimeout(function () { cardEl.classList.remove('updated'); }, 600);
    }

    var hist = historico[sensor.id];
    hist.push(valor);
    if (hist.length > HIST_TAMANHO) hist.shift();
  });

  CADEIAS.forEach(function (c) { desenharGraficoDaCadeia(c.id); });
}

function marcarConexao(online) {
  var dot = document.getElementById('connDot');
  var txt = document.getElementById('connText');
  if (dot) dot.className = 'status-dot ' + (online ? 'online' : 'offline');
  if (txt) {
    if (online) txt.textContent = 'Conectado à ESP32';
    else txt.textContent = MODO_LOCAL
      ? 'Sem ESP32 — exibindo simulação local'
      : 'Sem resposta da ESP32 — mantendo os últimos valores';
  }
}

// Pede os dados reais em /api/dados e, quando a resposta chega (ou falha),
// agenda o próximo pedido. Nunca há dois pedidos ao mesmo tempo, então a ESP32
// não é sobrecarregada mesmo com ciclo de 0,5 segundo.
function atualizarDados() {
  var ctrl = ('AbortController' in window) ? new AbortController() : null;
  var limite = setTimeout(function () { if (ctrl) ctrl.abort(); }, TEMPO_LIMITE_MS);

  fetch('/api/dados', { cache: 'no-store', signal: ctrl ? ctrl.signal : undefined })
    .then(function (resp) {
      if (!resp.ok) throw new Error('resposta HTTP ' + resp.status);
      return resp.json();
    })
    .then(function (dados) {
      marcarConexao(true);
      aplicarLeituras(dados);
      atualizarCabecalhoHora(dados);
    })
    .catch(function () {
      marcarConexao(false);
      if (MODO_LOCAL) {
        var simulados = gerarDadosSimulados();
        aplicarLeituras(simulados);
        atualizarCabecalhoHora(simulados);
      }
    })
    .then(function () {
      clearTimeout(limite);
      setTimeout(atualizarDados, INTERVALO_MS);
    });
}

function iniciarSupervisorio() {
  document.getElementById('supervisorioContent').hidden = false;
  renderSupervisorio();
  atualizarDados();
}

function tentarDesbloquear() {
  var input = document.getElementById('lockPassword');
  var erro = document.getElementById('lockError');
  var modal = document.getElementById('lockModal');

  if (input.value === SUP_SENHA) {
    sessionStorage.setItem('supervisorioDesbloqueado', '1');
    modal.remove();
    iniciarSupervisorio();
  } else {
    erro.hidden = false;
    input.value = '';
    input.focus();
  }
}

(function initSupervisorio() {
  var modal = document.getElementById('lockModal');
  if (!modal) return; // não estamos na página do supervisório

  var input = document.getElementById('lockPassword');
  input.addEventListener('keydown', function (e) {
    if (e.key === 'Enter') tentarDesbloquear();
  });

  // Mantém desbloqueado durante a mesma aba/sessão do navegador
  if (sessionStorage.getItem('supervisorioDesbloqueado') === '1') {
    modal.remove();
    iniciarSupervisorio();
  }
})();


/* ---------------------------------------------------------------------
   4. REGISTROS GERAIS (documentacao.html)
   Lista os arquivos .csv gravados no cartão SD pelo datalogger
   (o ESP32 responde em /api/registros) e deixa baixar cada um.
   --------------------------------------------------------------------- */
(function initRegistros() {
  var btn = document.getElementById('btnRegistros');
  var box = document.getElementById('registrosBox');
  if (!btn || !box) return;

  function formatarTamanho(bytes) {
    if (bytes >= 1048576) return (bytes / 1048576).toFixed(1) + ' MB';
    if (bytes >= 1024) return (bytes / 1024).toFixed(0) + ' KB';
    return bytes + ' B';
  }

  function mostrarTexto(txt) {
    box.innerHTML = '';
    var p = document.createElement('p');
    p.className = 'reg-aviso';
    p.textContent = txt;
    box.appendChild(p);
  }

  function mostrarLista(lista) {
    // Algumas versões do core ESP32 devolvem o caminho inteiro ("/Registro/x.csv"): fica só o nome
    lista.forEach(function (a) { a.nome = String(a.nome || '').split('/').pop(); });
    var csvs = lista.filter(function (a) { return /\.csv$/i.test(a.nome); });
    csvs.sort(function (a, b) { return a.nome < b.nome ? 1 : -1; }); // mais recentes primeiro
    if (!csvs.length) { mostrarTexto('Nenhum registro encontrado no cartão SD.'); return; }

    box.innerHTML = '';
    csvs.forEach(function (arq, i) {
      var linha = document.createElement('div');
      linha.className = 'reg-item';

      var nome = document.createElement('span');
      nome.className = 'reg-nome';
      nome.textContent = arq.nome;
      if (i === 0) {
        var tag = document.createElement('small');
        tag.className = 'reg-tag';
        tag.textContent = 'mais recente';
        nome.appendChild(tag);
      }

      var tam = document.createElement('span');
      tam.className = 'reg-tam';
      tam.textContent = formatarTamanho(arq.tamanho);

      var link = document.createElement('a');
      link.className = 'btn btn-ghost';
      link.href = '/Registro/' + encodeURIComponent(arq.nome);
      link.setAttribute('download', arq.nome);
      link.textContent = 'Baixar';

      linha.appendChild(nome); linha.appendChild(tam); linha.appendChild(link);
      box.appendChild(linha);
    });
  }

  btn.addEventListener('click', function () {
    if (!box.hidden) { box.hidden = true; btn.textContent = 'Ver arquivos'; return; }
    box.hidden = false;
    btn.textContent = 'Fechar';
    mostrarTexto('Carregando...');
    fetch('/api/registros', { cache: 'no-store' })
      .then(function (r) { if (!r.ok) throw new Error('HTTP ' + r.status); return r.json(); })
      .then(mostrarLista)
      .catch(function () { mostrarTexto('Não foi possível ler a lista agora (cartão SD ocupado ou fora da rede do painel SENTINELA). Feche e abra de novo.'); });
  });
})();
