# Motion light

Two D1 Minis talk to each other over their own Wi-Fi network. No router is needed.

```
[PIR sensor] → [motion_node] --Wi-Fi "LightNet"--> [light_node] → [NeoPixel strip]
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
- Joins `LightNet` and calls `http://192.168.4.1/on` when motion starts.
- Keeps retrying until the light node confirms.

| Part | D1 Mini pin |
| --- | --- |
| PIR sensor (e.g. HC-SR501) OUT | D5 (GPIO14) |
| PIR VCC / GND | 5V / G |

Avoid D3, D4 and D8 for the sensor because they affect booting.

## Uploading

1. Open `light_node/light_node.ino` in the Arduino IDE and upload it to board #1.
2. Open `motion_node/motion_node.ino` and upload it to board #2.
3. Power both up and watch the Serial Monitor at 115200 baud.

## Known gaps

- Nothing sends `/off` yet, so the light stays on after it's triggered. An auto-off timer is a good first branch to try.
