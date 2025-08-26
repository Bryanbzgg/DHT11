#include <WiFi.h>                // Biblioteca para conexão WiFi
#include <PubSubClient.h>        // Biblioteca para conexão MQTT
#include <DHT.h>                 // Biblioteca para Módeulo DHT11/DHT22

// Configurações para rede Wi-Fi
const char* ssid = "Rede";
const char* password = "123456789";

//Configuração de Broker MQTT
const char* mqttServer = "broker.hivemq.com"; // Host do broker MQTT publico 
const int mqttPort = 1883;                    // Porta do Broker MQTT publico
const char* mqttTopic = "ratin/lerSensor";    // Tópico onde os dados serão publicados

//Configuração do DHT22
#define DHTPIN 15 // Pino onde o sensor DHT22 esta conectado
#define DHTTYPE 11 // Tipo de sensor

#define LED_BUILTIN 2

DHT dht(DHTPIN, DHTTYPE); // Cria objeto ´dht´com o pino e tipo do sensor

// Criação dos objetos de rede MQTT
WiFiClient espClient;               // Objeto do cliente Wi-Fi
PubSubClient client(espClient);     // Objeto do cliente MQTT utilizando o cliente WiFi

unsigned long lastMsg = 0;          // Armazena o tempo da última mensagem enviada
const long interval = 2000;         // Intervalo entre publicações (2 segundos)


void setup_wifi() {
  delay(10);  // Pequeno atraso inicial
  Serial.println("Conectando ao WiFi...");
  WiFi.begin(ssid, password); // Inicia conexão Wi-Fi
  while (WiFi.status() != WL_CONNECTED) { // Aguarda até conectar
    delay(500); Serial.print(".");
  }
  Serial.println("\n✅ WiFi conectado. IP: " + WiFi.localIP().toString());
}

// Função para reconectar ao Broker MQTT (Servidor), se desconectado.
void reconnect(){
  // ID Randomico
  String clientId = "Esp32_" + String(random(0xffff), HEX);
  while(!client.connected()){
    Serial.println("Tentando conectar ao MQTT...");
    if(client.connect(clientId.c_str())){ // Tenta fazer a conexao com o ID Esp32Client 
      Serial.println("Conectado ao Broker.");
      client.subscribe(mqttTopic, 0); // Inscrever-se no tópico com QoS 0
    }else{
      Serial.println("Falha ao conectar-se... Tentando novamente em 5s...");
      Serial.print("Código da Falha: ");
      Serial.println(client.state()); // Exibe codigo do erro
      delay(5000);  // Espera para tentar novamente
    }
  }
}

void setup() {
  Serial.begin(115200);    // Inicia comunicação serial
  dht.begin();             // Inicializa o sensor DHT22
  setup_wifi();            // Inicia e conecta ao Wi-Fi
  client.setServer(mqttServer, mqttPort);  // Define o servidor MQTT e porta
  pinMode(LED_BUILTIN, OUTPUT);
}


void loop() {
  if(!client.connected()){     // Verifica se está conectado ao broker
    reconnect();         // Se não estiver, tenta reconectar
    digitalWrite(LED_BUILTIN, LOW);
  }else digitalWrite(LED_BUILTIN, HIGH);
  
  client.loop();               // Mantém a conexão MQTT ativa

  unsigned long now = millis();  // Pega o tempo atual
  if(now - lastMsg > interval){  // Verifica se ja passou o intervalo de envio
    lastMsg = now;               // Atualiza o valor da última mensagem

    // Pegar os valores de temperatura e umidade do sensor
    float h = dht.readHumidity();  // Lê a Humidade
    float t = dht.readTemperature(); // Lê a temperatura

    if(isnan(h) || isnan(t)){        // Verifica se houve erro na leitura
      Serial.println("Erro ao ler Sensor DHT22.");
      return;              // Sai da função se houver erro
    }

    // Cria uma variavel no formato JSON
    String payload = "{";
    payload += "\"temperatura\":" + String(t,1) + ",";  // Um digito decimal
    payload += "\"umidade\":" + String(h,1);  // Um digito decimal
    payload += "}";

    Serial.print("Publicando: ");  // Mostra o que será enviado
    Serial.println(payload);

    client.publish(mqttTopic, payload.c_str());  // Publica no topico definido


  }





}
