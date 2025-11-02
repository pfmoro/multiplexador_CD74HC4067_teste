# 💨 Monitor de Qualidade do Ar e Umidade com NodeMCU (ESP8266)

Este projeto utiliza uma placa NodeMCU para monitorar de forma eficiente as condições do ambiente, lendo dados de múltiplos sensores analógicos através de um multiplexador.

## 🛠️ Capacidades Atuais do Projeto

O código atual implementa a leitura e o processamento dos dados de dois sensores analógicos:

| Recurso | Descrição Detalhada |
| :--- | :--- |
| **Microcontrolador** | NodeMCU ESP8266-12E. |
| **Expansão de I/O** | Utilização de um Multiplexador Analógico **CD74HC4067** (16 canais) para expandir as capacidades de leitura analógica da NodeMCU (que possui apenas um pino ADC). |
| **Sensores Monitorados** | 1. **Sensor de Gases Tóxicos** (ex: MQ-135, MQ-2, etc. - via canal $\text{C0}$).<br>2. **Sensor de Umidade** (ex: Umidade do Solo ou Resistivo - via canal $\text{C1}$). |
| **Comunicação** | Todos os valores de leitura brutos (0-1023) dos sensores são impressos no **Monitor Serial** (taxa de $\text{115200}$ bauds) a cada 2 segundos. |
| **Seleção de Canal** | A leitura dos canais é feita sequencialmente, utilizando os pinos digitais $\text{D5}$, $\text{D6}$, $\text{D7}$ e $\text{D8}$ da NodeMCU para endereçar o multiplexador. |

## ⚙️ Configuração de Hardware

O circuito está configurado para o uso do multiplexador **CD74HC4067**.

| Pino do CD74HC4067 | Conexão na NodeMCU | Função |
| :--- | :--- | :--- |
| $\text{SIG}$ (Comum) | $\text{A0}$ | Entrada analógica principal |
| $\text{S0}$ | $\text{D5}$ (GPIO14) | Bit de seleção 0 |
| $\text{S1}$ | $\text{D6}$ (GPIO12) | Bit de seleção 1 |
| $\text{S2}$ | $\text{D7}$ (GPIO13) | Bit de seleção 2 |
| $\text{S3}$ | $\text{D8}$ (GPIO15) | Bit de seleção 3 |
| $\text{C0}$ | Saída Analógica do Sensor de Gases | Entrada do Multiplexador (Canal 0) |
| $\text{C1}$ | Saída Analógica do Sensor de Umidade | Entrada do Multiplexador (Canal 1) |
| $\text{EN}$ (Enable) | $\text{GND}$ | Mantém o multiplexador sempre ativo |
| $\text{VCC}$ | $\text{3.3V}$ | Alimentação |

## 🚀 Sugestões de Evolução Futura

O projeto pode ser expandido com as seguintes melhorias:

### 1\. Disponibilização de Dados via WebServer (IoT)

A principal evolução seria utilizar a capacidade Wi-Fi da NodeMCU (ESP8266) para:

  * **Criar um Servidor Web (Webserver)**: Disponibilizar os dados dos sensores em uma página HTML simples, acessível via navegador na rede local.
  * **Envio para Plataformas IoT**: Integrar o envio dos dados (via MQTT ou HTTP POST) para plataformas de visualização e armazenamento, como ThingSpeak, Blynk ou Google Firebase.

### 2\. Adição e Calibração de Mais Sensores

O multiplexador **CD74HC4067** possui 14 canais analógicos livres. O usuário poderá adicionar outros sensores analógicos de seu interesse, como:

  * **Sensor de Luminosidade** ($\text{LDR}$ ou similar).
  * **Sensor de Nível de Água** ($\text{Water Level}$ Sensor).
  * **Potenciômetros** ou outros sensores de interface analógica.

### 3\. Melhorias na Leitura

  * **Conversão para Unidades Físicas**: Implementar funções de calibração (`map`, linearização ou curvas de conversão) para traduzir os valores brutos ($\text{0-1023}$) para unidades legíveis, como $\text{ppm}$ (partes por milhão) para gases e $\text{%}$ (porcentagem) para umidade.
  * **Filtro de Ruído**: Implementar média móvel ou filtros digitais simples para suavizar as leituras e aumentar a estabilidade dos dados.