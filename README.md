# Projeto IoT: Monitoramento de Nível e Gestão de Ativos

Este repositório contém o código fonte e a documentação do projeto desenvolvido para a disciplina **Práticas Integradas: Camada de Aplicação** do curso de IoT no SENAI CIMATEC.

O projeto consiste em um sistema de monitoramento de nível utilizando sensores ultrassônicos, microcontrolador ESP32 e integração com nuvem via InfluxDB para gestão de dados.

## 📌 Visão Geral da Arquitetura

O projeto segue as 4 camadas da arquitetura IoT propostas no edital:

1.  **Camada de Percepção:**
    * **Hardware:** ESP32, Sensor Ultrassônico (HC-SR04) e LED indicador.
    * **Função:** Coleta a distância física (simulando nível de um reservatório ou estoque) e aciona um atuador local (LED) quando o nível atinge um limite crítico (< 10cm).
2.  **Camada de Rede:**
    * **Tecnologia:** Wi-Fi (ESP32) e Protocolo HTTP.
    * **Função:** O microcontrolador se conecta à rede local e envia os dados coletados via requisições `POST` para o servidor backend.
3.  **Camada de Serviço:**
    * **Backend:** Python com Flask.
    * **Armazenamento:** InfluxDB Cloud (Banco de Dados de Séries Temporais).
    * **Função:** Recebe os dados brutos, processa e armazena de forma persistente na nuvem.
4.  **Camada de Aplicação:**
    * **Interface:** Visualização dos dados armazenados (Dashboard).
    * **Função:** Permite o acompanhamento histórico das medições de nível.

---

## 📂 Estrutura dos Arquivos

### `ard.cpp` (Firmware - ESP32)
Código desenvolvido na Arduino IDE para o ESP32.
* **Funcionalidades:**
    * Realiza a leitura do sensor ultrassônico (com média de 3 amostras para precisão).
    * Controla o LED de status (Acende se distância < 10cm).
    * Conecta-se ao Wi-Fi configurado.
    * Envia os dados em formato JSON (`{"distancia": 12.0, "cheio": false}`) para a API.

### `app.py` (Backend - Python)
Servidor API desenvolvido com o framework Flask.
* **Funcionalidades:**
    * Expõe o endpoint `/api/dados` para receber os dados do ESP32.
    * Conecta-se ao **InfluxDB Cloud** usando a biblioteca `influxdb_client`.
    * Grava as medições no bucket especificado para posterior análise.

---

## 🛠️ Instalação e Configuração

### Pré-requisitos
* IDE do Arduino (com placas ESP32 instaladas).
* Python 3.x.
* Conta no InfluxDB Cloud.

### Passo 1: Configurar o Hardware (ESP32)
1.  Abra o arquivo `ard.cpp` na IDE do Arduino.
2.  Edite as credenciais Wi-Fi:
    ```cpp
    const char* ssid = "SEU_WIFI";
    const char* password = "SUA_SENHA";
    ```
3.  Atualize o `SERVER_URL` com o IP do computador onde rodará o servidor Python:
    ```cpp
    #define SERVER_URL "http://SEU_IP_AQUI:5000/api/dados"
    ```
4.  Faça o upload para a placa.

### Passo 2: Configurar o Backend (Python)
1.  Instale as dependências:
    ```bash
    pip install flask influxdb-client
    ```
2.  No arquivo `app.py`, configure suas credenciais do InfluxDB:
    ```python
    TOKEN = "SEU_TOKEN_INFLUXDB"
    ORG = "SUA_ORG"
    BUCKET = "NOME_DO_BUCKET"
    ```
    *Atenção:* Certifique-se de ajustar o mapeamento das variáveis (ex: `nivel_tinta` recebendo `distancia`) conforme a necessidade do seu dashboard.
3.  Execute o servidor:
    ```bash
    python app.py
    ```

---

## 📝 Autores
* **Nome do Aluno / Equipe**

---
*Projeto avaliativo - SENAI CIMATEC - 2025*
