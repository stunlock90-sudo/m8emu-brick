#!/bin/sh
# Read-only TrimUI/Linux environment probe. Writes one report beside this script.
# It does not launch M8EMU, change settings, or modify system files.

set -u

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" 2>/dev/null && pwd)
STAMP=$(date '+%Y%m%d-%H%M%S' 2>/dev/null || echo unknown-time)
REPORT="$SCRIPT_DIR/brick-diagnostics-$STAMP.txt"

{
    echo "m8emu-brick device diagnostics"
    echo "timestamp=$STAMP"
    echo "script_dir=$SCRIPT_DIR"
    echo

    echo "=== OS release ==="
    if [ -r /etc/os-release ]; then cat /etc/os-release; else echo "/etc/os-release unavailable"; fi
    echo

    echo "=== Kernel / architecture ==="
    uname -a 2>&1
    echo "machine=$(uname -m 2>/dev/null || echo unknown)"
    echo

    echo "=== libc ==="
    if command -v getconf >/dev/null 2>&1; then getconf GNU_LIBC_VERSION 2>&1; else echo "getconf unavailable"; fi
    if command -v ldd >/dev/null 2>&1; then ldd --version 2>&1 | head -n 2; else echo "ldd unavailable"; fi
    echo

    echo "=== Device model ==="
    for f in /proc/device-tree/model /sys/firmware/devicetree/base/model; do
        if [ -r "$f" ]; then tr -d '\000' < "$f"; echo; break; fi
    done
    if [ -r /proc/cpuinfo ]; then
        grep -E '^(Hardware|Revision|Model|CPU architecture|Processor)[[:space:]]*:' /proc/cpuinfo 2>/dev/null | head -n 12
    fi
    echo

    echo "=== Display devices ==="
    for p in /dev/fb* /dev/dri/* /dev/graphics/*; do
        [ -e "$p" ] && ls -l "$p" 2>&1
    done
    echo

    echo "=== Input devices ==="
    if [ -r /proc/bus/input/devices ]; then cat /proc/bus/input/devices; else echo "/proc/bus/input/devices unavailable"; fi
    echo

    echo "=== Audio devices ==="
    if [ -r /proc/asound/cards ]; then cat /proc/asound/cards; else echo "/proc/asound/cards unavailable"; fi
    if [ -d /dev/snd ]; then ls -l /dev/snd 2>&1; else echo "/dev/snd unavailable"; fi
    echo

    echo "=== SDL libraries visible in common locations ==="
    for d in /usr/lib /usr/lib64 /usr/lib/aarch64-linux-gnu /lib /lib/aarch64-linux-gnu /opt/lib; do
        [ -d "$d" ] || continue
        for f in "$d"/libSDL2-2.0.so* "$d"/libSDL3.so*; do
            [ -e "$f" ] && ls -l "$f" 2>&1
        done
    done
    echo

    echo "=== Relevant environment ==="
    env | grep -E '^(SDL|XDG|LD_LIBRARY_PATH|LD_PRELOAD|PORTMASTER|CFW_NAME|DEVICE|HOME)=' | sort
    echo

    echo "=== Storage mounts ==="
    if command -v mount >/dev/null 2>&1; then mount 2>&1; fi
    echo

    echo "=== Available inspection commands ==="
    for c in readelf ldd getconf strace; do
        if command -v "$c" >/dev/null 2>&1; then
            echo "$c=$(command -v "$c")"
        else
            echo "$c=unavailable"
        fi
    done
} > "$REPORT" 2>&1

STATUS=$?
echo "Diagnostic report: $REPORT"
echo "Write status: $STATUS"
exit "$STATUS"
