# Basic Scales

A digital scale using the Seeed XIAO ESP32-C6 with a 5 kg load cell, 0.96" OLED display, and dual button interface.

For the 3D-printable enclosure, see the [model on Printables](https://www.printables.com/model/1659465-basic-scales).

## Bill of Materials

### Electronics

| Qty | Component |
|---|---|
| 1 | [Seeed XIAO ESP32-C6](https://wiki.seeedstudio.com/xiao_esp32c6_getting_started/) |
| 1 | [Grove Shield for XIAO](https://wiki.seeedstudio.com/Grove-Shield-for-Seeeduino-XIAO-embedded-battery-management-chip/) |
| 1 | [Grove OLED Display 0.96"](https://wiki.seeedstudio.com/Grove-OLED_Display_0.96inch/) |
| 1 | [Grove Dual Button](https://wiki.seeedstudio.com/Grove-Dual-Button/) |
| 1 | Grove 4-pin female jumper cable |
| 1 | 5 kg load cell kit with HX711 ADC (e.g. [Joy-IT](https://www.electrokit.com/lastcell-5kg-med-hx711-lastcellsforstarkare), widely resold) |
| 1 | 3.7 V lithium battery (optional, for portable use via Grove Shield) |

### Hardware

| Qty | Item |
|---|---|
| 15 | M2 threaded inserts |
| 2 | M5 threaded inserts |
| 11 | M2x6 screws |
| 4 | M2x12 screws |
| 2 | M4x16 screws |
| 2 | M5x16 screws |
| 4 | Small cable ties |

### Tools

- Soldering iron (for threaded inserts and load cell wiring)

### Wiring

Connect the Grove modules to the Grove Shield:

| Module | Grove Port | Pins |
|---|---|---|
| OLED Display | I2C | D4 (SDA) / D5 (SCL) |
| HX711 ADC | Digital | D0 (DOUT) / D1 (SCK) |
| Dual Button | Digital | D2 (Left) / D3 (Right) |

Pin assignments are defined in `include/config.h` and can be changed to match your wiring.

## Flashing

### Option 1: Pre-compiled firmware

Download `firmware_merged.bin` from the [Releases](../../releases) page. This is a single file containing the bootloader, partition table, and application.

**Using a web browser (easiest):** Open [ESP Web Flasher](https://esp.huhn.me/), connect the XIAO via USB, select the downloaded file, set flash address to `0x0`, and click flash.

**Using esptool:** Install with `pip install esptool`, then:

```
esptool.py --chip esp32c6 --baud 115200 write_flash 0x0 firmware_merged.bin
```

### Option 2: Build from source

Requires [PlatformIO CLI](https://docs.platformio.org/en/latest/core/installation.html) or the PlatformIO IDE extension for VS Code.

```
pio run                  # build
pio run -t upload        # build and flash
pio device monitor       # serial debug output
```

## Usage

### First Boot - Calibration

The scale requires calibration on first use. The display will guide you through:

1. **"No calibration data found"** - press the left button (START) to begin
2. **"Remove all weight from the scale"** - clear the scale, press left button (OK)
3. **"Place 1 kg weight on the scale"** - place a known 1 kg weight, press left button (OK)
4. **"Complete!"** - calibration is saved to flash and persists across reboots

### Normal Operation

The main screen shows the current weight in large text with the active unit in the top-right corner.

**Left button (TARE):** Zero the scale with the current load. When tared, the button label changes to ZERO and "TARE" appears in the top-left status bar.

**Right button (UNIT):** Cycle through weight units:
- g (grams)
- kg (kilograms)
- oz (ounces)
- lb (pounds)
- tl (tael)
- ct (carat)
- t oz (troy ounces)

The selected unit is saved and restored on reboot.

### Re-calibration

Long-press the right button (3 seconds) during normal operation to re-enter the calibration flow.

### Overweight Warning

If the load exceeds 5 kg, the display shows "OVER!" with a double border. This clears automatically when the weight drops back below 5 kg.

### Display Indicators

- **Stability dot** (bottom-left): appears when the reading has settled
- **TARE** (top-left): shown when tare is active

## Project Structure

```
include/
  config.h      Pin assignments and tuning constants
  display.h     OLED display interface
  scale.h       HX711 scale interface with unit conversion
  buttons.h     Debounced dual button interface
  storage.h     NVS persistence interface
src/
  main.cpp      Application state machine
  display.cpp   U8g2 rendering implementation
  scale.cpp     HX711 driver with smoothing
  buttons.cpp   Button debounce and long-press detection
  storage.cpp   ESP32 Preferences read/write
```

## License

[MIT](LICENSE)
