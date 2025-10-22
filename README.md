# 🌡️ **Simulador de Sensor MQTT com ESP8266 / ESP32**

> 🧠 Projeto para testar sistemas IoT sem precisar do sensor físico — usando um **simulador em Python** e um **receptor ESP8266/ESP32 via MQTT**.

---

## 🧭 **Visão Geral**

Este projeto permite **simular dados de sensores** (como temperatura, umidade e leitura analógica) e enviá-los para um **ESP8266 ou ESP32** em tempo real via **MQTT**.

🛰️ O ESP se conecta ao mesmo *broker* MQTT e recebe os dados, como se viessem de um sensor real.

Assim, você pode desenvolver **todo o sistema IoT antes de ter o hardware físico** — depois basta substituir o simulador pelo sensor real. 😉

---

## ⚙️ **Arquitetura do Sistema**

```
┌────────────────────┐       MQTT       ┌─────────────────────┐
│  💻 simulador_sensor.py │  ───────────▶  🌐 Broker MQTT (ex: test.mosquitto.org)
└────────────────────┘                  └──────────▲──────────┘
                                                   │
                                                   │
                                         ┌──────────┴──────────┐
                                         │  🔌 ESP8266 / ESP32 │
                                         │  Recebe dados JSON  │
                                         └─────────────────────┘
```

---

## 🧩 **Conteúdo do Projeto**

| Arquivo               | Descrição                                                  |
| --------------------- | ---------------------------------------------------------- |
| `simulador_sensor.py` | Script em Python que envia dados JSON simulados via MQTT   |
| `esp_mqtt_sub.ino`    | Código para ESP8266/ESP32 que recebe e interpreta os dados |
| `README.md`           | Este arquivo com instruções detalhadas                     |

---

## 🐍 **Simulador em Python**

### 📦 Instalação do Python e dependências

1. Baixe o Python (3.10 ou superior) em [https://www.python.org/downloads/](https://www.python.org/downloads/)
2. Marque ✅ **“Add Python to PATH”** durante a instalação
3. Instale o pacote MQTT:

   ```bash
   python -m ensurepip --default-pip
   python -m pip install paho-mqtt
   ```

---

### ▶️ **Rodando o simulador**

Execute o script:

```bash
python simulador_sensor.py --broker test.mosquitto.org --topic casa/sala/sensor1 --interval 2
```

📡 Isso publicará mensagens JSON como:

```json
{
  "device": "simulador_01",
  "timestamp": 1729618813,
  "temperature": 22.7,
  "humidity": 43.5,
  "analog": 512
}
```

💬 Cada 2 segundos (intervalo configurável), um novo pacote é enviado ao broker MQTT.

---

## ⚡ **ESP8266 / ESP32 Receptor**

### 🧱 Bibliotecas necessárias (Arduino IDE)

> Instale pelo **Gerenciador de Bibliotecas**:

* `PubSubClient`
* `ArduinoJson` (versão 6.x)

---

### ⚙️ **Configurações**

No arquivo `esp_mqtt_sub.ino`, edite as linhas:

```cpp
const char* ssid = "SEU_SSID";
const char* password = "SUA_SENHA";
const char* mqtt_server = "test.mosquitto.org";
```

---

### 🔌 **Upload e Teste**

1. Conecte seu ESP8266 / ESP32 via USB
2. Selecione a placa e porta corretas no Arduino IDE
3. Faça upload do código
4. Abra o **Serial Monitor (115200 baud)**

Você verá algo como:

```
WiFi conectado. IP: 192.168.0.102
Inscrito no tópico: casa/sala/sensor1
---- Mensagem recebida ----
device: simulador_01
temperature: 22.7
humidity: 43.5
analog: 512
---------------------------
```

---

## 🧠 **Como Funciona**

1. O Python publica dados no tópico MQTT `casa/sala/sensor1`
2. O ESP se inscreve nesse mesmo tópico
3. Sempre que chega uma nova mensagem JSON:

   * O ESP decodifica os campos (`temperature`, `humidity`, etc.)
   * Pode **imprimir**, **acionar relés**, ou **enviar para outro sistema**

---

## 🔄 **Trocando o Simulador pelo Sensor Real**

Quando você tiver o sensor físico (ex: DHT11, DHT22, BMP180 etc):

* Basta fazer o ESP ler o sensor e publicar no mesmo tópico MQTT.
* O sistema que hoje lê o simulador vai funcionar **sem mudar nada**.

📍 Exemplo (pseudo):

```cpp
float temp = dht.readTemperature();
float hum = dht.readHumidity();
StaticJsonDocument<128> doc;
doc["device"] = "sensor_real";
doc["temperature"] = temp;
doc["humidity"] = hum;
char buffer[128];
serializeJson(doc, buffer);
client.publish("casa/sala/sensor1", buffer);
```

---

## 🧰 **Dicas de Depuração**

| Situação                  | Solução                                                               |
| ------------------------- | --------------------------------------------------------------------- |
| ❌ Não conecta ao broker   | Verifique se o Wi-Fi está certo e o broker online                     |
| ⚠️ JSON parse error       | Confirme que o payload do simulador é JSON válido                     |
| 🕒 Nada aparece no Serial | Veja se o ESP está inscrito no mesmo tópico                           |
| 🔒 Broker bloqueado       | Teste outro, como `broker.hivemq.com` ou instale Mosquitto localmente |

---

## 🧱 **Instalando um Broker Local (opcional)**

Se quiser rodar o sistema 100% localmente:

```bash
# Windows / Linux
sudo apt install mosquitto mosquitto-clients
```

Depois:

```bash
mosquitto_sub -h localhost -t casa/sala/sensor1 -v
```

E o simulador:

```bash
python simulador_sensor.py --broker localhost --topic casa/sala/sensor1
```

---

## 🎨 **Demonstração Visual**

```
┌────────────┐        ┌──────────────┐        ┌────────────────┐
│  PC / RPi  │  MQTT  │   Broker     │  MQTT  │   ESP8266/32   │
│ (Python)   │ ─────▶ │ Mosquitto    │ ─────▶ │ Display / Ação │
└────────────┘        └──────────────┘        └────────────────┘
```

---

## 🏁 **Conclusão**

✅ Simule sensores facilmente
✅ Teste o sistema antes do hardware real
✅ Troque a fonte de dados sem mudar o código no ESP

> 💡 Ideal para **prototipagem IoT**, **testes de API**, **dashboards MQTT**, ou **ensino de IoT e automação**.

---

### 👨‍💻 Autor

**KeyCore IoT Labs**
💬 Projeto open-source — use, modifique e compartilhe livremente.

📧 Suporte / dúvidas: *adicione seu contato aqui*
📅 Atualizado em: **Outubro/2025**
