#!/bin/sh

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)

if [ -d /opt/homebrew/bin ]; then
    PATH_WITHOUT_HOMEBREW=$(printf '%s' "$PATH" | awk -v RS=: -v ORS=: '$0 != "/opt/homebrew/bin" { print }' | sed 's/:$//')
    if [ -n "$PATH_WITHOUT_HOMEBREW" ]; then
        export PATH="/opt/homebrew/bin:$PATH_WITHOUT_HOMEBREW"
    else
        export PATH="/opt/homebrew/bin"
    fi
fi

export IDF_PATH="$SCRIPT_DIR/esp-idf"
export ESP_MATTER_PATH="$SCRIPT_DIR/esp-matter"

case "${IDF_TARGET:-esp32h2}" in
    esp32)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32_devkit_c"
        ;;
    esp32c2)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32c2_devkit_m"
        ;;
    esp32c3)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32c3_devkit_m"
        ;;
    esp32c5)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32c5_devkit_c"
        ;;
    esp32c6)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32c6_devkit_c"
        ;;
    esp32c61)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32c61_devkit_c"
        ;;
    esp32h2)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32h2_devkit_c"
        ;;
    esp32s3)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/esp32s3_devkit_c"
        ;;
    esp32p4)
        export ESP_MATTER_DEVICE_PATH="$ESP_MATTER_PATH/device_hal/device/hollow"
        ;;
esac

if [ ! -f "$IDF_PATH/export.sh" ]; then
    echo "Missing ESP-IDF export script at $IDF_PATH/export.sh" >&2
    return 1 2>/dev/null || exit 1
fi

. "$IDF_PATH/export.sh"

if [ ! -f "$ESP_MATTER_PATH/export.sh" ]; then
    echo "Missing ESP-Matter export script at $ESP_MATTER_PATH/export.sh" >&2
    return 1 2>/dev/null || exit 1
fi

. "$ESP_MATTER_PATH/export.sh"
