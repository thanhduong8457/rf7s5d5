#!/usr/bin/env bash

set -Eeuo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

cmake --preset debug
cmake --build --preset debug

printf '\nFirmware generated:\n'
printf '  %s\n' "$PROJECT_DIR/build/adas_mcu_s5d5"
printf '  %s\n' "$PROJECT_DIR/build/adas_mcu_s5d5.hex"
printf '  %s\n' "$PROJECT_DIR/build/adas_mcu_s5d5.bin"
