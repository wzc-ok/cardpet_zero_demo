# Artwork and audio tools

[Project home](../../README.md) | [简体中文](../zh-CN/assets.md)

## Runtime resources

The application loads resources from the configured asset root, source `assets/` directory, or installed `/usr/share/cardpet_zero/` directory. The package installs audio, fonts, pet images, simulator artwork, and application icons. Screenshots and `previews` are excluded from runtime packaging by the existing CMake rules.

Each of dog, cat, and Hugo has seven actions (`idle`, `happy`, `eat`, `play`, `sleep`, `call`, `dizzy`) with frames `00` through `05`: **126 animation PNGs** in total, plus three avatars and Hugo's `choose.png`. Retain the complete set. Audio files and the bundled fonts also remain part of the source distribution.

## Source artwork is not all disposable preview material

`assets/images/previews/hugo/` holds the original poses, badge inputs, and seven `*-openelab.png` poses used to generate Hugo's runtime images. The folder name is historical; these are active tool inputs. Keep the paths while using the supplied tools.

`tools/generate_hugo_sprites.py` imports `sprite_for` from `render_hugo_action_previews.py`. It also uses the Windows Arial Bold font for sleep markings. The retained `layouts/02-hugo-wide-stage.png` is a base image for composite layout previews. It is not needed by the application at runtime.

## Tool environment — Windows

For predictable image processing, use the supplied Pillow pin in `requirements-assets.txt`. Python 3.12 is used in these setup commands:

```powershell
py -3.12 -m venv .venv-assets
.\.venv-assets\Scripts\python.exe -m pip install -r requirements-assets.txt
```

Hugo's font-dependent tools expect `C:/Windows/Fonts/arialbd.ttf`. The two PowerShell tools use Windows `System.Drawing`. Their source is retained as supplied; running the complete art pipeline on a different operating system requires adapting those assumptions. Do not redistribute the Windows font with this project.

## Generate runtime assets

The supplied runtime assets can be used directly for builds. Regeneration is an optional authoring step and overwrites generated PNGs, icons, or WAVs. Preserve hand-edited outputs before running:

```powershell
.\.venv-assets\Scripts\python.exe tools/generate_sprites.py
.\.venv-assets\Scripts\python.exe tools/generate_audio.py
.\.venv-assets\Scripts\python.exe tools/generate_hugo_sprites.py
.\.venv-assets\Scripts\python.exe tools/generate_hugo_audio.py
```

The first two scripts generate the dog/cat sprites, app icons, and general sounds. The other two generate Hugo's seven six-frame animations, selection art, and two bark sounds. Audio generators use Python's standard library.

If editing the original badge-free poses or badge reference, rebuild badge composites and layout previews before generating runtime Hugo sprites:

```powershell
powershell -NoProfile -File tools/compose_hugo_badge.ps1
.\.venv-assets\Scripts\python.exe tools/compose_hugo_new_badges.py
powershell -NoProfile -File tools/render_hugo_layout_previews.ps1
.\.venv-assets\Scripts\python.exe tools/render_hugo_action_previews.py
```

Then run `generate_hugo_sprites.py` again. The layout tools can recreate alternative-layout images and review GIFs; these generated review outputs are not required for normal builds. The cleaned source package retains only the base layout input and selected desktop screenshots.

## Fonts and attribution

The runtime font files are retained unchanged. [Font notices](../../assets/fonts/LICENSE.txt) include Kenney attribution and the complete Phosphor MIT terms, retrieved from the license URL embedded in `Phosphor-Fill.ttf`. Device builds also try system Noto CJK fonts and fall back to LVGL fonts when unavailable; those system fonts are not bundled here.

See [third-party notices](../../THIRD_PARTY_NOTICES.md) for licensing scope. Desktop screenshots and composite review images should be labeled appropriately when shared.
