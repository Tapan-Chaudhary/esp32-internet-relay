
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <time.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* MQTT_SERVER = "broker.mqtty.com";
const int MQTT_PORT = 8883;

const char* MQTT_USER = "YOUR_MQTT_USERNAME";
const char* MQTT_PASSWORD = "YOUR_MQTT_PASSWORD";

const char ROOT_CA[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)EOF";

#define RELAY_PIN 25

WiFiClientSecure secureClient;
PubSubClient mqtt(secureClient);

bool relayState = false;

// Reconnection timers
unsigned long lastWiFiAttempt = 0;
unsigned long lastMQTTAttempt = 0;

const unsigned long WIFI_INTERVAL = 10000;
const unsigned long MQTT_INTERVAL = 5000;

// Relay control
void setRelay(bool state) {
  relayState = state;

  // Active LOW relay
  digitalWrite(RELAY_PIN, state ? LOW : HIGH);

  Serial.println(state ? "Relay ON" : "Relay OFF");

  if (mqtt.connected()) {
    mqtt.publish(STATE_TOPIC, state ? "ON" : "OFF", true);
  }
}

// MQTT callback
void mqttCallback(char* topic, byte* payload,
                  unsigned int length) {

  if (String(topic) != COMMAND_TOPIC) return;

  if (length == 2 &&
      payload[0] == 'O' && payload[1] == 'N') {
    setRelay(true);
  }
  else if (length == 3 &&
           payload[0] == 'O' &&
           payload[1] == 'F' &&
           payload[2] == 'F') {
    setRelay(false);
  }
  else {
    Serial.println("Invalid relay command");
  }
}

// Wi-Fi management
void manageWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  if (mqtt.connected()) {
    mqtt.disconnect();
  }

  unsigned long now = millis();

  if (now - lastWiFiAttempt >= WIFI_INTERVAL) {
    lastWiFiAttempt = now;

    Serial.println("Wi-Fi disconnected. Reconnecting...");
    WiFi.reconnect();
  }
}

// MQTT management
void manageMQTT() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (mqtt.connected()) return;

  unsigned long now = millis();

  if (now - lastMQTTAttempt < MQTT_INTERVAL) return;

  lastMQTTAttempt = now;

  Serial.println("Connecting to MQTT...");

  String clientId = "ESP32-Relay-" +
                    String((uint32_t)ESP.getEfuseMac(), HEX);

  if (mqtt.connect(
        clientId.c_str(),
        MQTT_USER,
        MQTT_PASSWORD,
        STATUS_TOPIC,
        1,
        true,
        "offline")) {

    Serial.println("MQTT connected");

    mqtt.publish(STATUS_TOPIC, "online", true);

    mqtt.subscribe(COMMAND_TOPIC);

    // Synchronize state after reconnecting
    mqtt.publish(STATE_TOPIC,
                 relayState ? "ON" : "OFF", true);

  } else {
    Serial.print("MQTT connection failed: ");
    Serial.println(mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);

  // Initialize relay in OFF state
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  relayState = false;

  // Wi-Fi setup
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // TLS certificate verification
  configTime(0, 0, "pool.ntp.org", "time.google.com");

  time_t now = time(nullptr);

  Serial.print("Waiting for time");

  while (now < 1700000000) {
    delay(500);
    Serial.print(".");
    now = time(nullptr);
  }

  Serial.println("\nTime synchronized");

  secureClient.setCACert(ROOT_CA);

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(5);

  Serial.println("ESP32 initialized");
}

void loop() {
  manageWiFi();
  manageMQTT();

  if (mqtt.connected()) {
    mqtt.loop();
  }

  // Other application tasks can run here
}
