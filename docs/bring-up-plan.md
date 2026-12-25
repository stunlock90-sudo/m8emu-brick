# TrimUI Brick bring-up plan

## Known starting point

The prior KNULLI/PortMaster package is useful as diagnostic evidence, not as a stable base to ship. It launched the UI and accepted some navigation, then the entire handheld locked up. No log file survived.

The prior launcher selected `SDL_VIDEODRIVER=mali`, relied on KNULLI's system SDL2, used PortMaster controls/cleanup when available, and wrote logs beside the app. These details describe that package only; they are not assumptions about MustardOS or stock firmware.

The macOS source archive contains a different SDL3 host and references Git submodules. The archive does not contain initialized submodule working trees. Before building from it, pin and retrieve the exact dependency revisions and inspect their build/licensing requirements.

## Stage 0 — source and target inventory

- [ ] Record exact TrimUI Brick model/revision and firmware distribution/version.
- [ ] Record the selected OS (MustardOS, stock, or another supported image), kernel, architecture, libc, and available graphics/audio interfaces.
- [ ] Inventory the previous package's executable and shared-library dependencies.
- [ ] Confirm source/dependency licenses and pin every dependency revision.
- [ ] Keep firmware binaries out of Git.

**Exit condition:** a reproducible target description and a source tree with all required dependencies identified.

## Stage 1 — safe diagnostic executable

- [ ] Build an ARM64 Linux executable against a documented sysroot.
- [ ] Prefer reference emulation; disable experimental native/AOT acceleration initially.
- [ ] Use the target OS's supported SDL/backend rather than assuming SDL2 and SDL3 are interchangeable.
- [ ] Log startup, library versions, display initialization, input device discovery, audio device format, firmware path, and shutdown to persistent storage.
- [ ] Install signal/exit handling and ensure the launcher returns to the frontend.
- [ ] Add a diagnostic mode that does not start firmware execution.

**Exit condition:** the app starts, reports diagnostics, and exits repeatedly without freezing or leaving the frontend unusable.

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
