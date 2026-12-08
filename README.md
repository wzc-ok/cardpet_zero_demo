# CardPet Zero

[English](README.md) | [简体中文](README.zh-CN.md)

An offline virtual-pet application for CardputerZero. Care for a dog, a cat, or Hugo with the keyboard, keep each pet's fullness, energy, and mood, and return to their saved state later. Version: **0.3.0**.

## Preview

![Hugo desktop preview](assets/images/screenshots/hugo-v030-idle.png)

| Dog — call action (v0.2.1) | Cat | Pet selection |
| --- | --- | --- |
| ![Dog call action desktop preview (v0.2.1)](assets/images/screenshots/v021-dog-call.png) | ![Cat desktop preview](assets/images/screenshots/cat.png) | ![Pet selection desktop preview](assets/images/screenshots/hugo-choose-review.png) |

These are included desktop previews, not photographs of the device. [Hugo action overview](assets/images/screenshots/hugo-v030-all-actions.png).

## Features

- Three pets, each with seven actions and six animation frames per action.
- Feeding, playing, sleeping, persistent per-pet state, and offline changes capped at 24 hours.
- Pet sounds and optional motion and clap interactions when compatible hardware is available.
- A 320 × 170 LVGL interface, with a wider presentation area for Hugo.
- Desktop simulation and ARM64 Linux `.deb` packaging for CardputerZero.

## Controls

| Key | Action |
| --- | --- |
| `F` / `P` / `S` | Feed / play / sleep or wake |
| `M` | Choose a pet with Up/Down, then `Enter` |
| `H` | Open help |
| `V` / `I` / `C` in help | Toggle sound / motion / clap interaction |
| `Esc` | Return home; exit when already on the home screen |

Clap detection is off by default. It analyzes microphone levels in memory and does not save recordings. Hardware-dependent controls are unavailable when the relevant device is not detected.

## Getting started

This is a Linux application for **CardputerZero**, not firmware for the ESP32 Cardputer family. The source package includes the runtime artwork, fonts, and sounds; build outputs and prebuilt installers are not included.

Clone the source and enter the project directory:

```powershell
git clone https://github.com/wzc-ok/cardpet_zero_demo.git
cd cardpet_zero_demo
```

For a Windows desktop preview, install CMake 3.31+, Ninja, Git, Visual Studio C++ Build Tools, and vcpkg. Set `VCPKG_ROOT` to your vcpkg installation and use a terminal initialized for the x64 MSVC tools. From the project root:

```powershell
cmake --preset win32-msvc
cmake --build --preset win32-msvc-dbg
.\build\msvc\Debug\cardpet_zero.exe
```

The first build downloads dependencies. See [Build and install](docs/en/installation.md) for complete Windows/Linux prerequisites, WSL cross-compilation, and installation on the device.

## Documentation

- [Build and install](docs/en/installation.md)
- [Controls, hardware, and saved data](docs/en/usage.md)
- [Artwork and audio tools](docs/en/assets.md)
- [Troubleshooting](docs/en/troubleshooting.md)
- [Third-party notices](THIRD_PARTY_NOTICES.md)

The application is based on the [CardputerZero template](https://github.com/CardputerZero/template). Its existing [MIT license](LICENSE) and source copyright notices are retained. Font and icon notices are provided separately. Hugo artwork and OpenELAB branding have no separate asset-license declaration; contact the project owner before reusing those assets independently.
