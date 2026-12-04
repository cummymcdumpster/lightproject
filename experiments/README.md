# Experiments

Scrappy test code for learning. Nothing here needs to be tidy.

| File | Runs on | What it does |
| --- | --- | --- |
| `arduino/random_blink/random_blink.ino` | D1 Mini | Lights one random LED in a random colour every 150 ms. NeoPixel strip on D4. |
| `pi/marcus_light_crazy.py` | Raspberry Pi | Rapidly flashes 2–5 random LEDs in random colours. NeoPixel strip on GPIO18. Press Ctrl+C to stop and turn the LEDs off. |
| `pi/hello_github.py` | Anything with Python | Prints a test message. This was the first push to check GitHub was working. |

The Pi scripts need `adafruit-circuitpython-neopixel` and usually have to run with `sudo`.
