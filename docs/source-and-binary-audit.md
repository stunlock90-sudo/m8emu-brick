# Source and binary audit (2026-12-25)

This document records observations from the two ZIP archives supplied for this project. It is not a claim that the TrimUI Brick's installed runtime has been measured.

## Source archive: `m8emu-macos-main.zip`

- Archive SHA-256: `62cd0a1dc3eb699149d603b67a1ccea82ed11e8dd81b1f760b4962603f7c83cb`
- Upstream: https://github.com/yukij3/m8emu-macos
- The upstream README explicitly says the project is discontinued, that development stopped after contacting Dirtywave, and that there are no builds or releases.
- The archive contains `.gitmodules` entries for:
  - `third_party/M8HeadlessFirmware` → https://github.com/Dirtywave/M8HeadlessFirmware.git
  - `third_party/unicorn` → https://github.com/karimkfoure/unicorn.git (branch `m8/2.1.4`)
  - `third_party/m8c` → https://github.com/laamaa/m8c.git
- Those submodule working trees are not present in the ZIP. A source build cannot be reproduced from this archive alone.
- The archive does not contain a root `LICENSE` file. Do not assume the upstream code is licensed for redistribution; establish permission/license status before importing its source into this standalone repository.
- The SDL host is built against SDL3 (`SDL3::SDL3`). The previous KNULLI package is an SDL2 build; its binaries are not interchangeable with this source tree.
- The `handheld-arm64` CMake preset enables PGO and device-fast options. It is not an appropriate first diagnostic configuration to copy unchanged.

## Previous KNULLI package: `m8emu-knulli-brick-portmaster.zip`

- Archive SHA-256: `33c5e99710421583de469f2633aeb248241c98ac11f0c38debecb43c19ae6e67`
- The executable is a dynamically linked AArch64 ELF and links to `libSDL2-2.0.so.0`.
- The launcher sets `SDL_VIDEODRIVER=mali`, invokes PortMaster control setup when available, optionally starts `gptokeyb`, then launches fullscreen/integer-scale mode. It writes launcher/application output into the package directory.
- The binary's GNU libc symbol-version requirements reach GLIBC 2.38. `libm8rt.so` also requires GLIBC 2.38; `libunicorn.so.2` requires up to GLIBC 2.34. The remaining three packaged libraries only show GLIBC 2.17 requirements.
- Exact observed maximum symbol versions:

| File | Highest GLIBC symbol version |
| --- | --- |
| `m8emu` | `GLIBC_2.38` |
| `libm8rt.so` | `GLIBC_2.38` |
| `libunicorn.so.2` | `GLIBC_2.34` |
| `libm8aot.so` | `GLIBC_2.17` |
| `libm8native-regions.so` | `GLIBC_2.17` |
| `libm8native-step.so` | `GLIBC_2.17` |

This is a concrete compatibility risk if the device's libc is older than those requirements. It does **not** prove that libc caused the reported full-device freeze: an ordinary loader/libc mismatch normally prevents startup or produces a loader error, whereas the prior build reached the UI before the device locked up.

## What is still unknown

- The actual OS/firmware and glibc version installed on the user's Brick at the time of testing.
- The exact hardware revision and kernel/driver versions.
- Whether the freeze was in application code, SDL/video, audio, input, a kernel driver, or another system component.
- Whether the package's native/AOT libraries were selected at runtime during the failed session.
- A surviving log or kernel trace from the failed session.

## Immediate next steps

1. Capture the Brick's OS build, kernel, libc, architecture, and SDL/runtime environment before choosing a target sysroot.
2. Confirm source licensing and pin exact source/submodule commits before importing upstream code.
3. Build a minimal, reference-engine diagnostic app with optional native/AOT acceleration disabled.
4. Persist logs outside the app process on the SD card, and test display/input/audio/storage separately.
5. Only then add the emulator runtime and validate firmware loading.

## Hashes of supplied package binaries

| File | SHA-256 |
| --- | --- |
| `m8emu` | `42abf290741efd40e578057025025c91a78dc3b1a76d7338978347b7f4f0fd84` |
| `libm8aot.so` | `6906078e91aa4cf2ab79e7653d5c653c4ebbd1b55b1f08a0ca4f89674dc56306` |
| `libm8native-regions.so` | `7fa674e635720b0855d070c79d526d3a95067365c7e9353f5cf16fd523e5a8d6` |
| `libm8native-step.so` | `ca01c28863b6b3947424a7a81ad8f88497cec10e5ac2a0a4a8eaa8c8e8a1cce2` |
| `libm8rt.so` | `2e88fe6d649e5685b256e4a3ce52db41c203bbcff66bf79edc9121bcfd632fca` |
| `libunicorn.so.2` | `a2bd595917581243019de566804419dabab8bfdcb1326e04330aacec14d34433` |
