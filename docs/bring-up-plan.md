# TrimUI Brick bring-up plan

## Known starting point

The prior KNULLI/PortMaster package is diagnostic evidence, not a stable base to ship. It launched the UI and accepted some navigation, then the entire handheld locked up. No log file survived.

The prior launcher selected `SDL_VIDEODRIVER=mali`, relied on KNULLI's system SDL2, used PortMaster controls/cleanup when available, and wrote logs beside the app. Those details describe that package only; they are not assumptions about MustardOS.

A user-provided diagnostic report has now measured the target as MustardOS 2606.0 (ANDROMEDA), ARM64, kernel 4.9.191, glibc 2.44, with SDL2 libraries, framebuffer/DRM nodes, ALSA, and a muOS input device. See [mustardos-target-diagnostics.md](mustardos-target-diagnostics.md).

The measured glibc 2.44 is newer than the previous package's maximum requirement of GLIBC 2.38. Therefore, glibc version is not the leading compatibility concern on this MustardOS image. The SDL/video backend and device-driver behavior remain unverified.

The macOS source archive contains a different SDL3 host and references Git submodules. The archive does not contain initialized submodule working trees. Before building from it, pin and retrieve the exact dependency revisions and inspect their build/licensing requirements.

## Stage 0 — source and target inventory

- [x] Record firmware distribution/version, kernel, architecture, libc, and visible graphics/audio/input interfaces for the current MustardOS installation.
- [ ] Record exact retail hardware revision (the diagnostic only reports device-tree model `sun50iw10`).
- [x] Inventory the previous package's executable and shared-library dependencies.
- [ ] Confirm source/dependency licenses and pin every dependency revision.
- [ ] Determine the supported SDL video backend and runtime version on MustardOS.
- [ ] Keep firmware binaries out of Git.

**Exit condition:** a reproducible target description and a source tree with all required dependencies identified.

## Stage 1 — safe host diagnostic executable

- [ ] Build a minimal ARM64 SDL2 diagnostic host for the measured MustardOS runtime, or deliberately provide and validate another SDL version.
- [ ] Report SDL compile-time/runtime versions and selected video backend.
- [ ] Test video initialization/window creation/destruction and clean exit without starting M8 firmware execution.
- [ ] Enumerate SDL input devices and report names/types; do not assume a button map.
- [ ] Initialize and close audio; report actual device and format.
- [ ] Write logs to persistent SD-card storage and support a clean timeout/exit.
- [ ] Only after the diagnostic host passes, integrate the M8 host/runtime.
- [ ] Prefer reference emulation; disable experimental native/AOT acceleration initially.

**Exit condition:** the host starts, reports diagnostics, and exits repeatedly without freezing or leaving the frontend unusable.

## Stage 2 — isolate host subsystems

Test each subsystem independently, then in combination:

1. Display: initialize, render a static frame, resize/scale, exit.
2. Input: enumerate devices; verify every button and release event; test hotplug/focus loss.
3. Audio: open the device, report the actual format/rate/buffer, play a short test tone, stop cleanly.
4. Storage: enumerate paths and perform a temporary write/read/atomic replace on the SD card.
5. Firmware: validate and load the official firmware, then reset to the expected initial screen.

**Exit condition:** each subsystem passes repeated tests with diagnostics retained on the SD card.

## Stage 3 — controlled emulation

- [ ] Start with a simple known project.
- [ ] Verify navigation and button mapping.
- [ ] Verify note-on/note-off, stop, and silence.
- [ ] Save, exit, relaunch, and reopen.
- [ ] Increase workload gradually while monitoring temperature, memory, audio underruns, and input responsiveness.

**Exit condition:** sustained playback and storage tests pass on the actual Brick without lockups.

## Regression record

Every hardware test should record:

- Device and hardware revision
- OS/firmware version
- Build commit and compiler/toolchain
- SDL/backend and linked library versions
- Test workload and duration
- Whether the frontend returned normally
- Log path and any kernel/system diagnostics

A clean short test is not proof of long-session stability. A full-device lockup must be treated as a failed test even if the application appeared to work beforehand.
