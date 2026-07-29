#!/usr/bin/env bash

set -Eeuo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

JLINK_EXE="${JLINK_EXE:-}"
SWD_SPEED="${SWD_SPEED:-1000}"
FIRMWARE="$PROJECT_DIR/build/tb_s5d5_blink.hex"
COMMAND_FILE=""

cleanup() {
    if [[ -n "$COMMAND_FILE" && -f "$COMMAND_FILE" ]]; then
        rm -f "$COMMAND_FILE"
    fi
}
trap cleanup EXIT INT TERM

if [[ "${1:-}" != "--no-build" ]]; then
    "$PROJECT_DIR/build.sh"
fi

[[ -f "$FIRMWARE" ]] || {
    printf 'Firmware not found: %s\n' "$FIRMWARE" >&2
    exit 1
}

if [[ -z "$JLINK_EXE" ]]; then
    if command -v JLinkExe >/dev/null 2>&1; then
        JLINK_EXE="$(command -v JLinkExe)"
    else
        JLINK_EXE="$(find /Applications/SEGGER -maxdepth 3 -type f -name JLinkExe \
            2>/dev/null | sort -r | head -n 1 || true)"
    fi
fi

[[ -n "$JLINK_EXE" && -x "$JLINK_EXE" ]] || {
    printf '%s\n' \
        'JLinkExe was not found. Install the SEGGER J-Link Software Pack.' >&2
    exit 1
}

COMMAND_FILE="$(mktemp "${TMPDIR:-/tmp}/tb_s5d5_flash.XXXXXX")"
{
    printf 'r\n'
    printf 'h\n'
    printf 'erase\n'
    printf 'loadfile %s\n' "$FIRMWARE"
    printf 'r\n'
    printf 'g\n'
    printf 'exit\n'
} > "$COMMAND_FILE"

printf 'Flashing %s to the TB-S5D5...\n' "$FIRMWARE"
"$JLINK_EXE" \
    -Device R7FS5D57C3A01CFB \
    -If SWD \
    -Speed "$SWD_SPEED" \
    -AutoConnect 1 \
    -ExitOnError 1 \
    -CommandFile "$COMMAND_FILE"
