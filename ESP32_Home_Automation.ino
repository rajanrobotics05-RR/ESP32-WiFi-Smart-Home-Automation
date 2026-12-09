
#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// Relay GPIO pins
const int RELAY1_PIN = 23;
const int RELAY2_PIN = 22;

// Most 2-channel relay modules are active LOW.
// Change to false if your module is active HIGH.
const bool RELAY_ACTIVE_LOW = true;

bool load1On = false;
bool load2On = false;

WebServer server(80);

void controlRelay(int pin, bool state) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(pin, state ? LOW : HIGH);
  } else {
    digitalWrite(pin, state ? HIGH : LOW);
  }
}

String getStatusJSON() {
  String json = "{";
  json += "\"load1\":";
  json += load1On ? "true" : "false";
  json += ",\"load2\":";
  json += load2On ? "true" : "false";
  json += "}";

  return json;
}

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Home Automation</title>
<style>
body {
  font-family: Arial, sans-serif;
  background: #eef3f8;
  text-align: center;
  padding: 18px;
}
.card {
  max-width: 430px;
  margin: auto;
  background: white;
  padding: 22px;
  border-radius: 16px;
  box-shadow: 0 3px 14px #0002;
}
h2 { color: #173765; }
.device {
  padding: 18px;
  margin: 15px 0;
  border: 1px solid #ddd;
  border-radius: 12px;
}
.status {
  font-size: 22px;
  font-weight: bold;
  margin: 10px;
}
.on { color: green; }
.off { color: #777; }
button {
  padding: 12px 22px;
  border: none;
  border-radius: 8px;
  color: white;
  font-size: 16px;
  margin: 5px;
}
.btnOn { background: #218838; }
.btnOff { background: #d62828; }
.small { color: #666; font-size: 13px; }
</style>
</head>
<body>
<div class="card">
  <h2>Rajan Robotics</h2>
  <h3>Smart Home Automation</h3>
  <p>ESP32 Wi-Fi Load Controller</p>
  <hr>

  <div class="device">
    <h3>Load 1 – Light</h3>
    <div id="status1" class="status off">OFF</div>
    <button class="btnOn" onclick="controlLoad(1,'on')">
      ON
    </button>
    <button class="btnOff" onclick="controlLoad(1,'off')">
      OFF
    </button>
  </div>

  <div class="device">
    <h3>Load 2 – Fan</h3>
    <div id="status2" class="status off">OFF</div>
    <button class="btnOn" onclick="controlLoad(2,'on')">
      ON
    </button>
    <button class="btnOff" onclick="controlLoad(2,'off')">
      OFF
    </button>
  </div>

  <p id="message" class="small">Connecting...</p>
  <p class="small">Local Wi-Fi Dashboard<br>
  No Internet Required</p>
</div>

<script>
async function controlLoad(channel, state) {
  try {
    const response = await fetch(
      '/control?channel=' + channel + '&state=' + state
    );

    if (!response.ok) {
      throw new Error('Command failed');
    }

    await updateStatus();
  } catch (error) {
    document.getElementById('message').textContent =
      'Unable to send command';
  }
}

async function updateStatus() {
  try {
    const response = await fetch('/status');
    const data = await response.json();

    const s1 = document.getElementById('status1');
    const s2 = document.getElementById('status2');

    s1.textContent = data.load1 ? 'ON' : 'OFF';
    s1.className = 'status ' + (data.load1 ? 'on' : 'off');

    s2.textContent = data.load2 ? 'ON' : 'OFF';
    s2.className = 'status ' + (data.load2 ? 'on' : 'off');

    document.getElementById('message').textContent =
      'Dashboard connected';

  } catch (error) {
    document.getElementById('message').textContent =
      'Connection lost';
  }
}

setInterval(updateStatus, 2000);
updateStatus();
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleStatus() {
  server.send(200, "application/json", getStatusJSON());
}

void handleControl() {
  if (!server.hasArg("channel") ||
      !server.hasArg("state")) {
    server.send(400, "text/plain", "Missing parameters");
    return;
  }

  int channel = server.arg("channel").toInt();
  String state = server.arg("state");

  bool turnOn;

  if (state == "on") {
    turnOn = true;
  } else if (state == "off") {
    turnOn = false;
  } else {
    server.send(400, "text/plain", "Invalid state");
    return;
  }

  if (channel == 1) {
    load1On = turnOn;
    controlRelay(RELAY1_PIN, load1On);
  } else if (channel == 2) {
    load2On = turnOn;
    controlRelay(RELAY2_PIN, load2On);
  } else {
    server.send(400, "text/plain", "Invalid channel");
    return;
  }

  Serial.print("Load ");
  Serial.print(channel);
  Serial.print(": ");
  Serial.println(state);

  server.send(200, "application/json", getStatusJSON());
}

void setup() {
  Serial.begin(115200);

  // Set safe output levels before enabling relay outputs
  digitalWrite(RELAY1_PIN, RELAY_ACTIVE_LOW ? HIGH : LOW);
  digitalWrite(RELAY2_PIN, RELAY_ACTIVE_LOW ? HIGH : LOW);

  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);

  controlRelay(RELAY1_PIN, false);
  controlRelay(RELAY2_PIN, false);

  WiFi.softAP(ssid, password);

  Serial.println("\nSmart Home Automation Started");
  Serial.print("Wi-Fi SSID: ");
  Serial.println(ssid);
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/control", handleControl);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}
