# 问题排查

[项目首页](../../README.zh-CN.md) | [English](../en/troubleshooting.md)

| 现象 | 检查方法 |
| --- | --- |
| CMake 拒绝预设或 workflow | 检查 `cmake --version`，项目要求 3.31+；使用命令对应的终端环境。 |
| CMake 报源码路径不一致 | Windows/WSL 使用不同构建目录，不复用另一系统的缓存。 |
| Windows 找不到 `cl` 或 vcpkg | 使用 x64 Developer PowerShell，并设置实际安装目录 `VCPKG_ROOT`。 |
| 下载依赖失败 | 检查上游 Git 仓库及 BSP 发布地址的访问情况，已有缓存构建成功不代表新电脑可正常下载。 |
| Linux 缺少 SDL、图像或字体库 | 按构建指南安装开发包；设备交叉编译要从 BSP 解析目标库，而非主机库。 |
| 部署脚本找不到安装包 | 默认匹配 TemplateApp，覆盖 `PACKAGE_GLOB`，或使用安装指南中的明确打包、复制命令。 |
| ADB 空列表、offline 或 unauthorized | 根据设备官方指南检查开发者设置、USB 模式、数据线和接口。 |
| 安装更新后仍显示旧程序 | 退出旧 CardPet 进程，从启动器重新打开，并用 `dpkg-query -W cardpet-zero` 检查安装版本。 |
| 缺少宠物图片或字体 | 保留完整运行素材，检查安装后的 `/usr/share/cardpet_zero/` 或桌面源码素材目录。 |
| 按键似乎无效 | 检查当前页面、帮助页开关、玩耍所需精力，以及设备是否产生预期键码。 |
| 音效或传感器没有响应 | 分别检查硬件检测、帮助开关、音频输出和权限；播放动画不能证明声音或传感器正常。 |
| Hugo 重新生成时缺少字体 | 工具要求 Windows Arial Bold 和 Pillow，使用文档指定环境，或直接保留随附运行 PNG。 |

分别确认桌面预览和设备表现。已有截图是展示资料，不代表新构建安装包经过验证。存档路径和备份注意事项见[使用指南](usage.md)。
