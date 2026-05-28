# WS2812B — addressable RGB LED strip

Sample sketch for the **[WS2812B Cascadable RGB LED](https://circuit.rocks/products/cascadable-rgb-led-ws2812)**, sold by [Circuitrocks](https://circuit.rocks/).

This example lights up a chain of WS2812B LEDs and cycles them through a rainbow using the Adafruit NeoPixel library.

## What you need

- 1x WS2812B strip, ring, or matrix (NeoPixel-compatible)
- 1x Arduino Uno (or compatible)
- 1x 470 Ω resistor (data-line series resistor — strongly recommended)
- 1x 1000 µF electrolytic capacitor, 6.3 V or higher (across power, at the strip)
- 1x external 5 V supply if you have more than ~8 LEDs (USB power can't keep up)
- Jumper wires

## Wiring

| WS2812B pin | Connect to                                                |
|-------------|-----------------------------------------------------------|
| GND         | Arduino GND **and** external supply GND                   |
| VCC / +5V   | External 5 V supply (or Arduino 5V for ≤ 8 LEDs)          |
| DIN         | Arduino D6, **through a 470 Ω resistor**                  |

Place the **1000 µF cap across VCC/GND** at the strip, not at the Arduino. It cushions the current surge when all LEDs switch.

> **Current budget:** each WS2812B can pull ~60 mA at full white (R+G+B at full brightness). A 30-LED strip at full white = ~1.8 A. Don't try to power that from USB. A 5 V 2 A wall adapter handles short strips comfortably.

## Required library

Install via the Arduino IDE Library Manager (**Sketch → Include Library → Manage Libraries…**):

- **Adafruit NeoPixel** by Adafruit

## How to use

1. Set `NUM_LEDS` in the sketch to match your strip's length.
2. Open `ws2812b.ino` in the Arduino IDE.
3. Select **Tools → Board → Arduino Uno** and the correct COM port.
4. Click **Upload**.
5. The LEDs cycle through a smooth rainbow.

## Notes

- **Brightness**: the sketch sets brightness to 32 (out of 255) — about 12%. Crank it up only after you've checked your power supply.
- **First LED flickers**: usually means there's no 470 Ω data resistor, or the data wire is too long. Add the resistor and keep the wire from the Arduino to the first LED under ~30 cm.
- **3.3 V boards (ESP32, Pi Pico)**: WS2812B expects 5 V logic on DIN. A 3.3 V GPIO is *usually* enough but borderline; some strips behave erratically. A 74HCT245 or 74HCT125 level shifter on the data line fixes it.

## Datasheet

[WS2812B datasheet & pinout (docs.circuit.rocks)](https://docs.circuit.rocks/displays/ws2812b/)

## Troubleshooting

- **First LED is the wrong color, the rest are fine** — classic missing-data-resistor symptom. Add the 470 Ω resistor in series with DIN.
- **All LEDs are white and flickering** — power supply is browning out. Add the 1000 µF cap, or use a bigger supply.
- **Random LEDs flash random colors** — DIN line is picking up noise. Shorten the data wire, twist GND alongside it, or add the resistor.
- **No LEDs light up** — check that DIN is connected to the *input* end of the strip. Look for an arrow on the PCB. Reversed strips do nothing.

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [circuit.rocks](https://circuit.rocks/) — happy to help our customers get their modules working.
