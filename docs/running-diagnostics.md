# Running the Brick diagnostics script

The script is read-only apart from creating a text report beside itself. It does not launch the emulator or alter device settings.

1. Download `tools/brick-diagnostics.sh` from this repository.
2. Copy it to a writable folder on the TrimUI Brick SD card.
3. Run it on the Brick with a shell using `sh brick-diagnostics.sh` (the file does not need its executable bit set when invoked this way).
4. It creates `brick-diagnostics-YYYYMMDD-HHMMSS.txt` beside the script.
5. Copy that report back from the SD card and attach it here.

The report includes OS/kernel/libc identification, device model, display/input/audio device nodes, SDL library filenames, selected runtime environment variables, and mounts. Review it before sharing if you prefer not to disclose local paths or mount labels.

If the firmware has no way to run a shell script, do not try to launch it through an unrelated emulator entry. Tell me which firmware and launcher you are using and we can choose a compatible, low-risk way to run the probe.
