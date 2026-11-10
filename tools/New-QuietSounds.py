#!/usr/bin/env python3
"""Generate VRV-owned silence for test cheats and the Jammer ambient loop.

The native engine requests these names when Ctrl+, switches the cheats.
No game audio is copied; every PCM sample is generated as zero.
"""
import argparse
import io
from pathlib import Path
import wave


def silence(milliseconds, rate=22050):
    output = io.BytesIO()
    with wave.open(output, "wb") as sound:
        sound.setnchannels(1)
        sound.setsampwidth(2)
        sound.setframerate(rate)
        sound.writeframes(bytes(2 * (rate * milliseconds // 1000)))
    return output.getvalue()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path,
                        default=Path(__file__).resolve().parents[1] / "mod/Data/Sound")
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    quiet = silence(50)
    for cheat in ("bzbody", "bztnt", "bzfree", "bzradar", "bzedit"):
        for state in (0, 1):
            path = args.output / f"{cheat}{state}.wav"
            if not path.exists() or path.read_bytes() != quiet:
                path.write_bytes(quiet)
            print(path)
    # Scion Jammer and Cerberi Excluder use this continuous ambient loop.
    path = args.output / "sjam01.wav"
    ambient = silence(1000)
    if not path.exists() or path.read_bytes() != ambient:
        path.write_bytes(ambient)
    print(path)
    # The engine's "rejected" beep (invalid order, no scrap): silent in VRV,
    # also when many play on top of each other (T-784/T-802).
    path = args.output / "reject.wav"
    beep = silence(500, 11025)
    if not path.exists() or path.read_bytes() != beep:
        path.write_bytes(beep)
    print(path)


if __name__ == "__main__":
    main()
