"""Place the already-approved OpenELAB mark on Hugo's new blank badges."""

from pathlib import Path

from PIL import Image


ROOT = Path(__file__).resolve().parent.parent
PREVIEWS = ROOT / "assets/images/previews/hugo"
BADGES = {"eat": (940, 619), "play": (985, 550), "sleep": (1052, 654)}


def main() -> None:
    mark = Image.open(PREVIEWS / "openelab-badge-mark.png").convert("RGBA")
    if mark.size != (37, 44):
        raise ValueError(f"Unexpected badge mark size: {mark.size}")
    for name, top_left in BADGES.items():
        source = Image.open(PREVIEWS / f"{name}.png").convert("RGBA")
        source.alpha_composite(mark, top_left)
        source.save(PREVIEWS / f"{name}-openelab.png")


if __name__ == "__main__":
    main()
