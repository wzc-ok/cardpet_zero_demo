# Build and install

[Project home](../../README.md) | [简体中文](../zh-CN/installation.md)

## Prerequisites and build paths

Use CMake **3.31 or newer**, a C++17 compiler, Ninja, and Git. Run project commands from the source root. Dependencies are specified in `CMakeLists.txt`, `CMakePresets.json`, `vcpkg.json`, and `vcpkg-configuration.json`. LVGL is fetched at v9.5.0. Desktop and embedded builds resolve some libraries differently; the vcpkg overrides do not describe every platform's dependency resolution.

Keep Windows, WSL, and device build directories separate. This guide uses `build/msvc`, `build/linux-x86-64`, and `build/cp0-cross-wsl`. Do not reuse a CMake cache across operating systems.

## Windows desktop — PowerShell

Install Visual Studio C++ Build Tools with an x64 toolchain, CMake 3.31+, Ninja, Git, and vcpkg. Set the `VCPKG_ROOT` environment variable to the real vcpkg directory. Open a Developer PowerShell initialized for x64 MSVC so `cl` is available. The `win32-msvc` preset uses vcpkg's toolchain and resolves the supplied manifest.

```powershell
cmake --preset win32-msvc
cmake --build --preset win32-msvc-dbg
.\build\msvc\Debug\cardpet_zero.exe
```

The assets remain in the source directory and are found through the configured source asset root. Keep that directory available when running the desktop binary.

## Linux x86-64 desktop — Bash

On Ubuntu, install the development libraries:

```bash
sudo apt update
sudo apt install build-essential git ninja-build pkg-config libsdl2-dev libpng-dev libjpeg-dev libfreetype6-dev zlib1g-dev libfmt-dev
```

Install CMake 3.31+ separately if the distribution's package is older, and check `cmake --version` before configuring:

```bash
cmake --preset linux-x86-64
cmake --build --preset linux-x86-64-dbg
./build/linux-x86-64/Debug/cardpet_zero
```

A desktop session is needed for the SDL window. On Linux, audio tries `paplay` and falls back to `aplay`; install the appropriate audio utility and select a working output device. Desktop previews do not validate the device's microphone, IMU, or physical keyboard.

## ARM64 package — WSL Ubuntu or Linux build host

Enter the project directory from the Linux terminal. A Windows path such as `C:\...` is not a Linux working-directory path; use its actual WSL location or clone the source inside WSL. Install the host tools:

```bash
sudo apt update
sudo apt install git ninja-build crossbuild-essential-arm64 dpkg-dev
cmake --version
```

The reported CMake version must be at least 3.31. The toolchain uses the BSP/sysroot release `v0.0.4` configured in `cmake/toolchains/cp0-aarch64-linux-gnu.cmake` and can download missing dependencies. Keep its toolchain and BSP version settings together.

Replace the maintainer example below with your actual package maintainer identity. This overrides the template placeholder without editing source files:

```bash
cmake --preset cp0-cross -B build/cp0-cross-wsl -DAPP_MAINTAINER="Your Name <you@example.com>"
cmake --build build/cp0-cross-wsl --config Release --parallel 2
cpack --config build/cp0-cross-wsl/CPackConfig.cmake -G DEB -C Release -B dist
dpkg-deb -f dist/cardpet-zero_0.3.0_m5stack1_arm64.deb Package Version Architecture Maintainer
dpkg-deb -c dist/cardpet-zero_0.3.0_m5stack1_arm64.deb
```

Check the package name, version, `arm64` architecture, maintainer, executable, fonts, audio, icons, and pet images before installing. The current version produces `cardpet-zero_0.3.0_m5stack1_arm64.deb`. Desktop builds do not produce an installable ARM64 application.

Use the explicit commands above for packaging. The optional `deploy.sh` retains the template glob `dist/TemplateApp_*_arm64.deb`; to use that helper, override `PACKAGE_GLOB` with `dist/cardpet-zero_*_arm64.deb` and set the intended `REMOTE_USER` and `REMOTE_HOST`. It rebuilds and copies over SSH; it does not install the package. It also uses its own workflow preset/build directory.

## Device installation — ADB

Follow the [official ADB connection guide](https://docs.m5stack.com/en/compute/cardputerzero/adb) for your device: enable ADB, use the device's Slave USB mode and designated device-side USB connection. Install ADB Platform-Tools on the host and make `adb` available on its PATH.

Exit CardPet before installing an update. Back up an existing save using the actual application user's data path described in [Usage](usage.md). From Windows PowerShell, with the built package present:

```powershell
adb devices
adb push .\dist\cardpet-zero_0.3.0_m5stack1_arm64.deb /tmp/
adb shell
```

`adb devices` must show the device with status `device`. After `adb shell`, execute the following **on the Zero**, with package-install privileges (use `sudo` if required):

```sh
cd /tmp
apt install --no-install-recommends ./cardpet-zero_0.3.0_m5stack1_arm64.deb
dpkg-query -W cardpet-zero
```

Return to the launcher and open `cardpet-zero`. Verify the selected pet, controls, sound, optional hardware interactions, saved state, and exit/reopen behavior. The package does not enable a background service by default.

The supplied `app-builder.json` describes the build. Publishing the source on GitHub or installing a local `.deb` is separate from submitting an application to the device's store.

## State and persistence smoke check — Bash

With a C++17-capable `g++`, the existing test can run independently of LVGL and device hardware:

```bash
mkdir -p build/checks
g++ -std=c++17 -Isrc/pet tests/pet_state_smoke.cpp src/pet/pet_state.cpp src/pet/pet_store.cpp -o build/checks/pet_state_smoke
./build/checks/pet_state_smoke
```

It verifies pet state and save compatibility, using a temporary test save. It does not validate rendering, audio, sensors, or packaging.
