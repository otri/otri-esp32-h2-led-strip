# Build Plan: ESP32-H2 LED Strip

## Project Summary
- Target: ESP32-H2 module
- LED strip: WS2812 (80 LEDs)
- Data pin: GPIO 8
- Thread name: `OTri-LED1`

## Requirements
- Program the ESP32-H2 to drive a WS2812 LED strip on GPIO 8.
- Configure the device to be discoverable on Thread as `OTri-LED1`.

## Hardware Notes
- Provide stable 5V power for the LED strip (80 LEDs can draw significant current).
- Ensure proper ground reference between the ESP32-H2 and the LED strip.
- Consider a level shifter if the strip requires 5V logic.

## Firmware Plan
- Use the ESP-IDF framework for ESP32-H2.
- Use the RMT peripheral or a proven WS2812 driver library compatible with ESP-IDF.
- Configure Matter-over-Thread networking and set the device name to `OTri-LED1`.
- Expose an RGB controllable light (Matter Lighting + Color Control clusters).

## Implementation Outline
1) Create an ESP-IDF project scaffold and set target to `esp32h2`.
2) Add an RMT-based WS2812 driver (timing, reset latch, and buffer format).
3) Define LED strip configuration (GPIO 8, 80 LEDs) and basic init/clear.
4) Implement a simple test pattern (solid color, chase, and brightness test).
5) Bring in ESP-Matter and enable Matter-over-Thread in the build.
6) Implement a Matter Light device with Color Control cluster.
7) Bind Matter color/brightness updates to the LED strip driver.
8) Commission the device and verify control from Apple Home/Matter controller.

## ESP-Matter Integration Notes
- ESP-Matter requires its own repo and submodules; clone into `esp-matter/`.
- Follow the ESP-Matter release notes to pin the matching ESP-IDF version (currently `v5.4.1`).
- Expect a large clone due to submodules and third-party dependencies.

## Best Practices for Flashing ESP32-H2
- Use ESP-IDF tools (`idf.py`) for build and flashing.
- Use a reliable USB cable and stable power during flashing.
- Keep bootloader and partition table aligned with ESP-IDF defaults unless needed.
- For repeatable builds, pin ESP-IDF version and document it.
- Prefer `idf.py flash monitor` for immediate log visibility after flashing.
- Verify the correct serial port before flashing.

## macOS Development Notes
- Install ESP-IDF via the official `idf_tools.py` workflow for macOS.
- Prefer a dedicated Python virtual environment for ESP-IDF tooling.
- Install USB-to-UART drivers if your adapter requires them (e.g., CP210x/CH34x).
- Use `idf.py set-target esp32h2` once per project.
- Keep `IDF_PATH` and `PATH` set by sourcing the ESP-IDF export script in your shell.

## Open Questions
- Do you want a specific SDK/version of ESP-IDF?
- Do you have a preferred LED driver library?
- Should the device expose any commissioning or control interface over Thread?
