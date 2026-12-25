# MustardOS target diagnostics (2026-12-25)

Source: user-provided `brick-diagnostics-20261225-032725.txt`, collected on the TrimUI Brick running MustardOS.

## Confirmed target environment

| Item | Observed value |
| --- | --- |
| OS | MustardOS 2606.0 (ANDROMEDA), ID `muos`, build `db2a3bd0` |
| Kernel | Linux `4.9.191`, build `#535`, ARM64 |
| Machine | `aarch64` |
| Device-tree model | `sun50iw10` |
| libc | glibc `2.44` (Buildroot) |
| Display interfaces | `/dev/fb0`, DRM `card0`, `controlD64`, `renderD128` |
| SDL libraries found | SDL2 shared libraries in `/usr/lib` and `/usr/lib64` |
| SDL3 | Not found in the common library locations searched by the diagnostic script |
| Input | `muOS-Keys` exposes `event3` and `js0`; additional keyboard/power/audio-jack devices are listed |
| Audio | ALSA card `audiocodec`; playback node `/dev/snd/pcmC0D0p` |
| Storage | SD card data partition mounted at `/mnt/mmc` as exFAT |
| Diagnostic shell tools | `readelf`, `ldd`, `getconf`, and `strace` available |

The diagnostic output identifies the device-tree string `sun50iw10`; it does not independently establish the retail hardware revision or exact SoC marketing name.

## Consequences for the port

1. **The previous package's glibc requirement is satisfied at the symbol-version level.** The previous KNULLI executable and `libm8rt.so` required up to GLIBC 2.38, and `libunicorn.so.2` up to GLIBC 2.34. The measured MustardOS glibc is 2.44. This removes the previously suspected glibc-version mismatch for this specific OS image; it does not establish compatibility of the rest of the package or explain the earlier hard lock.
2. **SDL2 is the immediately available host API.** The diagnostics found SDL2 shared libraries but no SDL3 in the searched common paths. The upstream macOS source tree's SDL3 host therefore cannot be assumed to build or run unchanged on this image. We must inspect the source's host abstraction and either use a compatible SDL2 path, deliberately provide/build SDL3, or isolate the host layer.
3. **Graphics backend remains unverified.** Presence of framebuffer and DRM device nodes does not tell us which SDL video driver is supported, whether hardware acceleration is functional, or which device permissions/environment are required. Do not blindly carry over the old KNULLI launcher's `SDL_VIDEODRIVER=mali` setting.
4. **Input and audio are discoverable but not yet validated through SDL.** The next probe should enumerate SDL devices and report the selected backend/device/format without starting M8 firmware execution.
5. **The kernel is old relative to the libc.** Kernel 4.9.191 is recorded as a compatibility constraint for any graphics/audio APIs or runtime assumptions. The glibc version alone is not a sufficient target specification.

## Next engineering gate

Build a tiny ARM64 SDL2 diagnostic host for this exact MustardOS runtime (or use an already available, verified compatible SDL test binary). It should:
- report SDL compile-time and runtime versions;
- initialize video and print the selected video driver;
- create and destroy a small window/fullscreen surface, then exit;
- enumerate input devices and print names/types;
- initialize and close audio without starting emulation;
- write all output to a persistent file on the SD card;
- support a short timeout / clean exit path.

Run display, input, and audio probes independently before combining them. Do not run the old M8EMU package again as a substitute for these isolated tests.

## Evidence limitations

This report is a snapshot of one MustardOS installation. It does not establish behavior on stock OS, KNULLI, or other MustardOS releases. The diagnostic script searches common library locations; absence of SDL3 in its output is not proof that no SDL3 library exists anywhere on the filesystem. No graphics driver name, display mode, SDL runtime version, audio sample format, or actual button mapping was established by this report.
