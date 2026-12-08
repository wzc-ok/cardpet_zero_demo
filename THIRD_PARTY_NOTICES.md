# Third-party notices

[Project home](README.md) | [简体中文](THIRD_PARTY_NOTICES.zh-CN.md)

## Application template

The project records its origin as the CardputerZero template at commit `477fa6d`. The existing root [MIT license](LICENSE) and source SPDX/copyright notices are preserved. The template repository is [CardputerZero/Template](https://github.com/CardputerZero/template).

## Fonts and icons

The bundled font binaries are unchanged. Their notices are in [assets/fonts/LICENSE.txt](assets/fonts/LICENSE.txt). Kenney Input Prompts are identified there as CC0; the template-supplied `kenny_keyboard_extra.ttf` has no separate embedded license declaration, so its exact provenance should be verified before independently redistributing it as a font product.

The Phosphor font identifies itself as version 2.1 and declares MIT in its name metadata. The complete [Phosphor license](assets/fonts/LICENSE.phosphor.txt) was retrieved from the [license URL embedded in the font](https://raw.githubusercontent.com/phosphor-icons/homepage/master/LICENSE), preserving the 2020 Phosphor Icons copyright. The combined font notice also includes those full terms.

## External software and artwork

LVGL, SDL2, fmt, FreeType, libpng, libjpeg, zlib, the BSP/toolchain, and optional Pillow retain their own license terms. Dependencies are resolved by CMake/vcpkg; local download caches and compiler binaries are not bundled. Check resolved dependency notices when distributing compiled packages.

The existing software license does not provide a separate provenance record for Hugo images or OpenELAB branding. Contact the project owner before reusing those assets independently. Windows Arial and device Noto fonts are host/system resources and are not included here.
