# m8emu-brick

A standalone TrimUI Brick port of M8EMU.

**Status: bring-up / not yet a working release.** No binary in this repository should be treated as a tested Brick build.

## Goal

Run M8EMU on the TrimUI Brick with reliable display, controls, audio, storage, and firmware handling. The first priority is a diagnostic build that can be stopped cleanly and cannot silently leave the handheld in a bad state.

## Current evidence

- A previous KNULLI/PortMaster package reached the M8EMU interface and allowed firmware selection and page navigation.
- That build then caused a full-device lockup. No usable log survived.
- A full-device lockup is not enough evidence to identify the cause. It could involve the application, graphics/audio driver, kernel, or device resource handling.
- The earlier package used an SDL2 host and system-provided SDL2. The macOS source tree uses an SDL3 desktop host. These host layers must not be mixed casually.

## Development approach

1. Establish a reproducible ARM64 Linux build and record the target OS, libc, compiler, and linked libraries.
2. Start with conservative/reference execution and a minimal diagnostic host; do not enable experimental native acceleration until baseline stability is demonstrated.
3. Validate display, input, audio, storage, and firmware as separate milestones.
4. Add persistent SD-card diagnostics and clean shutdown handling before extended playback tests.
5. Test on the actual TrimUI Brick and record results, including failures.

See [docs/bring-up-plan.md](docs/bring-up-plan.md) for the staged plan.

## Firmware

This repository does not include M8 firmware. Obtain firmware through the appropriate official Dirtywave channel and follow its terms. Do not commit firmware images.

## Build status

Build instructions will be added after the source and dependency revisions are pinned and the Brick toolchain/sysroot is reproducible. A successful cross-compile alone will not count as hardware validation.
