# 操作、硬件与存档

[项目首页](../../README.zh-CN.md) | [English](../en/usage.md)

## 日常照顾

`F` 喂食、`P` 玩耍、`S` 睡觉或唤醒。玩耍消耗精力，需要足够精力才可开始；喂食会唤醒宠物。饱腹、精力和心情限制在 0～100，时间变化按经过的小时计算，长时间离线最多计算 24 小时，没有宠物死亡机制。

`M` 打开选择页，上下方向键移动，`Enter` 确认，`Esc` 返回主页。小狗、小猫和 Hugo 各自保留状态。`H` 打开帮助，已在主页时按 `Esc` 退出。设备方向操作依赖实际键盘映射，桌面方向键对应相同选择流程。

## 可选互动

帮助页通过 `V` 控制音效、`I` 控制动作互动、`C` 控制拍手检测。只有检测到兼容 IMU 或麦克风设备后，对应硬件开关才可用，应按实际设备型号核对传感器能力。

拍手检测默认关闭，仅在内存分析麦克风幅度，不保存录音，并在应用播放音效前后暂时抑制检测以减少自身声音触发。动作和拍手有对应视觉与声音反馈，需要真机验证；桌面键盘预览不模拟传感器。

Linux 音频使用 `paplay`，无法执行时尝试 `aplay`；Windows 使用系统 WAV 播放接口。需要同时检查应用音效开关和操作系统的输出设备。

## 存档

- Linux：若 `$XDG_DATA_HOME` 为绝对路径，使用其下 `cardpet-zero/save.txt`；否则在 HOME 存在时使用 `~/.local/share/cardpet-zero/save.txt`。
- Windows：LOCALAPPDATA 存在时使用 `%LOCALAPPDATA%\cardpet-zero\save.txt`。
- 上述环境路径均不可用时，回退到应用当前工作目录。

0.3.0 写入 `CARDPET5`，可读取 `CARDPET1`～`CARDPET4`。宠物状态和音效、动作、麦克风开关会保留。替换安装版本前备份实际应用用户的存档；ADB root 终端与启动器会话的主目录可能不同。

## 桌面截图

桌面程序提供文档截图选项。完成 MSVC 预设构建后，在 Windows PowerShell 中执行：

```powershell
New-Item -ItemType Directory -Force build/screenshots | Out-Null
.\build\msvc\Debug\cardpet_zero.exe --capture-hugo build/screenshots/hugo.png
.\build\msvc\Debug\cardpet_zero.exe --capture-hugo-choose build/screenshots/pets.png
.\build\msvc\Debug\cardpet_zero.exe --capture-hugo-sleep build/screenshots/sleep.png
```

其他参数包括 `--capture`、`--capture-cat`、`--capture-choose`、`--capture-help`、`--capture-call-dog`、`--capture-call-cat`，以及 `--capture-hugo-` 后接 `idle`、`happy`、`eat`、`play`、`sleep`、`call` 或 `dizzy`。传入输出 PNG 路径，截图服务可能同时生成其他尺寸的配套图。

截图模式预览状态，不更新宠物存档。应将输出放在独立目录，对外展示时标明桌面截图。应用运行依赖 `assets/` 中资源，不依赖这些截图输出。
