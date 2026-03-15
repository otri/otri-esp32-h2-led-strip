# ESP32-H2 LED Strip
By [Aaron Hilton](https://aaronhilton.com)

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

### ESP32-H2 module (Aliexpress)
> https://aliexpress.com/item/1005009516678084.html

![ESP32-H2 SuperMini Dev Board](images/esp32-h2-super-mini.jpg)

### WS2812 LED strip (80 LED 0.5m length - Aliexpress)
> https://aliexpress.com/item/1005007498214829.html

![WS2812B COB LED Strip DC5V](images/ws2812b-cob-led-strip-dc5v.jpg)

### 3 Pin Male / Female Connector (Aliexpress)
> https://aliexpress.com/item/1005007349974108.html

![3Pin Connector](images/3pin-wire-connector.jpg)

## Development Notes (macOS)
- Install ESP-IDF via `idf_tools.py` and source the export script
- Configure for esp32h2 : `idf.py set-target esp32h2`
- Use `./monitor.sh` to open the serial monitor after setting up the environment
- The onboard button only toggles the light; long-press factory reset is intentionally disabled

## ESP-IDF Install
1) Clone ESP-IDF `v5.4.1` (shallow) and install tools:
```bash
git clone -b v5.4.1 --depth 1 --filter=blob:none --recurse-submodules --shallow-submodules https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh
cd ..
```

Notes:
- `install.sh` creates and manages an ESP-IDF Python venv under `esp-idf/tools/python_env`.
- If you prefer a different ESP-IDF version, change the `-b` tag above.

## Matter (ESP-Matter) Install

ESP-Matter uses its own repo, but we need to pin the specific ESP-IDF version that is compatible.  That's why we cloned with the tag `v5.4.1` above. As of this writing this is what our ESP-Matter repo needs. For Thread + Matter, we will base this project on the official ESP-Matter tree and the recommended ESP-IDF release.

### Check the latest here:
> https://github.com/espressif/esp-matter?#supported-esp-idf-and-connectedhomeip-versions

1) Clone ESP-Matter (official) and sync submodules (shallow + shallow submodules):
```bash
git clone --depth 1 --recurse-submodules --shallow-submodules https://github.com/espressif/esp-matter.git
cd esp-matter
./install.sh
cd ..
```

Notes:
- ESP-Matter and ESP-IDF versions must match the ESP-Matter release guidance.


# Build
1) Set up the environment in your shell:
```bash
source setup_env.sh
```

If you previously configured this project for a different ESP target or board HAL, clear the build directory before reconfiguring:
```bash
rm -rf build
```

2) Configure the project with:
```bash
idf.py set-target esp32h2
```

3) Build, Flash, and Monitor
```bash
idf.py flash monitor
```

4) Monitor only
```bash
./monitor.sh
```

## Notes

### CMakeLists.txt Changes
If you need to modify the CMakeLists.txt, then you'll need to delete the build folder, reconfigure the target, then build and flash again.

```bash
rm -rf build
idf.py set-target esp32h2
idf.py flash monitor
```

Regular source code changes only needs this:
```bash
idf.py flash monitor
```

If the firmware is already flashed and you only want serial logs:
```bash
./monitor.sh
```

### Partition Table
This project uses a custom partition table (`partitions.csv`) to give the Matter app more space. If you change features or hit size limits, adjust the `factory` and `storage` sizes in `partitions.csv` and rebuild.
