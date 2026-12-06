// Backpack siren - SIREN NODE
// D1 mini + passive buzzer at 5V, switched by a 2N2222A transistor.
// Listens for the sensor node over ESP-NOW (no router) and plays a
// rising-and-falling police siren when told to.
//
// Wiring (see README):
//   5V           -> buzzer +
//   buzzer -     -> 2N2222A collector (C)
//   2N2222A emitter (E) -> G
//   D6 -> 1 kOhm -> 2N2222A base (B)
//   1N4007 across the buzzer, grey band to 5V
//
// Board: LOLIN(WEMOS) D1 R2 & mini. Serial Monitor: 115200.

#include <ESP8266WiFi.h>
#include <espnow.h>

// ---- Settings you can tune ----
const uint8_t  BUZZER_PIN     = D6;
const uint32_t SIREN_MS       = 5000;  // how long the siren plays
const uint16_t LOW_HZ         = 650;   // bottom of the siren sweep
const uint16_t HIGH_HZ        = 1500;  // top of the siren sweep
const uint32_t SWEEP_MS       = 1200;  // one full up-and-down sweep
const uint8_t  WIFI_CHANNEL   = 1;     // must match the sensor node
// --------------------------------

const uint8_t MAGIC = 0xB5;
enum : uint8_t { MSG_HELLO = 1, MSG_SIREN = 2 };
struct Message {
  uint8_t  magic;
  uint8_t  type;
  uint16_t count;
};

volatile bool sirenRequested = false;
volatile bool helloReceived  = false;
volatile uint16_t lastCount  = 0;

bool     sirenOn    = false;
uint32_t sirenStart = 0;
uint32_t lastToneUpdate = 0;

// Runs inside the Wi-Fi code: only set flags here, do the work in loop()
void onReceive(uint8_t *mac, uint8_t *data, uint8_t len) {
  if (len != sizeof(Message)) return;
  Message msg;
  memcpy(&msg, data, sizeof(msg));
  if (msg.magic != MAGIC) return;
  if (msg.type == MSG_SIREN) {
    lastCount = msg.count;
    sirenRequested = true;
  } else if (msg.type == MSG_HELLO) {
    helloReceived = true;
  }
}

void buzzerOff() {
  noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);   // transistor off, no current through the buzzer
}

void chirp() {
  tone(BUZZER_PIN, 2000, 80);
  delay(150);
  tone(BUZZER_PIN, 2600, 80);
  delay(150);
  buzzerOff();
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("Backpack siren - siren node");

  pinMode(BUZZER_PIN, OUTPUT);
  buzzerOff();
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(WIFI_CHANNEL);

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW failed to start. Restarting...");
    delay(2000);
    ESP.restart();
  }
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(onReceive);

  Serial.print("Listening. My MAC: ");
  Serial.println(WiFi.macAddress());
  chirp();   // one chirp at power-up = siren board is alive
}

void loop() {
  uint32_t now = millis();

  if (helloReceived) {
    helloReceived = false;
    Serial.println("Hello from sensor node - link OK");
    chirp();
  }

  if (sirenRequested) {
    sirenRequested = false;
    if (!sirenOn) {
      Serial.print("SIREN! (sensor counted ");
      Serial.print(lastCount);
      Serial.println(")");
      sirenOn = true;
      sirenStart = now;
      digitalWrite(LED_BUILTIN, LOW);
    }
  }

  if (sirenOn) {
    if (now - sirenStart >= SIREN_MS) {
      sirenOn = false;
      buzzerOff();
      digitalWrite(LED_BUILTIN, HIGH);
      Serial.println("Siren off");
    } else if (now - lastToneUpdate >= 10) {
      lastToneUpdate = now;
      // Triangle sweep: up for half the sweep, down for the other half
      uint32_t phase = (now - sirenStart) % SWEEP_MS;
      uint32_t half = SWEEP_MS / 2;
      uint32_t pos = (phase < half) ? phase : (SWEEP_MS - phase);
      uint16_t freq = LOW_HZ + (uint32_t)(HIGH_HZ - LOW_HZ) * pos / half;
      tone(BUZZER_PIN, freq);
    }
  }
}
