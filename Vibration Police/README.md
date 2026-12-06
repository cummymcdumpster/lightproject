# Vibration Police

Two D1 minis. The **sensor node** goes in the kids' backpack with an SW-420 vibration sensor. If they run or jump too hard, it tells the **siren node** to play a police siren on a passive buzzer.

The boards talk with **ESP-NOW**: direct board-to-board Wi-Fi, no router or home network needed. Range is roughly 30-80 m outdoors, less through walls and bodies.

## Boards

| Board | Sketch | Parts |
|---|---|---|
| Sensor node (spare D1 mini with headers) | `sensor_node/sensor_node.ino` | SW-420 vibration sensor |
| Siren node (D1 mini #1, NeoPixel removed) | `siren_node/siren_node.ino` | Passive buzzer, 2N2222A, 1 kΩ, 1N4007 |

No extra libraries: `ESP8266WiFi` and `espnow` come with the ESP8266 board package.

## Wiring

**Sensor node**

| From | To |
|---|---|
| SW-420 VCC | 3V3 |
| SW-420 GND | G |
| SW-420 DO | D5 |

**Siren node**

| From | To |
|---|---|
| 5V | Buzzer + |
| Buzzer − | 2N2222A collector (C) |
| 2N2222A emitter (E) | G |
| D6 | 1 kΩ → 2N2222A base (B) |
| 1N4007 | Across the buzzer, grey band to 5V |

2N2222A legs, flat face toward you, legs down: **E, B, C** left to right.

## Upload

1. In the Arduino IDE, board **LOLIN(WEMOS) D1 R2 & mini**.
2. Upload `siren_node.ino` to the siren board. It chirps once at power-up.
3. Upload `sensor_node.ino` to the sensor board.
4. Power the siren board first, then the sensor board. The siren board chirps again when it hears the sensor's hello: the link works.
5. The sensor waits 5 s after power-up (time to zip the bag), then blinks its blue LED twice: armed.

## Tuning

Open Serial Monitor (115200) on the sensor board. Each second with movement prints `Flickers this second: N`.

- Walk with it, then run and jump with it, and note the numbers.
- Set `TRIGGER_COUNT` at the top of `sensor_node.ino` between the walking and running numbers.
- The blue trimmer screw on the SW-420 changes how easily it flickers at all. Turn it so walking gives low numbers.

Other settings: `COOLDOWN_MS` (gap between sirens), `SIREN_MS` (siren length), `LOW_HZ` / `HIGH_HZ` (siren pitch; these buzzers are loudest around 2000 Hz).
