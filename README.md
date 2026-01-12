# ESP32-H2 LED Strip

ESP32-H2 firmware for driving an 80-pixel WS2812 LED strip on GPIO 8 and exposing an RGB-controllable light over Thread as `OTri-LED1`.

## Goals
- Drive a WS2812 LED strip (80 LEDs) using RMT
- Advertise the device on Thread as `OTri-LED1`
- Expose an RGB controllable light interface via Matter-over-Thread

## Hardware
- ESP32-H2 module
- WS2812 LED strip (80 LEDs)
- Data pin: GPIO 8

## Development Notes (macOS)
- Install ESP-IDF via `idf_tools.py` and source the export script
- Set target once: `idf.py set-target esp32h2`
- Use `idf.py flash monitor` for flashing and logs

## ESP-IDF Setup (macOS)
1) Clone ESP-IDF `v5.4.1` (shallow) and install tools:
```bash
git clone -b v5.4.1 --depth 1 --filter=blob:none --recurse-submodules --shallow-submodules https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh
```
2) Export the environment for each new shell:
```bash
source export.sh
```
3) Use from this project:
```bash
cd /Users/otri/Projects/Experimental/ESP32-H2-LEDStrip
idf.py set-target esp32h2
```

Notes:
- `install.sh` creates and manages an ESP-IDF Python venv under `esp-idf/tools/python_env`.
- If you prefer a different ESP-IDF version, change the `-b` tag above.

## Matter (ESP-Matter) Notes
ESP-Matter uses its own repo and pins a specific ESP-IDF version. For Thread + Matter, we will base this project on the official ESP-Matter tree and the recommended ESP-IDF release.

## ESP-Matter Setup (macOS)
1) Clone ESP-Matter (official) and sync submodules:
```bash
git clone --recursive https://github.com/espressif/esp-matter.git
cd esp-matter
```
Optional lighter clone (shallow + shallow submodules):
```bash
git clone --depth 1 --recurse-submodules --shallow-submodules https://github.com/espressif/esp-matter.git
cd esp-matter
```
2) Use the ESP-IDF version recommended by ESP-Matter:
- ESP-Matter currently pins ESP-IDF `v5.4.1`.
- Install that ESP-IDF version in a separate directory (pin it explicitly).
3) Source the matching ESP-IDF environment:
```bash
source /path/to/esp-idf/export.sh
```
If you keep the SDKs in this repo, you can use:
```bash
source /Users/otri/Projects/Experimental/ESP32-H2-LEDStrip/export.sh
```
4) Build the ESP-Matter light example to verify the toolchain:
```bash
cd examples/light
idf.py set-target esp32h2
idf.py build
```

Notes:
- ESP-Matter and ESP-IDF versions must match the ESP-Matter release guidance.
- We will transplant the LED strip driver into the ESP-Matter light example and bind it to the Matter color/brightness callbacks.
- If you prefer a different ESP-IDF version, change the `-b` tag above.

## Project Plan
See `build-plan.md` for the detailed build plan and best practices.

## Partition Table
This project uses a custom partition table (`partitions.csv`) to give the Matter app more space. If you change features or hit size limits, adjust the `factory` and `storage` sizes in `partitions.csv` and rebuild.
