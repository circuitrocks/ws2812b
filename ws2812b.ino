/*
 * WS2812B Addressable RGB LED Demo
 * ---------------------------------
 * Lights up a chain of WS2812B LEDs and cycles through a rainbow.
 *
 * Required library (install via Library Manager):
 *   - "Adafruit NeoPixel" by Adafruit
 *
 * Target board: Arduino Uno (or any 5V Arduino)
 * Wiring:
 *   WS2812B GND -> Arduino GND  (also wired to external supply GND)
 *   WS2812B VCC -> external 5V supply ( ~60 mA per LED at full white;
 *                                       USE A SEPARATE SUPPLY for >8 LEDs)
 *   WS2812B DIN -> Arduino D6 through a 470 Ohm series resistor
 *
 * Strongly recommended hardware:
 *   - 470 Ohm resistor in series with the data line (smooths the signal edge)
 *   - 1000 uF capacitor across VCC/GND at the strip (cushions current surges)
 *
 * Without those, the first LED often flickers or shows wrong colors.
 *
 * (c) 2026 Circuitrocks. Released under the MIT License.
 * https://github.com/circuitrocks
 */

#include <Adafruit_NeoPixel.h>

const uint8_t  DATA_PIN  = 6;
const uint16_t NUM_LEDS  = 8;     // adjust to your strip's length
const uint8_t  BRIGHTNESS = 32;   // 0..255. 32 = ~12% — keeps current sane

Adafruit_NeoPixel strip(NUM_LEDS, DATA_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.show();   // start with all LEDs off
}

void loop() {
  // Cycle the hue across the strip. Each loop iteration shifts the rainbow.
  static uint16_t hueOffset = 0;
  for (uint16_t i = 0; i < NUM_LEDS; i++) {
    uint16_t pixelHue = hueOffset + (i * 65536L / NUM_LEDS);
    strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
  }
  strip.show();
  hueOffset += 256;
  delay(20);
}
