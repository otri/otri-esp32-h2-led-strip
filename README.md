# ESP32-H2 LED Strip

## Motivation
I wanted a handy-dandy LED light strip I could stick to the bottom of my monitor and operate via the new standard IOT Matter over Threads protocol.

## Mission
Build a ESP32-H2 firmware for driving an 80-pixel WS2812 LED strip on GPIO 8 and exposing an RGB-controllable light over Thread as `OTri-LED1`.

Add to HomeKit by simply scanning the QR code, fully support the bluetooth discovery and attachment procedure without needing WiFi.  Driven by pairing directly to an Apple TV (3rd Gen) which communicates over Thread protocol.

## TLDR
Here it is.
![Desk Set Up](images/desk-setup.jpg)

Taped to the back of my screen.
![Back of Monitor](images/back-of-monitor.jpg)

## Goals
- Drive a WS2812 LED strip (80 LEDs)
- Advertise the device on Thread as `OTri-LED1`
- Expose an RGB controllable light interface via Matter-over-Thread

## Hardware
- ESP32-H2 module (Aliexpress)  https://ja.aliexpress.com/item/1005009516678084.html

![ESP32-H2 SuperMini Dev Board](images/esp32-h2-super-mini.jpg)

- WS2812 LED strip (80 LEDs)  https://ja.aliexpress.com/item/1005007498214829.html

![WS2812B COB LED Strip DC5V](images/ws2812b-cob-led-strip-dc5v.jpg)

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

2) Export the environment to shell:
```bash
source export.sh
```

3) Configure the project with:
```bash
idf.py set-target esp32h2
```

Notes:
- `install.sh` creates and manages an ESP-IDF Python venv under `esp-idf/tools/python_env`.
- If you prefer a different ESP-IDF version, change the `-b` tag above.

## Matter (ESP-Matter) Notes
ESP-Matter uses its own repo, but we need to pin the specific ESP-IDF version that is compatible.  That's why we cloned with the tag `v5.4.1` above, as of this writing this is what our ESP-Matter repo needs. For Thread + Matter, we will base this project on the official ESP-Matter tree and the recommended ESP-IDF release.

Check latest here: https://github.com/espressif/esp-matter?#supported-esp-idf-and-connectedhomeip-versions

## ESP-Matter Setup (macOS)
1) Clone ESP-Matter (official) and sync submodules (shallow + shallow submodules):
```bash
git clone --depth 1 --recurse-submodules --shallow-submodules https://github.com/espressif/esp-matter.git
```

Notes:
- ESP-Matter and ESP-IDF versions must match the ESP-Matter release guidance.
- We will transplant the LED strip driver into the ESP-Matter light example and bind it to the Matter color/brightness callbacks.
- If you prefer a different ESP-IDF version, change the `-b` tag above.

## Project Plan
See `build-plan.md` for the detailed build plan and best practices.

## Partition Table
This project uses a custom partition table (`partitions.csv`) to give the Matter app more space. If you change features or hit size limits, adjust the `factory` and `storage` sizes in `partitions.csv` and rebuild.
