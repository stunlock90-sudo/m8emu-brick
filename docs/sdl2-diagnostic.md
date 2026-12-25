# SDL2 diagnostic build and hardware test

## Purpose

This is a small ARM64 executable that probes SDL2 on the measured MustardOS target. It does **not** load M8 firmware, initialize the M8 runtime, or play audio. It is a diagnostic gate before any emulator integration.

## Build

The GitHub Actions workflow at `.github/workflows/sdl2-diagnostic-arm64.yml` builds on an Ubuntu 22.04 ARM64 runner and installs the distribution SDL2 development package. Ubuntu 22.04's glibc baseline is older than the measured MustardOS glibc 2.44. The executable links dynamically to SDL2; it does not bundle SDL2.

Run the workflow manually from the repository's Actions tab (workflow dispatch), or push a change under `diagnostics/`. On success, download the `m8emu-brick-sdl2-test-arm64` artifact. The workflow prints the ELF architecture, linked libraries, and highest referenced GLIBC symbol version. A successful build is not proof that the target has every linked library or that its SDL backend works.

For a compatible local Linux build environment with SDL2 development headers:

```sh
diagnostics/build.sh
```

## Hardware test order

Extract the artifact and copy the `m8emu-brick-sdl2-test` directory to the SD card. Open a shell in that directory and run only one command at a time:

1. `./run-on-brick.sh input`
2. `./run-on-brick.sh audio`
3. `./run-on-brick.sh video`

Start with input because it only initializes SDL's joystick subsystem and enumerates devices. Audio opens and immediately closes the default playback device without unpausing it or playing a tone. Video creates and displays a small 320x240 SDL window for 1.5 seconds, then destroys it.

Each invocation writes a timestamped log beside the executable. Preserve the log and report whether the device returned normally to MustardOS. If any test freezes the device, do not run the remaining tests until the failure is reviewed.

## Safety and limits

- The program has a 15-second process alarm and exits immediately if it exceeds that time.
- A process alarm is not a hardware watchdog. It cannot recover a kernel lockup, a driver stuck in uninterruptible sleep, or a device-wide failure.
- Tests are intentionally separate. Do not use `all` for the first hardware run.
- The probe reports SDL's compiled and runtime versions and available drivers. It does not force `mali`, `kmsdrm`, `fbcon`, or any other backend; the first run should reveal what SDL selects under the normal MustardOS launcher environment.
- Input enumeration does not establish button mappings.
- Opening and closing an audio device does not establish audible output quality or long-session stability.
- A passing test on one MustardOS build does not establish compatibility with stock OS, KNULLI, or other firmware versions.
- This package is a diagnostic only, not an M8EMU build.

## Expected report

Each log includes the SDL headers/runtime versions, mode, selected SDL driver, discovered devices, operation results, and final PASS/FAIL line. The shell launcher appends the process exit status.
