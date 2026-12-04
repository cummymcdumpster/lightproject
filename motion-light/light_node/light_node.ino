// LIGHT NODE (D1 Mini #1)
// Creates its own WiFi network (no router needed) and waits for the
// motion sensor node to tell it to turn the light on.
//
// What it does:
//   - Starts a WiFi access point called "LightNet" at 192.168.4.1.
//   - Runs a tiny web server with three addresses:
//       /     -> replies with a help message
//       /on   -> turns all 8 NeoPixels white
//       /off  -> turns all the NeoPixels off
//   - Prints "Light ON" / "Light OFF" to the Serial Monitor (115200 baud).
//
// Hardware: 8-LED NeoPixel strip, data wire on D4 (GPIO2).
// Library:  Adafruit NeoPixel.
// Tip: you can test it from a phone by joining LightNet and opening
//      http://192.168.4.1/on in a browser.

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Adafruit_NeoPixel.h>

// ---- WiFi network created by this board ----
const char* AP_SSID = "LightNet";
const char* AP_PASS = "lightnet1234";   // must be at least 8 characters

// ---- NeoPixel strip (same wiring as your blink sketch) ----
#define PIN       2     // D1 Mini pin D4
#define NUM_LEDS  8
#define BRIGHTNESS 120  // 0-255, keeps current draw USB-friendly

Adafruit_NeoPixel strip(NUM_LEDS, PIN, NEO_GRB + NEO_KHZ800);
ESP8266WebServer server(80);

void setLight(bool on) {
  if (on) {
    strip.fill(strip.Color(255, 255, 255));
  } else {
    strip.clear();
  }
  strip.show();
}

void handleOn() {
  setLight(true);
  server.send(200, "text/plain", "light on");
  Serial.println("Light ON");
}

void handleOff() {
  setLight(false);
  server.send(200, "text/plain", "light off");
  Serial.println("Light OFF");
}

void handleRoot() {
  server.send(200, "text/plain", "Light node. Use /on or /off");
}

void setup() {
  Serial.begin(115200);

  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  setLight(false);

  // Start our own access point. Gateway/IP will be 192.168.4.1
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  Serial.println();
  Serial.print("Access point started: ");
  Serial.println(AP_SSID);
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.begin();
}

void loop() {
  server.handleClient();
}
