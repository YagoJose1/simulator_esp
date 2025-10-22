// esp_mqtt_sub.ino
// Compatível com ESP8266 e ESP32
// Recebe JSON via MQTT e usa os dados como se viesse do sensor.

#include <Arduino.h>

// Descomente uma das linhas conforme sua placa:
#if defined(ESP8266)
  #include <ESP8266WiFi.h>
#else
  #include <WiFi.h>
#endif

#include <PubSubClient.h>
#include <ArduinoJson.h>

// ===== CONFIGURE AQUI =====
const char* ssid = "SEU_SSID";
const char* password = "SUA_SENHA";
const char* mqtt_server = "test.mosquitto.org"; // ou IP do seu broker
const uint16_t mqtt_port = 1883;
const char* topic_sub = "casa/sala/sensor1";
// ==========================

WiFiClient espClient;
PubSubClient client(espClient);

void handle_message(char* topic, byte* payload, unsigned int length) {
  // payload não é terminado em \\0, vamos copiar e terminar
  String s;
  s.reserve(length + 1);
  for (unsigned int i = 0; i < length; i++) s += (char)payload[i];

  // Parse JSON (ajuste o tamanho do buffer conforme necessário)
  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, s);
  if (err) {
    Serial.print("JSON parse error: ");
    Serial.println(err.c_str());
    return;
  }

  // Leia os campos que interessam
  const char* device = doc["device"] | "unknown";
  long ts = doc["timestamp"] | 0;
  float temperature = doc["temperature"] | NAN;
  float humidity = doc["humidity"] | NAN;
  int analog = doc["analog"] | -1;

  // Aqui você faz o que quiser com os dados — por agora imprimimos
  Serial.println("---- Mensagem recebida ----");
  Serial.print("topic: "); Serial.println(topic);
  Serial.print("device: "); Serial.println(device);
  Serial.print("timestamp: "); Serial.println(ts);
  Serial.print("temperature: "); Serial.println(temperature);
  Serial.print("humidity: "); Serial.println(humidity);
  Serial.print("analog: "); Serial.println(analog);

  // Exemplo: tomar decisão (simples)
  if (!isnan(temperature) && temperature > 25.0) {
    Serial.println("Temperatura alta! Acionando relé (exemplo).");
    // digitalWrite(RELAY_PIN, HIGH);
  }
  Serial.println("---------------------------");
}

void callback(char* topic, byte* payload, unsigned int length) {
  handle_message(topic, payload, length);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Tentando conectar ao MQTT...");
    if (client.connect("esp_subscriber")) {
      Serial.println("conectado.");
      client.subscribe(topic_sub);
      Serial.print("Inscrito no tópico: "); Serial.println(topic_sub);
    } else {
      Serial.print("falhou, rc=");
      Serial.print(client.state());
      Serial.println(" tentando novamente em 5s");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(10);
  Serial.println();
  Serial.print("Conectando em ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi conectado. IP: ");
  Serial.println(WiFi.localIP());

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
