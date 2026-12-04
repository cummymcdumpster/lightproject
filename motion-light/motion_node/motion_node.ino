// MOTION SENSOR NODE (D1 Mini #2)
// Joins the "LightNet" WiFi network created by the light node and tells
// it to turn on whenever something moves in front of the sensor.
// No router involved.
//
// Sensor: HC-SR04 ultrasonic distance sensor (the one in the parts
// inventory). It doesn't detect motion directly - it measures distance.
// At power-up the sketch measures the normal distance to whatever is in
// front of it (a wall, the far side of the step). When something comes
// closer than that by DETECT_MARGIN_CM, it counts as "motion".
// Keep the path clear for the first couple of seconds after power-up.
//
// WIRING (see motion-light/README.md):
//   HC-SR04 Vcc  -> 5V
//   HC-SR04 Gnd  -> G
//   HC-SR04 Trig -> D6
//   HC-SR04 Echo -> 1k resistor -> D5, and D5 -> 2k resistor -> G
//   The Echo pin puts out 5 V. The resistors drop it to about 3.3 V,
//   which is what the D1 Mini's pins can safely take. Don't skip them.

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// ---- Must match the light node ----
const char* WIFI_SSID = "LightNet";
const char* WIFI_PASS = "lightnet1234";
const char* LIGHT_URL_ON = "http://192.168.4.1/on";

// ---- HC-SR04 ultrasonic sensor ----
#define TRIG_PIN D6   // GPIO12
#define ECHO_PIN D5   // GPIO14, through the 1k/2k divider. Avoid D3/D4/D8, they affect boot.

// ---- Tuning ----
#define MAX_RANGE_CM      300  // ignore anything further than this
#define DETECT_MARGIN_CM  20   // how much closer than normal counts as motion
#define HITS_NEEDED       2    // readings in a row needed, filters out glitches
#define READ_EVERY_MS     100  // HC-SR04 needs at least ~60 ms between pings

long baselineCm = MAX_RANGE_CM;  // normal distance, measured at power-up
int hits = 0;
bool lastMotion = false;
bool pendingOn = false;           // true until the light has confirmed "on"

// One distance reading in cm. Returns -1 if nothing echoed back in range.
long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);          // 10 us pulse starts a measurement
  digitalWrite(TRIG_PIN, LOW);

  // Wait for the echo, but give up after the time a MAX_RANGE_CM echo takes
  unsigned long us = pulseIn(ECHO_PIN, HIGH, (unsigned long)MAX_RANGE_CM * 58UL + 2000UL);
  if (us == 0) return -1;
  return us / 58;                 // microseconds -> cm
}

// Measure the empty scene a few times and take the middle value
void calibrate() {
  long r[5];
  for (int i = 0; i < 5; i++) {
    long d = readDistanceCm();
    r[i] = (d < 0) ? MAX_RANGE_CM : d;
    delay(READ_EVERY_MS);
  }
  // simple sort to find the median
  for (int i = 0; i < 5; i++)
    for (int j = i + 1; j < 5; j++)
      if (r[j] < r[i]) { long t = r[i]; r[i] = r[j]; r[j] = t; }
  baselineCm = r[2];

  Serial.print("Normal distance: ");
  Serial.print(baselineCm);
  Serial.println(" cm");
  if (baselineCm <= DETECT_MARGIN_CM) {
    Serial.println("WARNING: something is very close to the sensor. Clear the path and press reset.");
  }
}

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
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  delay(500);   // let the sensor settle
  calibrate();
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

  // Take a reading
  long d = readDistanceCm();
  bool closer = (d > 0) && (d < baselineCm - DETECT_MARGIN_CM);
  hits = closer ? hits + 1 : 0;
  bool motion = hits >= HITS_NEEDED;

  // Detect the moment motion starts
  if (motion && !lastMotion) {
    Serial.print("Motion detected at ");
    Serial.print(d);
    Serial.println(" cm");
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

  delay(READ_EVERY_MS);
}
