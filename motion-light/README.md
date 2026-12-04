# Motion light

Two D1 Minis talk to each other over their own Wi-Fi network. No router is needed.

```
[HC-SR04 sensor] → [motion_node] --Wi-Fi "LightNet"--> [light_node] → [NeoPixel strip]
```

## Boards

### `light_node/`: D1 Mini #1
- Creates the Wi-Fi network `LightNet` and sits at `192.168.4.1`.
- Listens for `/on` and `/off` and switches the LED strip.
- Needs the **Adafruit NeoPixel** library.

| Part | D1 Mini pin |
| --- | --- |
| NeoPixel data in | D4 (GPIO2) |
| NeoPixel 5V / GND | 5V / G |

8 LEDs at brightness 120 of 255, which keeps the current draw USB-friendly.

### `motion_node/`: D1 Mini #2
- Uses an **HC-SR04 ultrasonic distance sensor** (the one in the parts inventory), not a PIR.
- At power-up it measures the normal distance in front of it. When something comes 20 cm or more closer than that (two readings in a row), it counts as motion. **Keep the path clear for the first couple of seconds after power-up.**
- Joins `LightNet` and calls `http://192.168.4.1/on` when motion starts.
- Keeps retrying until the light node confirms.

| Part | D1 Mini pin |
| --- | --- |
| HC-SR04 Vcc / Gnd | 5V / G |
| HC-SR04 Trig | D6 (GPIO12) |
| HC-SR04 Echo | D5 (GPIO14) **through a voltage divider** |

**Voltage divider on Echo (don't skip it):** the Echo pin puts out 5 V, but the D1 Mini's pins only take 3.3 V.
Echo → 1 kΩ resistor → D5, then D5 → 2 kΩ resistor → G. (2.2 kΩ works fine in place of 2 kΩ.)

Avoid D3, D4 and D8 for the sensor because they affect booting.

Tuning values are at the top of `motion_node.ino`: `DETECT_MARGIN_CM` (how much closer counts as motion) and `MAX_RANGE_CM`.

> Earlier versions of this sketch expected a PIR sensor (HC-SR501) on D5. If you get a PIR later, that version is in the git history.

## Uploading

1. Open `light_node/light_node.ino` in the Arduino IDE and upload it to board #1.
2. Open `motion_node/motion_node.ino` and upload it to board #2.
3. Power both up and watch the Serial Monitor at 115200 baud.

## Known gaps

- Nothing sends `/off` yet, so the light stays on after it's triggered. An auto-off timer is a good first branch to try.
