from flask import Flask, request, jsonify
from influxdb_client import InfluxDBClient, Point
from influxdb_client.client.write_api import SYNCHRONOUS
import datetime

app = Flask(__name__)

# --- CONFIGURAÇÃO INFLUXDB CLOUD ---
# Preencha com seus dados do InfluxDB Cloud
TOKEN = "mSmC_gRN--256su1PsylNP60AVHbJ51mWf9-jjalI5d2mTbGDqbex2KCXnPNRojb9CtsLBmpk9g8EzBBiimVgw=="
ORG = "686fb86c624d5d9d"  # Ex: email@exemplo.com ou ID da organização
URL = "https://us-east-1-1.aws.cloud2.influxdata.com"
BUCKET = "IOTTOI"

# Inicializa o cliente do banco de dados
client = InfluxDBClient(url=URL, token=TOKEN, org=ORG)
write_api = client.write_api(write_options=SYNCHRONOUS)

@app.route('/api/dados', methods=['POST'])
def receber_dados():
    try:
        data = request.get_json()
        print(f"Recebido: {data}")

        # O ESP32 envia: nivel_tinta, temperatura, umidade, luminosidade, presenca
        
        # Criar o ponto de dados para o InfluxDB
        ponto = Point("leitura_fabrica") \
            .tag("sensor_id", "esp32_monitor") \
            .field("nivel_tinta", float(data.get('nivel_tinta', 0))) \
            .field("temperatura", float(data.get('temperatura', 0))) \
            .field("umidade", float(data.get('umidade', 0))) \
            .field("luminosidade", int(data.get('luminosidade', 0))) \
            .field("presenca", int(data.get('presenca', 0)))
            
        # Escrever no banco
        write_api.write(bucket=BUCKET, org=ORG, record=ponto)
        
        print("Dados salvos no InfluxDB com sucesso.")
        return jsonify({"status": "sucesso", "mensagem": "Dados gravados"}), 200

    except Exception as e:
        print(f"Erro ao processar: {e}")
        return jsonify({"status": "erro", "mensagem": str(e)}), 500

if __name__ == '__main__':
    # Roda o servidor na porta 5000 acessível na rede (host='0.0.0.0')
    app.run(host='0.0.0.0', port=5000, debug=True)