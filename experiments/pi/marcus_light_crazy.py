# MARCUS LIGHT CRAZY (Raspberry Pi)
# A fast "party mode" light show for an 8-LED NeoPixel strip.
#
# What it does:
#   - Over and over: clears the strip, lights 2 to 5 random LEDs in random
#     colours, then waits a random 0.03-0.12 seconds. The result is a
#     fast, flickery disco effect.
#   - Runs at 40% brightness.
#   - Press Ctrl+C to stop. It turns all the LEDs off before exiting.
#
# Hardware: NeoPixel data wire on GPIO18 (physical pin 12).
# Needs:    pip install adafruit-circuitpython-neopixel
# Run with: sudo python3 marcus_light_crazy.py   (NeoPixels need sudo on a Pi)

import time
import random
import board
import neopixel

PIXEL_PIN = board.D18
NUM_PIXELS = 8
BRIGHTNESS = 0.4

pixels = neopixel.NeoPixel(
    PIXEL_PIN,
    NUM_PIXELS,
    brightness=BRIGHTNESS,
    auto_write=False,
    pixel_order=neopixel.GRB
)

def random_color():
    # More dramatic colour variation
    return (
        random.randint(0, 255),
        random.randint(0, 255),
        random.randint(0, 255)
    )

try:
    while True:
        pixels.fill((0, 0, 0))

        # Light between 2 and 5 LEDs at once
        count = random.randint(2, 5)

        for _ in range(count):
            idx = random.randint(0, NUM_PIXELS - 1)
            pixels[idx] = random_color()

        pixels.show()

        # Very fast blinking
        time.sleep(random.uniform(0.03, 0.12))

except KeyboardInterrupt:
    pixels.fill((0, 0, 0))
    pixels.show()
