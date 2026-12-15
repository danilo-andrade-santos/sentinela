# SENTINELA

Monitoramento preditivo para torno mecânico, com ESP32-S3.
TCC da ETEC Lauro Gomes · Protótipo · 100% offline

<img height="520" alt="iii_feira_unifesp" src="https://github.com/user-attachments/assets/0a535d71-1ef8-4cb7-ae9d-82542f13963d" />
<img height="520" alt="apresentacao_sentinela" src="https://github.com/user-attachments/assets/2b1ee065-ca67-4866-b9c6-ec0bef13c209" />


## A pergunta do projeto

Como acompanhar a saúde de um torno mecânico sem mexer na máquina e sem depender de uma solução comercial cara e fechada?

## A resposta

O SENTINELA é um painel de monitoramento preditivo. Ele lê sensores do torno, guarda os dados em um cartão SD e mostra tudo na tela do painel e em um site próprio. O site funciona pelo Wi-Fi do painel, sem internet.

O projeto é aberto, reprogramável e de baixo custo. Acompanha todo o caminho do dado, da leitura do sensor até o gráfico no celular.

### Retrofit não invasivo

- **Só observa:** nenhum módulo atua sobre o torno, nem comanda contatores ou o acionamento.
- **Torno intocado:** instalado em um Romi IMOR PRN-320, sem alterar a parte elétrica ou mecânica.
- **Sinalização visual:** alertas na tela, na fita de LEDs e no site, sem sirenes na oficina.
- **Caixa IP65:** eletrônica vedada contra poeira e respingos, com fonte de 5 V / 3 A e interruptor.

## O que o painel mede:

| Sensor / módulo | O que faz |
|---|---|
| ESP32-S3 | Microcontrolador dual-core com Wi-Fi. Processa tudo na borda. |
| PZEM-004T | Tensão, corrente, potência, consumo, frequência e fator de potência do motor. |
| 2x ZMPT101B | Tensão alternada, com isolamento por transformador. |
| ADXL345 | Acelerômetro de 3 eixos: pico, RMS de aceleração e RMS de velocidade. |
| Sensor Hall | Rotação (RPM) do eixo-árvore. |
| Termopar tipo K | Temperatura do torno. |
| INA219 | Tensão, corrente e potência em corrente contínua. |
| DHT11 e MQ-2 | Temperatura, umidade, fumaça e gases dentro do painel. |
| VL53L0X | Distância por tempo de voo (ToF), com laser infravermelho. |
| RTC DS3231 | Data e hora exatas de cada registro. |
| Fita de 10 LEDs | Estado resumido de cada sensor. |
| LCD 128×64 e OLED 0,96" | IHM principal e últimas falhas. |

## Como funciona

- **Dois núcleos:** com FreeRTOS, o Core 1 lê os sensores. O Core 0 cuida da IHM, do datalogger e do site.
- **IHM com mais de 250 telas:** encoder e três botoeiras. Verde entra, vermelha volta, amarela vai ao início.
- **Estado resumido:** a fita de 10 LEDs mostra cada sensor. O OLED guarda as últimas falhas.
- **Datalogger:** um arquivo `.csv` por sessão no cartão SD, gravado a cada 3 s com data e hora do RTC.
- **Servidor web:** o site fica no cartão SD e é servido pelo Wi-Fi do painel, para até 2 acessos ao mesmo tempo. Os dados são atualizados a cada 0,5 s.
- **Calculadora de oficina:** conicidade, usinagem e RPM. Roda no celular, sem internet.

## Estrutura do repositorio:

```
sentinela/
├─ RetroffittingTCC_7_1/   Firmware em C/C++ (IDE Arduino)
│                          um módulo para cada sensor, IHM, RTC,
│                          datalogger em SD e servidor web
├─ Copia_SD_TCC_7_1/       Cópia do conteúdo do cartão SD
│  ├─ index.html           Página inicial
│  ├─ documentacao.html    Documentação e downloads
│  ├─ calculadora.html     Calculadora de oficina
│  ├─ supervisorio.html    Supervisório com os dados ao vivo
│  ├─ style.css e script.js
│  ├─ docs/                PDFs do TCC e dos resumos estendidos
│  ├─ images/              Fotos da equipe e do projeto
│  └─ Registro/            Registros (CSV) dos testes práticos
├─ LICENSE
└─ README.md
```

## Como usar

### 1. Preparar o cartão SD

1. Formatar o cartão em **FAT32**.
2. Copiar **o conteúdo** da pasta `Copia_SD_TCC_7_1` para a raiz do cartão. As páginas ficam na raiz, e `docs`, `images` e `Registro` ficam como pastas.
3. Os nomes dos arquivos precisam ficar iguais. O site usa o caminho do arquivo no cartão como endereço.

O arquivo `docs/codigo_esp32.zip`, usado pelo botão de download do site, não contém o código nesse repositório. Para utiliza-lo corretamente é necessario transformar em .zip o código principal (`RetroffittingTCC_7_1`) e normear para (`codigo_esp32`) dentro da pasta docs.

### 2. Gravar o firmware

1. Abrir o projeto da pasta `RetroffittingTCC_7_1` na IDE Arduino.
2. Selecionar a placa ESP32-S3.
3. Conferir nome e senha do Wi-Fi (que deve conter no minimo 8 digitos) do painel no arquivo `info.h`.
4. Compilar e gravar.

### 3. Acessar o site

1. Ligar o painel com o cartão SD inserido.
2. Conectar o celular ou o PC na rede Wi-Fi do painel.
3. Abrir no navegador o endereço mostrado no monitor serial. Em modo Access Point, o ESP32 costuma usar `192.168.4.1`.

## Documentação

- [TCC completo (PDF)](Copia_SD_TCC_7_1/docs/tcc_completo.pdf)
- [Resumos estendidos (PDF)](Copia_SD_TCC_7_1/docs/resumos_estendidos.pdf)
- Registros dos testes práticos: pasta `Copia_SD_TCC_7_1/Registro`

<img height="310" alt="foto_interna_sentinela" src="https://github.com/user-attachments/assets/233eacdd-d063-4903-a0ee-486b62e4fd04" /><img height="310" alt="foto_sentinela_fechado" src="https://github.com/user-attachments/assets/cbf47c9e-9e8a-4d96-a311-c3652db216e6" />


## Observações

- Enquanto houver alguém conectado no Wi-Fi do painel, o datalogger **pausa** a gravação no SD. Ela volta sozinha quando todos saírem. Um PC, celular ou Node-RED conectado também conta como acesso.
- A rede aceita no máximo 2 conexões ao mesmo tempo.
- Este é um protótipo. A senha padrão do Wi-Fi é simples e deve ser trocada em uso real.

## Próximos passos

- **Preparo para TinyML:** os dados já são salvos em formato pronto para treinar uma IA de predição de falhas.
- **Expansão:** alertas na nuvem via Wi-Fi/MQTT (Telegram) e ligação com outras máquinas via ESP-NOW.
- **Comando Elétrico do Torno:** atuação direta dos contatores do sentinela no comando elétrico para ligar e desligar o torno conforme o diagrama abaixo, seguindo a norma NR10 (KEx Representa o "Contator Eletrônico" do Sentinela):

<img width="400" alt="Sentinela_Comando_Eletrico" src="https://github.com/user-attachments/assets/8e1d827d-c259-4c9a-bcc0-fd7b9b833013" />


## Equipe

- Integrantes: Danilo Andrade Santos, Gabriel Nunes da Silva, Livia Santana
- Orientadores: João Meire, Luiz Carlos (Coordenador).

## Banner

[Banner_Sentinela_80x120_v10_oficial.pdf](https://github.com/user-attachments/files/36359579/Banner_Sentinela_80x120_v10_oficial.pdf)

## Tabela de Pinos ESP32-S3

Divisão de pinos Final x Ideal. A tabela Final corresponde a pinagem do projeto atual e da programação presente nesse repositório, porém a tabela ideal, corresponde a uma nova analise da divisão dos pinos de forma que todos os componentes do painel SENTINELA sejam utilizados de forma organizada e sem falta de pinos. 

[ESP32S3_Pinagem_Sentinela.xlsx](https://github.com/user-attachments/files/36359624/ESP32S3_Pinagem_Sentinela.xlsx)

## Licença

Distribuído sob a licença MIT. Veja o arquivo [LICENSE](LICENSE).
