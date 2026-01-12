#!/bin/sh

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)

export IDF_PATH="$SCRIPT_DIR/esp-idf"
export ESP_MATTER_PATH="$SCRIPT_DIR/esp-matter"
