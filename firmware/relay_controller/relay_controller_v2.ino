
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32-Relay";
const char* password = "relay1234";

#define RELAY_PIN 25

WebServer server(80);

bool relayState = false;

// Active LOW relay
void setRelay(bool state) {
  relayState = state;
  digitalWrite(RELAY_PIN, state ? LOW : HIGH);
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Relay</title>
  <style>
    body {
      font-family: Arial;
      text-align: center;
      background: #101827;
      color: white;
      padding-top: 70px;
    }
    .card {
      background: #1e293b;
      padding: 30px;
      border-radius: 18px;
      max-width: 320px;
      margin: auto;
    }
    .status {
      font-size: 24px;
      margin: 25px;
    }
    button {
      padding: 15px 35px;
      font-size: 20px;
      border: none;
      border-radius: 10px;
      color: white;
      cursor: pointer;
    }
    .on { background: #16a34a; }
    .off { background: #dc2626; }
  </style>
</head>
<body>
  <div class="card">
    <h1>ESP32 Relay</h1>
    <div class="status">
      Relay is <strong id="state">...</strong>
    </div>
    <button id="toggle" onclick="toggleRelay()">...</button>
  </div>

  <script>
    async function updateState() {
      const response = await fetch('/state');
      const data = await response.json();

      document.getElementById('state').textContent =
        data.on ? 'ON' : 'OFF';

      const button = document.getElementById('toggle');
      button.textContent = data.on ? 'Turn OFF' : 'Turn ON';
      button.className = data.on ? 'on' : 'off';
    }

    async function toggleRelay() {
      await fetch('/toggle', { method: 'POST' });
      updateState();
    }

    updateState();
    setInterval(updateState, 2000);
  </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void handleState() {
  String json = "{\"on\":";
  json += relayState ? "true" : "false";
  json += "}";
  server.send(200, "application/json", json);
}

void handleToggle() {
  setRelay(!relayState);
  handleState();
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);

  WiFi.softAP(ssid, password);

  Serial.println("WiFi started");
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/state", HTTP_GET, handleState);
  server.on("/toggle", HTTP_POST, handleToggle);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}
