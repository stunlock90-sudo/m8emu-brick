# m8emu-brick

A standalone TrimUI Brick port of M8EMU.

**Status: bring-up / not yet a working release.** No binary in this repository should be treated as a tested Brick build.

## Goal

Run M8EMU on the TrimUI Brick with reliable display, controls, audio, storage, and firmware handling. The first priority is a diagnostic build that can be stopped cleanly and cannot silently leave the handheld in a bad state.

## Current evidence

- The current target has been measured on MustardOS 2606.0 (ANDROMEDA): ARM64, Linux 4.9.191, glibc 2.44, SDL2 libraries, framebuffer/DRM device nodes, ALSA, and a muOS input device. See [the target diagnostics](docs/mustardos-target-diagnostics.md).
- The previous KNULLI/PortMaster package reached the M8EMU interface and allowed firmware selection and page navigation.
- That build then caused a full-device lockup. No usable log survived.
- The previous package's maximum GLIBC symbol requirement was 2.38, below the measured MustardOS glibc 2.44. This rules out that specific glibc-version mismatch on this image, but does not establish full package compatibility or explain the lockup.
- SDL2 libraries are present on MustardOS. The working SDL video backend and runtime version have not yet been tested.
- The macOS source tree uses an SDL3 desktop host and references Git submodules. The SDL2 and SDL3 host layers must not be mixed casually.

## Development approach

1. Establish a reproducible ARM64 Linux build and record the target OS, libc, compiler, and linked libraries.
2. Build a minimal SDL host diagnostic first; test video, input, and audio separately without running firmware.
3. Start with conservative/reference execution and a minimal diagnostic host; do not enable experimental native acceleration until baseline stability is demonstrated.
4. Validate display, input, audio, storage, and firmware as separate milestones.
5. Add persistent SD-card diagnostics and clean shutdown handling before extended playback tests.
6. Test on the actual TrimUI Brick and record results, including failures.

See [docs/bring-up-plan.md](docs/bring-up-plan.md) for the staged plan.

## Firmware

This repository does not include M8 firmware. Obtain firmware through the appropriate official Dirtywave channel and follow its terms. Do not commit firmware images.

## Build status

Build instructions will be added after the source and dependency revisions are pinned and the Brick toolchain/sysroot is reproducible. A successful cross-compile alone will not count as hardware validation.

## SDL2 diagnostic milestone

The first isolated ARM64 SDL2 probe and its GitHub Actions build workflow are in [diagnostics/](diagnostics/) and [.github/workflows/sdl2-diagnostic-arm64.yml](.github/workflows/sdl2-diagnostic-arm64.yml). See [the build and test instructions](docs/sdl2-diagnostic.md).

The workflow has been added but has **not yet been run**. No ARM64 artifact is claimed until GitHub Actions completes successfully. Hardware testing must begin with the input mode, then audio, then video, one at a time. The probe does not load M8 firmware.
