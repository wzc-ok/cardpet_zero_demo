# 第三方说明

[项目首页](README.zh-CN.md) | [English](THIRD_PARTY_NOTICES.md)

## 应用模板

项目记录的模板来源为 CardputerZero，取用提交 `477fa6d`。现有根目录 [MIT 许可证](LICENSE)及源码中的 SPDX、版权声明均保留。模板仓库为 [CardputerZero/Template](https://github.com/CardputerZero/template)。

## 字体与图标

随附字体二进制未修改，声明见 [assets/fonts/LICENSE.txt](assets/fonts/LICENSE.txt)。其中 Kenney Input Prompts 标明为 CC0；模板随附的 `kenny_keyboard_extra.ttf` 没有单独内嵌许可声明，如需作为独立字体产品再分发，应先核实其准确来源。

Phosphor 字体元数据标明版本 2.1 和 MIT。完整 [Phosphor 许可证](assets/fonts/LICENSE.phosphor.txt)取自[字体内嵌许可地址](https://raw.githubusercontent.com/phosphor-icons/homepage/master/LICENSE)，保留 2020 年 Phosphor Icons 版权声明；合并字体说明中也包含完整条款。

## 外部软件与素材

LVGL、SDL2、fmt、FreeType、libpng、libjpeg、zlib、BSP/工具链和可选 Pillow 遵循各自条款。依赖通过 CMake/vcpkg 获取，不打包本机下载缓存或编译器。分发编译后的软件包时，应核对所含实际依赖的声明。

现有软件许可证没有为 Hugo 图片或 OpenELAB 品牌素材提供单独的来源记录，独立复用前请联系项目所有者。Windows Arial 和设备 Noto 字体属于主机或系统资源，未随项目提供。
