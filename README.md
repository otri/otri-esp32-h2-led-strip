# ESP32-H2 LED Strip

ESP32-H2 firmware for driving an 80-pixel WS2812 LED strip on GPIO 8 and exposing an RGB-controllable light over Thread as `OTri-LED1`.

## Goals
- Drive a WS2812 LED strip (80 LEDs) using RMT
- Advertise the device on Thread as `OTri-LED1`
- Expose an RGB controllable light interface

## Hardware
- ESP32-H2 module
- WS2812 LED strip (80 LEDs)
- Data pin: GPIO 8

## Development Notes (macOS)
- Install ESP-IDF via `idf_tools.py` and source the export script
- Set target once: `idf.py set-target esp32h2`
- Use `idf.py flash monitor` for flashing and logs

## ESP-IDF Setup With Conda (macOS)
1) Create and activate a dedicated environment:
```bash
conda create -n esp-idf python=3.11
conda activate esp-idf
```
2) Clone ESP-IDF and install tools:
```bash
git clone -b v5.2.2 --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh
```
3) Export the environment for each new shell:
```bash
source export.sh
```
4) Use from this project:
```bash
cd /Users/otri/Projects/Experimental/ESP32-H2-LEDStrip
idf.py set-target esp32h2
```

Notes:
- Keep the conda environment activated any time you build or flash.
- `idf_tools.py` is called by `install.sh`, so you can stick to the standard scripts.
- If you prefer a different ESP-IDF version, change the `-b` tag above.

## Project Plan
See `build-plan.md` for the detailed build plan and best practices.
