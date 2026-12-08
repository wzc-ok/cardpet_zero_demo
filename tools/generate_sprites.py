"""Generate the first CardPet Zero pixel-art frames and launcher icons.

The 48x48 source canvas is enlarged with nearest-neighbour sampling to keep
the characters crisp on the CardputerZero's 320x170 display.
"""

from pathlib import Path
from PIL import Image, ImageDraw


ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "assets" / "images" / "pets"
SIZE = 48
SCALE = 2
FRAMES = 6
ACTIONS = ("idle", "happy", "eat", "play", "sleep", "call", "dizzy")

PALETTES = {
    "dog": {
        "main": "#d99b5c", "light": "#f6c982", "shadow": "#a5653b",
        "ear": "#8d563b", "cheek": "#f0a18a", "line": "#44333c",
    },
    "cat": {
        "main": "#9aa8b5", "light": "#c9d4da", "shadow": "#708392",
        "ear": "#df9aa4", "cheek": "#ed9da9", "line": "#35434d",
    },
}


def finish_sprite(image: Image.Image) -> Image.Image:
    return image.crop((3, 3, 45, 45)).resize(
        (SIZE * SCALE, SIZE * SCALE), Image.Resampling.NEAREST
    )


def draw_special_pet(species: str, action: str, index: int,
                     raw: bool = False) -> Image.Image:
    """Keep the original face and silhouette while adding two clear reactions."""
    p = PALETTES[species]
    base_frame = index if action == "call" and index != 3 else 0
    image = draw_pet(species, "idle", base_frame, raw=True)
    draw = ImageDraw.Draw(image)

    if action == "call":
        if index in (1, 2, 4, 5):
            if species == "dog":
                draw.ellipse((20, 31, 28, 39), fill=p["line"])
                draw.ellipse((22, 36, 26, 39), fill=p["cheek"])
            else:
                draw.ellipse((21, 32, 27, 38), fill=p["line"])
                draw.ellipse((23, 36, 26, 38), fill=p["cheek"])
        return image if raw else finish_sprite(image)

    for center_x in (19, 30):
        draw.ellipse((center_x - 4, 21, center_x + 4, 30), fill=p["main"])
        draw.arc((center_x - 3, 22, center_x + 3, 28), 10, 325,
                 fill=p["line"], width=1)
        draw.arc((center_x - 1, 24, center_x + 1, 26), 195, 510,
                 fill=p["line"], width=1)
    tilt = (-8, -5, 4, 8, 5, -4)[index]
    image = image.rotate(tilt, resample=Image.Resampling.NEAREST)
    draw = ImageDraw.Draw(image)
    star_color = "#ffe19c" if species == "dog" else "#e5c6f2"
    for center_x, center_y in ((7 + index % 2, 10), (39 - index % 3, 7)):
        draw.line((center_x - 3, center_y, center_x + 3, center_y),
                  fill=star_color, width=1)
        draw.line((center_x, center_y - 3, center_x, center_y + 3),
                  fill=star_color, width=1)
        draw.point((center_x - 2, center_y - 2), fill=star_color)
        draw.point((center_x + 2, center_y + 2), fill=star_color)
    return image if raw else finish_sprite(image)


def draw_pet(species: str, action: str, index: int,
             raw: bool = False) -> Image.Image:
    if action in ("call", "dizzy"):
        return draw_special_pet(species, action, index, raw)
    p = PALETTES[species]
    image = Image.new("RGBA", (SIZE, SIZE), (0, 0, 0, 0))
    d = ImageDraw.Draw(image)
    phase = index % 3
    bob = (0, -1, 0, 1, 0, -1)[index] if action == "idle" else 0
    jump = (0, -2, -5, -4, -2, 0)[index] if action == "happy" else 0
    y = bob + jump
    sleeping = action == "sleep"
    eating = action == "eat"
    playing = action == "play"

    # Tail is behind the body; its angle is the clearest idle motion.
    wag = (-3, -1, 1, 3, 1, -1)[index]
    if species == "dog":
        d.line([(33, 30 + y), (39, 27 + y + wag), (42, 23 + y + wag)],
               fill=p["shadow"], width=5)
    else:
        d.line([(33, 31 + y), (40, 32 + y + wag), (43, 27 + y + wag),
                (42, 23 + y + wag)], fill=p["shadow"], width=4)

    body_top = 29 + y if not sleeping else 33
    d.ellipse((12, body_top, 37, 42 + y if not sleeping else 42), fill=p["main"])
    d.ellipse((17, body_top + 3, 32, 41 + y if not sleeping else 41), fill=p["light"])

    if not sleeping:
        foot_lift = -2 if playing and index in (2, 3) else 0
        d.rounded_rectangle((14, 38 + y + foot_lift, 21, 44 + y + foot_lift),
                            radius=2, fill=p["shadow"])
        d.rounded_rectangle((29, 38 + y, 36, 44 + y), radius=2, fill=p["shadow"])

    head_y = (10 + y) if not sleeping else 20
    if eating:
        head_y += (0, 1, 2, 2, 1, 0)[index]

    if species == "dog":
        d.ellipse((7, head_y + 5, 17, head_y + 23), fill=p["ear"])
        d.ellipse((31, head_y + 5, 41, head_y + 23), fill=p["ear"])
        d.rounded_rectangle((10, head_y + 3, 38, head_y + 28),
                            radius=10, fill=p["main"])
        d.ellipse((15, head_y + 14, 33, head_y + 29), fill=p["light"])
        d.ellipse((21, head_y + 18, 27, head_y + 22), fill=p["line"])
    else:
        d.polygon([(10, head_y + 13), (10, head_y - 1), (21, head_y + 5)],
                  fill=p["main"])
        d.polygon([(38, head_y + 13), (38, head_y - 1), (27, head_y + 5)],
                  fill=p["main"])
        d.polygon([(13, head_y + 8), (13, head_y + 3), (19, head_y + 7)],
                  fill=p["ear"])
        d.polygon([(35, head_y + 8), (35, head_y + 3), (29, head_y + 7)],
                  fill=p["ear"])
        d.rounded_rectangle((10, head_y + 5, 38, head_y + 27),
                            radius=9, fill=p["main"])
        d.ellipse((15, head_y + 15, 33, head_y + 29), fill=p["light"])
        d.polygon([(21, head_y + 20), (27, head_y + 20), (24, head_y + 23)],
                  fill=p["ear"])
        d.line([(13, head_y + 23), (6, head_y + 21)], fill=p["line"], width=1)
        d.line([(35, head_y + 23), (42, head_y + 21)], fill=p["line"], width=1)

    # Eyes change between open, blinking, smiling and sleeping.
    closed = sleeping or action == "happy" or (action == "idle" and index == 3)
    if closed:
        d.arc((16, head_y + 12, 22, head_y + 17), 0, 180, fill=p["line"], width=2)
        d.arc((27, head_y + 12, 33, head_y + 17), 0, 180, fill=p["line"], width=2)
    else:
        d.ellipse((17, head_y + 13, 21, head_y + 18), fill=p["line"])
        d.ellipse((28, head_y + 13, 32, head_y + 18), fill=p["line"])
        d.point((18, head_y + 14), fill="white")
        d.point((29, head_y + 14), fill="white")

    if action == "happy":
        d.ellipse((13, head_y + 21, 17, head_y + 23), fill=p["cheek"])
        d.ellipse((31, head_y + 21, 35, head_y + 23), fill=p["cheek"])
        d.arc((21, head_y + 22, 27, head_y + 27), 0, 180, fill=p["line"], width=1)
    elif not sleeping:
        d.line([(24, head_y + 22), (24, head_y + 25)], fill=p["line"], width=1)

    if eating:
        d.ellipse((16, 40, 34, 46), fill="#45526e")
        d.ellipse((18, 40, 32, 43), fill="#f4b86b")
        for x in (21, 25, 29):
            d.point((x, 41 + phase % 2), fill="#995d37")
    if playing:
        ball_x = (5, 8, 11, 8, 5, 3)[index]
        toy = "#f16f78" if species == "dog" else "#d6a7ee"
        d.ellipse((ball_x, 35, ball_x + 8, 43), fill=toy, outline="#65506a", width=1)
        d.line([(ball_x + 3, 36), (ball_x + 5, 42)], fill="#ffe7b0", width=1)
    if sleeping:
        for n in range(2):
            zx = 37 + n * 4
            zy = 15 - n * 5 - (index % 3)
            d.line([(zx, zy), (zx + 3, zy), (zx, zy + 4), (zx + 3, zy + 4)],
                   fill="#8f9ebd", width=1)

    return image if raw else finish_sprite(image)


def make_icon() -> None:
    icon = Image.new("RGBA", (256, 256), "#25354a")
    dog = draw_pet("dog", "happy", 2).resize((190, 190), Image.Resampling.NEAREST)
    icon.alpha_composite(dog, ((256 - 190) // 2, 22))
    icon.save(ROOT / "assets" / "images" / "cardpet-zero.png")
    icon.resize((100, 100), Image.Resampling.LANCZOS).save(
        ROOT / "assets" / "images" / "cardpet-zero_100.png"
    )
    icon.resize((80, 80), Image.Resampling.LANCZOS).save(
        ROOT / "assets" / "images" / "cardpet-zero_80.png"
    )


def main() -> None:
    for species in PALETTES:
        directory = OUT / species
        directory.mkdir(parents=True, exist_ok=True)
        for action in ACTIONS:
            for frame in range(FRAMES):
                draw_pet(species, action, frame).save(
                    directory / f"{action}_{frame:02d}.png", optimize=True
                )
        draw_pet(species, "idle", 0).resize(
            (32, 32), Image.Resampling.NEAREST
        ).save(directory / "avatar.png", optimize=True)
    make_icon()
    print(f"Wrote {len(PALETTES) * len(ACTIONS) * FRAMES} frames to {OUT}")


if __name__ == "__main__":
    main()
