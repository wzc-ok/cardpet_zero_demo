# 构建与安装

[项目首页](../../README.zh-CN.md) | [English](../en/installation.md)

## 环境与构建目录

使用 **CMake 3.31 或更新版本**、C++17 编译器、Ninja 和 Git。项目命令均从源码根目录执行。依赖由 `CMakeLists.txt`、`CMakePresets.json`、`vcpkg.json` 和 `vcpkg-configuration.json` 定义，LVGL 下载版本为 v9.5.0。桌面和嵌入式构建对部分库采用不同解析方式，vcpkg overrides 不代表所有平台的依赖解析结果。

Windows、WSL 和设备应使用不同构建目录。本指南使用 `build/msvc`、`build/linux-x86-64` 和 `build/cp0-cross-wsl`，不要跨操作系统复用 CMake 缓存。

## Windows 桌面 — PowerShell

安装带 x64 工具链的 Visual Studio C++ Build Tools、CMake 3.31+、Ninja、Git 和 vcpkg，将环境变量 `VCPKG_ROOT` 指向实际 vcpkg 目录。打开初始化了 x64 MSVC 环境的 Developer PowerShell，确保可以使用 `cl`。`win32-msvc` 预设会使用 vcpkg 工具链解析随附清单。

```powershell
cmake --preset win32-msvc
cmake --build --preset win32-msvc-dbg
.\build\msvc\Debug\cardpet_zero.exe
```

桌面程序通过配置的源码资源根目录查找素材，运行时应保留该源码目录及素材。

## Linux x86-64 桌面 — Bash

Ubuntu 安装开发依赖：

```bash
sudo apt update
sudo apt install build-essential git ninja-build pkg-config libsdl2-dev libpng-dev libjpeg-dev libfreetype6-dev zlib1g-dev libfmt-dev
```

发行版软件源中的 CMake 若低于 3.31，需要另行安装满足要求的版本，配置前检查 `cmake --version`：

```bash
cmake --preset linux-x86-64
cmake --build --preset linux-x86-64-dbg
./build/linux-x86-64/Debug/cardpet_zero
```

SDL 窗口需要桌面会话。Linux 音频优先调用 `paplay`，失败后尝试 `aplay`；需要安装对应工具并选择可用输出设备。桌面预览不能验证设备麦克风、IMU 或物理键盘。

## ARM64 安装包 — WSL Ubuntu 或 Linux 构建主机

在 Linux 终端进入项目目录。`C:\...` 形式的 Windows 路径不是 Linux 工作目录路径，应使用实际 WSL 路径或在 WSL 内克隆源码。安装主机工具：

```bash
sudo apt update
sudo apt install git ninja-build crossbuild-essential-arm64 dpkg-dev
cmake --version
```

CMake 报告版本必须至少为 3.31。工具链使用 `cmake/toolchains/cp0-aarch64-linux-gnu.cmake` 配置的 `v0.0.4` BSP/sysroot，可下载缺少的依赖；工具链和 BSP 版本设置应配套保留。

将下方维护者示例替换为实际安装包维护者信息，通过参数覆盖模板占位值，无需编辑源码：

```bash
cmake --preset cp0-cross -B build/cp0-cross-wsl -DAPP_MAINTAINER="Your Name <you@example.com>"
cmake --build build/cp0-cross-wsl --config Release --parallel 2
cpack --config build/cp0-cross-wsl/CPackConfig.cmake -G DEB -C Release -B dist
dpkg-deb -f dist/cardpet-zero_0.3.0_m5stack1_arm64.deb Package Version Architecture Maintainer
dpkg-deb -c dist/cardpet-zero_0.3.0_m5stack1_arm64.deb
```

安装前检查包名、版本、`arm64` 架构、维护者、可执行文件、字体、音频、图标和宠物图片。当前版本生成 `cardpet-zero_0.3.0_m5stack1_arm64.deb`。桌面构建不能替代 ARM64 设备程序。

打包优先使用上述明确命令。可选的 `deploy.sh` 仍保留模板匹配规则 `dist/TemplateApp_*_arm64.deb`；使用它时需将 `PACKAGE_GLOB` 覆盖为 `dist/cardpet-zero_*_arm64.deb`，并设置目标 `REMOTE_USER` 和 `REMOTE_HOST`。脚本会重新构建并通过 SSH 复制，不会安装软件包，且使用自身的 workflow 预设和构建目录。

## 设备安装 — ADB

按[官方 ADB 连接指南](https://docs.m5stack.com/en/compute/cardputerzero/adb)为设备开启 ADB，选择 Slave USB 模式并使用规定的设备连接接口。在主机安装 ADB Platform-Tools，将 `adb` 加入 PATH。

更新前退出 CardPet。已有存档应按[使用指南](usage.md)中的实际应用用户数据路径备份。在安装包已存在的 Windows PowerShell 中执行：

```powershell
adb devices
adb push .\dist\cardpet-zero_0.3.0_m5stack1_arm64.deb /tmp/
adb shell
```

`adb devices` 必须显示状态为 `device` 的设备。进入 `adb shell` 后，以下命令在 **Zero 设备终端**执行，需要安装软件包的权限，必要时使用 `sudo`：

```sh
cd /tmp
apt install --no-install-recommends ./cardpet-zero_0.3.0_m5stack1_arm64.deb
dpkg-query -W cardpet-zero
```

返回启动器打开 `cardpet-zero`，检查宠物选择、按键、音效、可选硬件互动、存档以及退出后重开行为。默认安装包不会启用后台服务。

随附的 `app-builder.json` 描述构建信息。GitHub 源码公开、本地安装 `.deb` 与提交设备应用商店是不同阶段。

## 状态与存档检查 — Bash

使用支持 C++17 的 `g++`，可独立于 LVGL 和设备硬件执行现有测试：

```bash
mkdir -p build/checks
g++ -std=c++17 -Isrc/pet tests/pet_state_smoke.cpp src/pet/pet_state.cpp src/pet/pet_store.cpp -o build/checks/pet_state_smoke
./build/checks/pet_state_smoke
```

测试使用临时测试存档，验证宠物状态与存档兼容，不验证渲染、音频、传感器或打包。
