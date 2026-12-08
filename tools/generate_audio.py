"""Create short original feedback tones for the first playable build."""

from pathlib import Path
import math
import random
import struct
import wave


OUT = Path(__file__).resolve().parents[1] / "assets" / "audio"
SAMPLE_RATE = 22050


def make_sound(name: str, length: float, start_hz: float, end_hz: float,
               tremolo: float = 0.0) -> None:
    count = int(SAMPLE_RATE * length)
    samples = []
    phase = 0.0
    for index in range(count):
        progress = index / max(1, count - 1)
        frequency = start_hz + (end_hz - start_hz) * progress
        phase += 2.0 * math.pi * frequency / SAMPLE_RATE
        envelope = min(1.0, progress * 20.0) * min(1.0, (1.0 - progress) * 12.0)
        wobble = 1.0 + tremolo * math.sin(2.0 * math.pi * 12.0 * progress)
        value = (math.sin(phase) + 0.25 * math.sin(2.0 * phase)) * envelope * wobble
        samples.append(struct.pack("<h", int(max(-1.0, min(1.0, value * 0.20)) * 32767)))
    with wave.open(str(OUT / name), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(2)
        output.setframerate(SAMPLE_RATE)
        output.writeframes(b"".join(samples))


def make_dog_call() -> None:
    """Use short midrange bursts that remain audible on Zero's small speaker."""
    samples = []
    phase = 0.0
    for index in range(int(SAMPLE_RATE * 0.42)):
        seconds = index / SAMPLE_RATE
        if seconds < 0.17:
            progress = seconds / 0.17
            frequency = 650 - 240 * progress
        elif 0.22 <= seconds < 0.40:
            progress = (seconds - 0.22) / 0.18
            frequency = 700 - 270 * progress
        else:
            samples.append(struct.pack("<h", 0))
            continue
        phase += 2.0 * math.pi * frequency / SAMPLE_RATE
        envelope = min(1.0, progress * 22.0) * min(1.0, (1.0 - progress) * 8.0)
        value = (math.sin(phase) + 0.35 * math.sin(2.0 * phase)) * envelope * 0.34
        samples.append(struct.pack("<h", int(max(-1.0, min(1.0, value)) * 32767)))
    with wave.open(str(OUT / "dog.wav"), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(2)
        output.setframerate(SAMPLE_RATE)
        output.writeframes(b"".join(samples))


def make_double_call(species: str) -> None:
    """Two original, speaker-friendly animal-like calls in one timed clip."""
    dog = species == "dog"
    starts = (0.06, 0.46) if dog else (0.06, 0.52)
    duration = 0.28 if dog else 0.35
    length = 0.82 if dog else 0.96
    noise = random.Random(41 if dog else 73)
    samples = []
    phase = 0.0
    for index in range(int(SAMPLE_RATE * length)):
        seconds = index / SAMPLE_RATE
        pulse = next((seconds - start for start in starts
                      if start <= seconds < start + duration), None)
        if pulse is None:
            samples.append(struct.pack("<h", 0))
            continue
        progress = pulse / duration
        if dog:
            frequency = 580 - 230 * progress + 18 * math.sin(2 * math.pi * 13 * pulse)
            envelope = min(1.0, progress * 24) * (1.0 - progress) ** 0.65
            voice = (math.sin(phase) + 0.46 * math.sin(2 * phase) +
                     0.19 * math.sin(3 * phase))
            voice += noise.uniform(-1, 1) * (0.10 + 0.08 * progress)
            amplitude = 0.36
        else:
            frequency = (460 + 210 * math.sin(math.pi * progress) -
                         75 * progress + 12 * math.sin(2 * math.pi * 9 * pulse))
            envelope = min(1.0, progress * 13) * min(1.0, (1 - progress) * 6)
            voice = (math.sin(phase) + 0.36 * math.sin(2 * phase) +
                     0.12 * math.sin(3 * phase))
            voice += noise.uniform(-1, 1) * 0.035
            amplitude = 0.33
        phase += 2 * math.pi * frequency / SAMPLE_RATE
        sample = max(-1.0, min(1.0, voice * envelope * amplitude))
        samples.append(struct.pack("<h", int(sample * 32767)))
    with wave.open(str(OUT / f"{species}_clap.wav"), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(2)
        output.setframerate(SAMPLE_RATE)
        output.writeframes(b"".join(samples))


def make_dizzy_sound() -> None:
    samples = []
    phase = 0.0
    length = 0.48
    for index in range(int(SAMPLE_RATE * length)):
        progress = index / (SAMPLE_RATE * length)
        frequency = 840 - 350 * progress + 45 * math.sin(2 * math.pi * 4 * progress)
        phase += 2 * math.pi * frequency / SAMPLE_RATE
        envelope = min(1.0, progress * 24) * (1.0 - progress) ** 1.3
        value = (math.sin(phase) + 0.22 * math.sin(2 * phase)) * envelope * 0.23
        samples.append(struct.pack("<h", int(value * 32767)))
    with wave.open(str(OUT / "dizzy.wav"), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(2)
        output.setframerate(SAMPLE_RATE)
        output.writeframes(b"".join(samples))


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    make_dog_call()
    make_sound("cat.wav", 0.34, 620, 280, 0.18)
    make_sound("feed.wav", 0.15, 500, 720)
    make_sound("sleep.wav", 0.26, 420, 210)
    make_double_call("dog")
    make_double_call("cat")
    make_dizzy_sound()


if __name__ == "__main__":
    main()
