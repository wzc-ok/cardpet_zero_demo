# 图像和音频工具

[项目首页](../../README.zh-CN.md) | [English](../en/assets.md)

## 运行资源

应用从配置的资源根目录、源码 `assets/` 或安装后的 `/usr/share/cardpet_zero/` 查找素材。安装包包含音频、字体、宠物图像、模拟器外观和应用图标。现有 CMake 规则会将 screenshots 和 previews 排除在运行安装资源之外。

小狗、小猫和 Hugo 各含七种动作（`idle`、`happy`、`eat`、`play`、`sleep`、`call`、`dizzy`），每种动作使用 `00`～`05` 六帧，总计 **126 张动作 PNG**，另有三张头像和 Hugo 的 `choose.png`，应完整保留。音频和字体也属于源码发行内容。

## 预览目录中也有必需源素材

`assets/images/previews/hugo/` 保存原始动作、胸牌输入和生成 Hugo 运行图所需的七张 `*-openelab.png`。目录名沿用历史命名，其中有工具正在使用的输入，使用随附脚本时应保持路径不变。

`tools/generate_hugo_sprites.py` 导入 `render_hugo_action_previews.py` 的 `sprite_for`，并使用 Windows Arial Bold 字体绘制睡眠标记。保留的 `layouts/02-hugo-wide-stage.png` 是合成布局预览的底图，不是应用运行依赖。

## 工具环境 — Windows

使用 `requirements-assets.txt` 固定的 Pillow 版本以保持图像处理一致，下方环境命令使用 Python 3.12：

```powershell
py -3.12 -m venv .venv-assets
.\.venv-assets\Scripts\python.exe -m pip install -r requirements-assets.txt
```

Hugo 的字体相关工具要求 `C:/Windows/Fonts/arialbd.ttf`，两个 PowerShell 工具使用 Windows `System.Drawing`。源码按原样保留，在其他操作系统运行完整素材流程需要适配这些条件。不要将 Windows 字体随项目再分发。

## 生成运行素材

构建可以直接使用随附运行素材，重新生成是可选的素材制作步骤，会覆盖生成的 PNG、图标或 WAV。执行前保存手动编辑结果：

```powershell
.\.venv-assets\Scripts\python.exe tools/generate_sprites.py
.\.venv-assets\Scripts\python.exe tools/generate_audio.py
.\.venv-assets\Scripts\python.exe tools/generate_hugo_sprites.py
.\.venv-assets\Scripts\python.exe tools/generate_hugo_audio.py
```

前两个脚本生成小狗、小猫、应用图标和通用声音，后两个生成 Hugo 的七组六帧动画、选择图和两种叫声。音频工具使用 Python 标准库。

修改原始无胸牌姿态图或胸牌参考图后，应先重建胸牌合成图和布局预览，再生成 Hugo 运行素材：

```powershell
powershell -NoProfile -File tools/compose_hugo_badge.ps1
.\.venv-assets\Scripts\python.exe tools/compose_hugo_new_badges.py
powershell -NoProfile -File tools/render_hugo_layout_previews.ps1
.\.venv-assets\Scripts\python.exe tools/render_hugo_action_previews.py
```

随后再次运行 `generate_hugo_sprites.py`。布局工具可以重新生成其他布局方案图和示意 GIF，这些输出不是正常构建必需内容。整理后的源码包只保留底图输入和精选桌面截图。

## 字体与来源说明

运行字体文件保持原样。[字体说明](../../assets/fonts/LICENSE.txt)保留 Kenney 来源并补全 Phosphor MIT 条款，完整条款取自 `Phosphor-Fill.ttf` 内嵌的许可地址。设备构建还会尝试系统 Noto CJK 字体，不可用时回退至 LVGL 字体；这些系统字体未随包提供。

许可范围见[第三方说明](../../THIRD_PARTY_NOTICES.zh-CN.md)。分享桌面截图和合成预览时，应明确标注其类型。
