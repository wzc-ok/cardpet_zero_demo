# Troubleshooting

[Project home](../../README.md) | [简体中文](../zh-CN/troubleshooting.md)

| Symptom | Checks |
| --- | --- |
| CMake rejects a preset or workflow | Check `cmake --version`; this project requires 3.31+. Use the terminal for which the command is written. |
| CMake reports a different source path | Use a separate Windows/WSL build directory; do not reuse the other system's cache. |
| Windows cannot find `cl` or vcpkg | Use an x64 Developer PowerShell and set `VCPKG_ROOT` to the installed tool directory. |
| Dependencies cannot download | Check access to the upstream Git repositories and BSP release. Existing cached builds do not prove a new computer can fetch them. |
| Linux reports missing SDL, image, or font libraries | Install the development packages listed in the build guide. Device cross-builds must resolve target libraries from the BSP rather than host libraries. |
| Deployment helper cannot find a package | Its default glob is for TemplateApp. Override `PACKAGE_GLOB` or use the explicit package/copy commands in the installation guide. |
| ADB is empty, offline, or unauthorized | Check the device's developer settings, USB mode, cable, and selected port according to the official device guide. |
| Installed update still shows the previous application | Exit the old CardPet process and reopen from the launcher; check the installed version with `dpkg-query -W cardpet-zero`. |
| Pet images or fonts are missing | Keep the complete runtime resources; verify installed `/usr/share/cardpet_zero/` or the desktop source asset directory. |
| Keys seem to do nothing | Check the current screen, help-page switches, energy level for play, and whether the device generated the expected key event. |
| Sound or sensors do not respond | Check hardware detection, help switches, audio output routing, and permissions separately. A visual animation is not proof that audio or sensor input works. |
| Regenerating Hugo fails on a missing font | The artwork tools expect Windows Arial Bold and Pillow. Use the documented tool environment or keep the supplied runtime PNGs. |

Confirm behavior separately in the desktop preview and on the device. Existing screenshots are illustration assets; they do not certify a newly built package. For save locations and backup considerations, see [Usage](usage.md).
