#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="${1:-$ROOT/dist}"
mkdir -p "$OUT"
: "${CC:=cc}"
: "${PKG_CONFIG:=pkg-config}"
if ! "$PKG_CONFIG" --exists sdl2; then
  echo "ERROR: SDL2 development package (sdl2.pc) not found." >&2
  exit 1
fi
echo "Compiler: $($CC --version | head -n 1)"
echo "Target: $($CC -dumpmachine)"
echo "SDL2: $($PKG_CONFIG --modversion sdl2)"
"$CC" -std=c11 -O2 -Wall -Wextra -Wpedantic "$ROOT/diagnostics/sdl2-probe.c" \
  -o "$OUT/m8emu-brick-sdl2-probe" $("$PKG_CONFIG" --cflags --libs sdl2)
file "$OUT/m8emu-brick-sdl2-probe"
echo "Built: $OUT/m8emu-brick-sdl2-probe"
