// MOTION SENSOR NODE (D1 Mini #2)
// Joins the "LightNet" WiFi network created by the light node and tells
// it to turn on whenever motion is detected. No router involved.
//
// What it does:
//   - Connects to the "LightNet" network, retrying every 5 seconds if it drops.
//   - Reads the PIR sensor. When motion STARTS (not the whole time it's
//     detected), it calls http://192.168.4.1/on on the light node.
//   - If the light node doesn't answer, it keeps retrying every half second
//     until it gets an "OK" (HTTP 200) back.
//   - Prints "Motion detected" and the light node's reply to the Serial
//     Monitor (115200 baud).
//
// Hardware: PIR motion sensor (e.g. HC-SR501), output wire on D5 (GPIO14).
// Note: this board never sends /off, so the light stays on once triggered.

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// ---- Must match the light node ----
const char* WIFI_SSID = "LightNet";
const char* WIFI_PASS = "lightnet1234";
const char* LIGHT_URL_ON = "http://192.168.4.1/on";

// ---- PIR motion sensor (e.g. HC-SR501) ----
#define PIR_PIN D5   // GPIO14. Avoid D3/D4/D8, they affect boot.

bool lastMotion = false;
bool pendingOn = false;   // true until the light has confirmed "on"

void connectWiFi() {
  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
}

bool sendLightOn() {
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(2000);

  if (!http.begin(client, LIGHT_URL_ON)) return false;
  int code = http.GET();
  http.end();

  Serial.print("Sent /on, response: ");
  Serial.println(code);
  return code == 200;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  connectWiFi();
}

void loop() {
  // Reconnect if we dropped off the network
  if (WiFi.status() != WL_CONNECTED) {
    static unsigned long lastTry = 0;
    if (millis() - lastTry > 5000) {
      lastTry = millis();
      connectWiFi();
    }
    delay(100);
    return;
  }

  // Detect the moment motion starts
  bool motion = digitalRead(PIR_PIN) == HIGH;
  if (motion && !lastMotion) {
    Serial.println("Motion detected");
    pendingOn = true;
  }
  lastMotion = motion;

  // Keep trying until the light acknowledges
  if (pendingOn) {
    if (sendLightOn()) {
      pendingOn = false;
    } else {
      delay(500);
    }
  }

  delay(50);
}
