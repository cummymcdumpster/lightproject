# lightproject

Light projects built on D1 Mini (ESP8266) boards and a Raspberry Pi, using an 8-LED NeoPixel strip.

## What's in here

| Folder | What it is |
| --- | --- |
| [`motion-light/`](motion-light/) | The main project: a two-board motion-activated light. One D1 Mini watches a PIR sensor, the other drives the LEDs. |
| [`Vibration Police/`](Vibration%20Police/) | Two D1 Minis: a vibration sensor in a backpack sets off a police siren on the other board over ESP-NOW. |
| [`experiments/arduino/`](experiments/arduino/) | Small D1 Mini test sketches. |
| [`experiments/pi/`](experiments/pi/) | Python scripts for the Raspberry Pi. |

## How this repo is organised

- **`main` always holds code that works.** Don't push half-finished changes straight to it.
- **Trying something new?** Make a branch (GitHub Desktop → *Current branch* → *New branch*), for example `add-light-sensor`. If it works, merge it into `main`. If it doesn't, delete the branch.
- **Each Arduino sketch lives in its own folder with the same name**, e.g. `light_node/light_node.ino`. The Arduino IDE needs this to open a sketch.
- **Installed a version on real hardware?** Tag that commit (e.g. `v1.0`) so you can always get back to exactly what's running.
