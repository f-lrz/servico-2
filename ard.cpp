#include <WiFi.h>
#include <HTTPClient.h>

// --- CONFIGURAÇÕES DE REDE ---
const char* ssid = "Wild'Phone";
const char* password = "Selvagem";

// IMPORTANTE: Substitua o IP abaixo pelo endereço IPv4 do computador rodando o Flask.
// No Windows use 'ipconfig', no Linux/Mac use 'ifconfig' para descobrir.
// Exemplo: "http://192.168.1.15:5000/api/dados"
#define SERVER_URL "http://192.168.151.27:5000/api/dados"

// --- CONFIGURAÇÕES DO SENSOR E PINOS ---
const int TRIG_PIN = 5;   
const int ECHO_PIN = 18;  
const int LED_PIN = 2;    

// Configurações do Ultrassom
#define SOUND_SPEED 0.0343
const unsigned long PULSE_TIMEOUT = 30000UL;

// Timer para envio de dados (não bloquear o sensor)
unsigned long lastTime = 0;
unsigned long timerDelay = 5000; // Enviar dados a cada 5 segundos

void setup() {
  Serial.begin(115200);
  
  // Configuração dos Pinos
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT_PULLDOWN);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);

  // Conexão WiFi
  WiFi.begin(ssid, password);
  Serial.println("Conectando ao WiFi");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Conectado! IP: ");
  Serial.println(WiFi.localIP());
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, PULSE_TIMEOUT);

  if (duration == 0) {
    return -1.0; 
  }
  return (duration * SOUND_SPEED) / 2.0;
}

void loop() {
  // 1. LER SENSOR (Média de 3 leituras)
  float d1 = readDistanceCm(); delay(30);
  float d2 = readDistanceCm(); delay(30);
  float d3 = readDistanceCm();

  float validReadings[3];
  int count = 0;
  if (d1 > 0) validReadings[count++] = d1;
  if (d2 > 0) validReadings[count++] = d2;
  if (d3 > 0) validReadings[count++] = d3;

  float distancia_final = 0;
  bool esta_cheio = false;

  if (count > 0) {
    float sum = 0;
    for (int i=0; i<count; i++) sum += validReadings[i];
    distancia_final = sum / count;

    // Lógica do LED e Status "Cheio" (Exemplo: menor que 10cm está cheio)
    if (distancia_final < 10.0) {
      digitalWrite(LED_PIN, HIGH);
      esta_cheio = true;
    } else {
      digitalWrite(LED_PIN, LOW);
      esta_cheio = false;
    }
    
    Serial.print("Dist: ");
    Serial.print(distancia_final);
    Serial.println(" cm");
  } else {
    Serial.println("Erro de leitura");
  }

  // 2. ENVIAR PARA O SERVIDOR (A cada X segundos)
  if ((millis() - lastTime) > timerDelay) {
    if(WiFi.status() == WL_CONNECTED && count > 0){
      HTTPClient http;

      http.begin(SERVER_URL);
      http.addHeader("Content-Type", "application/json");

      // Construir JSON Manualmente
      // Formato esperado pelo Python: {"distancia": 12.5, "cheio": false}
      String jsonPayload = "{";
      jsonPayload += "\"distancia\": " + String(distancia_final) + ",";
      jsonPayload += "\"cheio\": " + String(esta_cheio ? "true" : "false");
      jsonPayload += "}";

      Serial.println("Enviando JSON: " + jsonPayload);
      
      int httpResponseCode = http.POST(jsonPayload);

      if (httpResponseCode > 0) {
        String response = http.getString();
        Serial.println("Resposta Servidor: " + String(httpResponseCode));
        Serial.println(response);
      } else {
        Serial.print("Erro no envio: ");
        Serial.println(httpResponseCode);
      }
      http.end();
    } else {
      Serial.println("WiFi desconectado ou erro de leitura. Pulando envio.");
    }
    lastTime = millis();
  }

  delay(100); 
}