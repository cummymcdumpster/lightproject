// Backpack siren - SENSOR NODE (goes in the backpack)
// D1 mini + SW-420 vibration sensor.
// Counts how many times the sensor flickers in each 1-second window.
// Walking = a few flickers. Running / jumping = a burst.
// When the count reaches TRIGGER_COUNT it tells the siren node to sound,
// over ESP-NOW (direct board-to-board Wi-Fi, no router).
//
// Wiring:
//   SW-420 VCC -> 3V3
//   SW-420 GND -> G
//   SW-420 DO  -> D5
//
// Board: LOLIN(WEMOS) D1 R2 & mini. Serial Monitor: 115200.

#include <ESP8266WiFi.h>
#include <espnow.h>

// ---- Settings you can tune ----
const uint8_t  SENSOR_PIN      = D5;
const uint16_t TRIGGER_COUNT   = 2;     // flickers per second that count as "too wild". 2 = very sensitive (crawl only). Higher = harder to set off.
const uint32_t WINDOW_MS       = 1000;  // how long each counting window is
const uint32_t COOLDOWN_MS     = 8000;  // after a trigger, wait this long before it can trigger again
const uint32_t ARMING_DELAY_MS = 5000;  // ignore everything for this long after power-up (time to zip up the bag)
const uint8_t  WIFI_CHANNEL    = 1;     // must match the siren node
// --------------------------------

// Message format, shared with the siren node
const uint8_t MAGIC = 0xB5;             // so we ignore any other ESP-NOW traffic
enum : uint8_t { MSG_HELLO = 1, MSG_SIREN = 2 };
struct Message {
  uint8_t  magic;
  uint8_t  type;
  uint16_t count;
};

uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

volatile uint16_t pulses = 0;
volatile uint32_t lastPulseMicros = 0;

uint32_t windowStart = 0;
uint32_t lastTrigger = 0;
bool     everTriggered = false;

void IRAM_ATTR onPulse() {
  uint32_t now = micros();
  if (now - lastPulseMicros > 1000) {   // ignore contact bounce under 1 ms
    pulses++;
    lastPulseMicros = now;
  }
}

void sendMessage(uint8_t type, uint16_t count) {
  Message msg = {MAGIC, type, count};
  esp_now_send(broadcastAddress, (uint8_t *)&msg, sizeof(msg));
}

void onSent(uint8_t *mac, uint8_t status) {
  // Broadcasts always report OK, so nothing useful to do here.
}

void blinkLed(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_BUILTIN, LOW);   // LOW = on for the D1 mini's built-in LED
    delay(80);
    digitalWrite(LED_BUILTIN, HIGH);
    delay(120);
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("Backpack siren - sensor node");

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  pinMode(SENSOR_PIN, INPUT);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(WIFI_CHANNEL);

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW failed to start. Restarting...");
    delay(2000);
    ESP.restart();
  }
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_register_send_cb(onSent);
  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_SLAVE, WIFI_CHANNEL, NULL, 0);

  // Say hello so the siren node chirps: proves the link works.
  sendMessage(MSG_HELLO, 0);
  Serial.println("Sent hello to siren node");

  Serial.print("Arming in ");
  Serial.print(ARMING_DELAY_MS / 1000);
  Serial.println(" s...");
  delay(ARMING_DELAY_MS);

  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN), onPulse, CHANGE);
  blinkLed(2);
  Serial.print("Armed. Trigger at ");
  Serial.print(TRIGGER_COUNT);
  Serial.println(" flickers per second.");
  windowStart = millis();
}

void loop() {
  uint32_t now = millis();
  if (now - windowStart < WINDOW_MS) return;
  windowStart = now;

  noInterrupts();
  uint16_t count = pulses;
  pulses = 0;
  interrupts();

  // Print every window with movement, so you can tune TRIGGER_COUNT
  if (count > 0) {
    Serial.print("Flickers this second: ");
    Serial.println(count);
  }

  bool cooledDown = !everTriggered || (now - lastTrigger >= COOLDOWN_MS);
  if (count >= TRIGGER_COUNT && cooledDown) {
    Serial.print("TOO WILD (");
    Serial.print(count);
    Serial.println(") - sending SIREN");
    // Send twice in case one gets lost
    sendMessage(MSG_SIREN, count);
    delay(20);
    sendMessage(MSG_SIREN, count);
    lastTrigger = now;
    everTriggered = true;
    blinkLed(1);
  }
}
