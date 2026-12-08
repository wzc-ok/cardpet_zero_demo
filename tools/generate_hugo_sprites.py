"""Build seven six-frame Hugo sprite groups from the approved key poses.

The frames use small, deliberate pixel shifts.  The badge is already composed
into each high-resolution pose, so it is never regenerated per frame.
"""

from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

from render_hugo_action_previews import sprite_for


ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "assets/images/pets/hugo"
SIZE = (184, 114)
ACTIONS = ("idle", "happy", "eat", "play", "sleep", "call", "dizzy")
Y_OFFSETS = {
    "idle": (0, 0, -1, 0, 1, 0),
    "happy": (0, -2, -3, -2, 0, 1),
    "eat": (0, 1, 2, 1, 0, -1),
    "play": (0, -2, -4, -3, -1, 0),
    "sleep": (0, 0, 1, 1, 0, -1),
    "call": (0, -1, 0, -1, 0, 0),
    "dizzy": (0, 0, -1, 0, 1, 0),
}
X_OFFSETS = {"dizzy": (0, -2, -1, 1, 2, 1)}


def compose(action: str, frame: int, poses: dict[str, Image.Image]) -> Image.Image:
    canvas = Image.new("RGBA", SIZE, (0, 0, 0, 0))
    # Alternating the approved open-mouth and idle art gives two visible barks.
    pose_name = "idle" if action == "call" and frame in (0, 3, 5) else action
    sprite = poses[pose_name]
    x = (SIZE[0] - sprite.width) // 2 + X_OFFSETS.get(action, (0,) * 6)[frame]
    y = 112 - sprite.height + Y_OFFSETS[action][frame]
    canvas.alpha_composite(sprite, (x, y))
    if action == "sleep":
        draw = ImageDraw.Draw(canvas)
        font_big = ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", 13)
        font_small = ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", 10)
        rise = (0, 2, 4, 6, 4, 2)[frame]
        draw.text((152, 18 - rise), "Z", font=font_big, fill=(242, 239, 229, 255))
        draw.text((170, 9 - rise), "z", font=font_small, fill=(169, 186, 195, 255))
    return canvas


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    poses = {action: sprite_for(action) for action in ACTIONS}
    for action in ACTIONS:
        for frame in range(6):
            compose(action, frame, poses).save(OUT / f"{action}_{frame:02d}.png")

    avatar_source = Image.open(ROOT / "assets/images/previews/hugo/idle-openelab.png").convert("RGBA")
    avatar = avatar_source.crop((765, 185, 1190, 565))
    avatar.thumbnail((31, 31), Image.Resampling.LANCZOS)
    avatar_canvas = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    avatar_canvas.alpha_composite(avatar, ((32 - avatar.width) // 2, (32 - avatar.height) // 2))
    avatar_canvas.save(OUT / "avatar.png")

    preview = Image.new("RGBA", (134, 94), (0, 0, 0, 0))
    idle = poses["idle"]
    scale = min(124 / idle.width, 91 / idle.height)
    size = (round(idle.width * scale), round(idle.height * scale))
    image = idle.resize(size, Image.Resampling.LANCZOS)
    preview.alpha_composite(image, ((134 - image.width) // 2, 93 - image.height))
    preview.save(OUT / "choose.png")


if __name__ == "__main__":
    main()
