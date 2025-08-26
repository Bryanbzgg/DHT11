# 🌡️ ESP32 + DHT11 + MQTT + LED WiFi

Projeto utilizando **ESP32** para leitura de temperatura e umidade com o sensor **DHT11**, enviando os dados para um broker **MQTT** público.  
Além disso, o **LED embutido do ESP32** é utilizado como indicador de conexão WiFi (acende quando conectado).

---

## 📋 Funcionalidades
- Conecta o ESP32 à rede **WiFi**.
- Lê valores de **temperatura e umidade** do sensor **DHT11**.
- Publica os dados em formato **JSON** em um **tópico MQTT**.
- **LED embutido** do ESP32 acende quando o WiFi é conectado.
- Reconexão automática em caso de queda do WiFi ou do MQTT.

---

## 🛠️ Hardware Necessário
- ESP32
- Sensor DHT11
- Protoboard + Jumpers

---

## 🔌 Conexões

| DHT11       | ESP32         |
|-------------|---------------|
| VCC (pino 1)| 3.3V          |
| DATA (pino 2)| GPIO 15       |
| NC (pino 3) | Não conectado |
| GND (pino 4)| GND           |

---

## 📡 Configurações Principais
No código, altere para sua rede WiFi:

```cpp
const char* ssid = "SuaRedeWiFi";
const char* password = "SenhaDaRede";
```

## ⌨️ Topico MQTT usado
const char* mqttTopic = "ratin/lerSensor";

## 🤖 Broker MQTT público utilizado:
const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;
