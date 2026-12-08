# Controls, hardware, and saved data

[Project home](../../README.md) | [简体中文](../zh-CN/usage.md)

## Daily care

Press `F` to feed, `P` to play, and `S` to sleep or wake. Play consumes energy and requires enough energy to start. Feeding wakes the pet. Fullness, energy, and mood are clamped to 0–100; time-based changes use elapsed hours and cap a long absence at 24 hours. There is no pet-death mechanic.

Press `M` for pet selection, use Up/Down and `Enter`, and press `Esc` to return home. Dog, cat, and Hugo retain separate states. Press `H` for help; `Esc` exits when already on the home screen. Device keyboard navigation depends on its key mapping; desktop arrow keys support the same selection flow.

## Optional interactions

The help page offers `V` for sound, `I` for motion, and `C` for clap detection. Compatible IMU and microphone devices must be detected before those hardware controls become available. Check your device variant rather than assuming every CardputerZero has the same sensors.

Clap detection is disabled by default. It analyzes microphone amplitude in memory, does not save recordings, and temporarily suppresses detection around application sounds to reduce self-triggering. Motion and clap interactions have their own visual and audio feedback. On-device behavior requires real hardware checks; the desktop keyboard preview is not a sensor simulation.

On Linux, sound uses `paplay`, with `aplay` as a fallback. On Windows it uses the system WAV playback API. Check both the application's sound switch and the operating system's selected output.

## Saved data

- Linux: `$XDG_DATA_HOME/cardpet-zero/save.txt` when that environment variable is absolute; otherwise `~/.local/share/cardpet-zero/save.txt` when HOME is available.
- Windows: `%LOCALAPPDATA%\cardpet-zero\save.txt` when LOCALAPPDATA is available.
- If none of these environment paths is available, the application falls back to its working directory.

Version 0.3.0 writes `CARDPET5` saves and can read `CARDPET1` through `CARDPET4`. Pet states and sound/motion/microphone switches are retained. Back up the actual application user's save before replacing an installation. An ADB root shell and a launcher session may have different home directories.

## Desktop capture

The desktop executable supports capture options for documentation. In Windows PowerShell after building the MSVC preset:

```powershell
New-Item -ItemType Directory -Force build/screenshots | Out-Null
.\build\msvc\Debug\cardpet_zero.exe --capture-hugo build/screenshots/hugo.png
.\build\msvc\Debug\cardpet_zero.exe --capture-hugo-choose build/screenshots/pets.png
.\build\msvc\Debug\cardpet_zero.exe --capture-hugo-sleep build/screenshots/sleep.png
```

Other options include `--capture`, `--capture-cat`, `--capture-choose`, `--capture-help`, `--capture-call-dog`, `--capture-call-cat`, and `--capture-hugo-` followed by `idle`, `happy`, `eat`, `play`, `sleep`, `call`, or `dizzy`. Pass an output PNG path. The screenshot service may create a differently sized companion image alongside the native capture.

Capture mode previews states without updating the pet save. Keep captures in a separate output directory, and label them as desktop captures when sharing. The application uses runtime resources under `assets/`; the capture outputs are not required to run it.
