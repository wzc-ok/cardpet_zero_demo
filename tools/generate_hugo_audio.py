"""Generate Hugo's original, slightly lower-pitched single and double bark."""

import math
from pathlib import Path
import random
import struct
import wave


ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "assets/audio"
RATE = 22050


def bark_clip(starts: tuple[float, ...], length: float, name: str) -> None:
    noise = random.Random(109)
    phase = 0.0
    samples = []
    for index in range(round(RATE * length)):
        seconds = index / RATE
        pulse = next((seconds - start for start in starts
                      if start <= seconds < start + 0.27), None)
        if pulse is None:
            samples.append(struct.pack("<h", 0))
            continue
        progress = pulse / 0.27
        frequency = 500 - 185 * progress + 16 * math.sin(2 * math.pi * 12 * pulse)
        phase += 2 * math.pi * frequency / RATE
        envelope = min(1.0, progress * 25) * (1 - progress) ** 0.65
        voice = (math.sin(phase) + 0.42 * math.sin(2 * phase) +
                 0.20 * math.sin(3 * phase) + noise.uniform(-1, 1) * 0.12)
        sample = max(-1.0, min(1.0, voice * envelope * 0.36))
        samples.append(struct.pack("<h", round(sample * 32767)))
    with wave.open(str(OUT / name), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(2)
        output.setframerate(RATE)
        output.writeframes(b"".join(samples))


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    bark_clip((0.04,), 0.36, "hugo.wav")
    bark_clip((0.05, 0.44), 0.78, "hugo_clap.wav")


if __name__ == "__main__":
    main()
