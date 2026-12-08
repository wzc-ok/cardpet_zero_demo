# CardPet Zero

[English](README.md) | [简体中文](README.zh-CN.md)

适用于 CardputerZero 的离线电子宠物应用。通过键盘照顾小狗、小猫或 Hugo，管理每只宠物的饱腹、精力和心情，并在下次打开时恢复存档。版本：**0.3.0**。

## 画面预览

![Hugo 桌面预览](assets/images/screenshots/hugo-v030-idle.png)

| 小狗呼叫动作（v0.2.1） | 小猫 | 宠物选择 |
| --- | --- | --- |
| ![小狗呼叫动作桌面预览（v0.2.1）](assets/images/screenshots/v021-dog-call.png) | ![小猫桌面预览](assets/images/screenshots/cat.png) | ![宠物选择桌面预览](assets/images/screenshots/hugo-choose-review.png) |

以上为随项目提供的桌面预览，不是设备实拍。[Hugo 动作总览](assets/images/screenshots/hugo-v030-all-actions.png)。

## 功能

- 三种宠物，各含七种动作，每种动作六帧动画。
- 喂食、玩耍、睡觉、独立宠物存档，以及最多计算 24 小时的离线变化。
- 宠物音效，以及在兼容硬件上可开启的动作、拍手互动。
- 320 × 170 的 LVGL 界面，Hugo 使用更宽的展示区域。
- 桌面模拟及面向 CardputerZero ARM64 Linux 的 `.deb` 打包。

## 操作

| 按键 | 功能 |
| --- | --- |
| `F` / `P` / `S` | 喂食 / 玩耍 / 睡觉或唤醒 |
| `M` | 用上下方向键选择宠物，再按 `Enter` 确认 |
| `H` | 打开帮助 |
| 帮助页中的 `V` / `I` / `C` | 切换音效 / 动作互动 / 拍手互动 |
| `Esc` | 返回主页；已在主页时退出应用 |

拍手检测默认关闭，只在内存中分析麦克风音量，不保存录音。没有检测到对应设备时，依赖该硬件的开关不可用。

## 开始使用

这是 **CardputerZero** 的 Linux 应用，不是 ESP32 Cardputer 系列固件。源码包包含运行所需图片、字体和音频，不包含构建输出或预编译安装包。

克隆源码并进入项目目录：

```powershell
git clone https://github.com/wzc-ok/cardpet_zero_demo.git
cd cardpet_zero_demo
```

Windows 桌面预览需要 CMake 3.31+、Ninja、Git、Visual Studio C++ Build Tools 和 vcpkg。将 `VCPKG_ROOT` 设置为 vcpkg 安装目录，使用已初始化 x64 MSVC 工具的终端，在项目根目录执行：

```powershell
cmake --preset win32-msvc
cmake --build --preset win32-msvc-dbg
.\build\msvc\Debug\cardpet_zero.exe
```

首次构建需要下载依赖。完整 Windows/Linux 环境要求、WSL 交叉编译和设备安装见[构建与安装](docs/zh-CN/installation.md)。

## 文档

- [构建与安装](docs/zh-CN/installation.md)
- [操作、硬件与存档](docs/zh-CN/usage.md)
- [图像和音频工具](docs/zh-CN/assets.md)
- [问题排查](docs/zh-CN/troubleshooting.md)
- [第三方说明](THIRD_PARTY_NOTICES.zh-CN.md)

应用基于 [CardputerZero 模板](https://github.com/CardputerZero/template)，保留现有 [MIT 许可证](LICENSE)及源码版权声明。字体和图标另有许可说明；Hugo 图片与 OpenELAB 品牌素材没有单独的素材许可声明，独立复用前请联系项目所有者。
