#!/usr/bin/env bash
set -euo pipefail

configuration="${1:-Debug}"
case "$configuration" in
  Debug|debug|DEBUG) preset="debug" ;;
  Release|release|RELEASE) preset="release" ;;
  *) echo "Configuration must be Debug or Release." >&2; exit 2 ;;
esac

project_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$project_dir"

if ! command -v cmake >/dev/null 2>&1; then
  echo "cmake was not found. Install CMake 3.24+ in this shell environment." >&2
  exit 127
fi
if ! command -v ninja >/dev/null 2>&1; then
  echo "ninja was not found. Install Ninja in this shell environment." >&2
  exit 127
fi

configure_args=(--preset "$preset" --fresh)
if [[ -n "${ARM_GCC_ROOT:-}" ]]; then
  configure_args+=("-DARM_GCC_ROOT=${ARM_GCC_ROOT}")
fi

cmake "${configure_args[@]}"
cmake --build --preset "$preset"

printf '%s firmware images:\n' "$configuration"
for extension in elf hex srec; do
  image="build/$preset/output/s5d5_blinky.$extension"
  if [[ -f "$image" ]]; then
    printf '  %s\n' "$image"
  fi
done