#!/bin/sh
# Run one isolated SDL2 probe mode and retain output beside the executable.
set -u
MODE="${1:-}"
case "$MODE" in video|input|audio) ;; *) echo "Usage: $0 video|input|audio" >&2; exit 2 ;; esac
SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" 2>/dev/null && pwd)
BINARY="$SCRIPT_DIR/m8emu-brick-sdl2-probe"
STAMP=$(date '+%Y%m%d-%H%M%S' 2>/dev/null || echo unknown-time)
LOG="$SCRIPT_DIR/sdl2-$MODE-$STAMP.log"
if [ ! -x "$BINARY" ]; then echo "Missing executable: $BINARY" >&2; exit 2; fi
{
  echo "m8emu-brick SDL2 target test"
  echo "timestamp=$STAMP"
  echo "mode=$MODE"
  echo "firmware=not loaded"
  echo "kernel=$(uname -r 2>/dev/null || echo unknown)"
  echo "machine=$(uname -m 2>/dev/null || echo unknown)"
  echo "SDL_VIDEODRIVER=${SDL_VIDEODRIVER-<unset>}"
  echo "SDL_AUDIODRIVER=${SDL_AUDIODRIVER-<unset>}"
  echo
} > "$LOG"
echo "Running $MODE probe. Log: $LOG"
"$BINARY" --mode "$MODE" --log "$LOG"
STATUS=$?
echo "Probe exit status: $STATUS" >> "$LOG"
echo "Finished with status $STATUS. Log: $LOG"
exit "$STATUS"
