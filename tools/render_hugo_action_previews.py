"""Render Hugo reaction stills in the approved 320x170 wide-stage layout.

These are review images, not runtime animation frames.
"""

from pathlib import Path

from PIL import Image, ImageDraw, ImageFont


ROOT = Path(__file__).resolve().parent.parent
SOURCE_DIR = ROOT / "assets/images/previews/hugo"
OUTPUT_DIR = SOURCE_DIR / "layouts"
BASE = OUTPUT_DIR / "02-hugo-wide-stage.png"

PANEL = (37, 53, 74)
ACCENT = (217, 155, 92)
TEXT = (242, 239, 229)

ACTIONS = (
    ("happy", "HAPPY"),
    ("call", "WOOF WOOF"),
    ("dizzy", "DIZZY!"),
)
EAT_PLAY = (
    ("eat", "EATING"),
    ("play", "PLAYING"),
)
OVERVIEW = (
    ("idle", "IDLE"),
    ("happy", "HAPPY"),
    ("eat", "EATING"),
    ("play", "PLAYING"),
    ("sleep", "SLEEPING"),
    ("call", "WOOF WOOF"),
    ("dizzy", "DIZZY!"),
)


def font(size: int) -> ImageFont.FreeTypeFont:
    return ImageFont.truetype("C:/Windows/Fonts/arialbd.ttf", size)


def sprite_for(action: str) -> Image.Image:
    image = Image.open(SOURCE_DIR / f"{action}-openelab.png").convert("RGBA")
    alpha = image.getchannel("A")
    bounds = alpha.point(lambda value: 255 if value >= 32 else 0).getbbox()
    if not bounds:
        raise ValueError(f"No visible pixels in {action} sprite")
    if action == "dizzy":
        # The detached upper sparkle consumes screen height at 320x170.
        # Keep the spiral eyes and the sparkle beside Hugo's head.
        bounds = (bounds[0], max(bounds[1], 150), bounds[2], bounds[3])
    if action == "play":
        # The detached floor shadow makes the dog needlessly small.
        bounds = (bounds[0], bounds[1], bounds[2], min(bounds[3], 700))
    image.putalpha(alpha.point(lambda value: value if value >= 32 else 0))
    image = image.crop(bounds)
    max_width = 174 if action in ("eat", "play", "sleep") else 160
    scale = min(max_width / image.width, 109 / image.height)
    size = (round(image.width * scale), round(image.height * scale))
    return image.resize(size, Image.Resampling.LANCZOS)


def render(action: str, status: str, sleep_phase: int = 0) -> Image.Image:
    screen = Image.open(BASE).convert("RGBA")
    draw = ImageDraw.Draw(screen)
    draw.rectangle((8, 27, 191, 140), fill=PANEL, outline=ACCENT)
    sprite = sprite_for(action)
    x = 8 + (184 - sprite.width) // 2
    y = (138 if action == "sleep" else 139) - sprite.height
    phase = sleep_phase % 4
    if action == "idle":
        y += (0, 0, -1, 0)[phase]
    elif action == "happy":
        y += (0, -1, -2, -1)[phase]
    elif action == "eat":
        y += (0, 1, 0, -1)[phase]
    elif action == "play":
        y += (0, -2, -4, -2)[phase]
    elif action == "sleep":
        y += (0, 1, 0, -1)[phase]
    elif action == "call":
        x += (0, 1, 0, -1)[phase]
    elif action == "dizzy":
        x += (0, -2, 0, 2)[phase]
    screen.alpha_composite(sprite, (x, y))
    if action == "sleep":
        # Simple review loop: a one-pixel breathing motion and rising Zs.
        rise = (0, 2, 4, 2)[sleep_phase % 4]
        draw.text((160, 45 - rise), "Z", font=font(13), fill=(242, 239, 229))
        draw.text((178, 36 - rise), "z", font=font(10), fill=(169, 186, 195))
        draw.rectangle((207, 49, 301, 62), fill=PANEL)
        draw.text((207, 50), "DREAMING", font=font(9), fill=TEXT)
    draw.rectangle((207, 126, 301, 139), fill=PANEL)
    draw.text((207, 127), status, font=font(9), fill=ACCENT)
    return screen.convert("RGB")


def main() -> None:
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    for items, prefix, sheet_name in (
        (ACTIONS, "04", "04-hugo-actions-contact-sheet.png"),
        (EAT_PLAY, "05", "05-hugo-eat-play-contact-sheet.png"),
    ):
        sheet = Image.new("RGB", (320 * len(items), 170), (23, 38, 55))
        for index, (action, status) in enumerate(items):
            frame = render(action, status)
            frame.save(OUTPUT_DIR / f"{prefix}-hugo-{action}.png")
            left = index * 320
            sheet.paste(frame, (left, 0))
        sheet.save(OUTPUT_DIR / sheet_name)

    # Every action defined by pet::Action is visible in a single review board.
    overview = Image.new("RGB", (960, 170 * 3), (23, 38, 55))
    for index, (action, status) in enumerate(OVERVIEW):
        frame = render(action, status)
        if action == "sleep":
            frame.save(OUTPUT_DIR / "06-hugo-sleep.png")
        left = (index % 3) * 320
        top = (index // 3) * 170
        overview.paste(frame, (left, top))
    overview.save(OUTPUT_DIR / "06-hugo-all-actions.png")

    sleep_frames = [render("sleep", "SLEEPING", phase) for phase in range(8)]
    sleep_frames[0].save(
        OUTPUT_DIR / "06-hugo-sleep-loop.gif", save_all=True,
        append_images=sleep_frames[1:], duration=240, loop=0, disposal=2,
    )

    # A single sequence lets the user review all seven action transitions.
    # Pixel shifts are timing sketches; production frames still need drawing.
    sequence = [render(action, status, phase)
                for action, status in OVERVIEW for phase in range(4)]
    sequence[0].save(
        OUTPUT_DIR / "06-hugo-seven-actions-loop.gif", save_all=True,
        append_images=sequence[1:], duration=220, loop=0, disposal=2,
    )


if __name__ == "__main__":
    main()
