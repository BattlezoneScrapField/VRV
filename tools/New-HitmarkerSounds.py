#!/usr/bin/env python3
"""The hitmarker's three sounds (Hitmarker.h, T-551): short, dry clicks of
VRV's own making, no third-party audio. Written to mod/Data, which a
mission finds by name (Hitmarker.h SoundFile) and which the Workshop item
carries. Run after changing the sounds; the item packages the wavs as they
are."""
import math
import os
import struct
import wave

RATE = 44100


def click(path, tones, length, decay):
    """tones: (frequency Hz, weight) played together, decaying to silence."""
    frames = int(RATE * length)
    data = bytearray()
    total = sum(weight for _, weight in tones) or 1.0
    for i in range(frames):
        t = i / RATE
        envelope = math.exp(-t * decay)
        value = 0.0
        for frequency, weight in tones:
            value += weight * math.sin(2.0 * math.pi * frequency * t)
        value = value / total * envelope * 0.35
        data += struct.pack('<h', int(max(-1.0, min(1.0, value)) * 32767))
    with wave.open(path, 'wb') as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(RATE)
        out.writeframes(bytes(data))


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    out = os.path.join(here, '..', 'mod', 'Data')
    os.makedirs(out, exist_ok=True)
    # A hit is a tick; a heavy hit a lower, longer one; a kill two falling
    # tones, so the three are told apart by ear as the marks are by eye.
    click(os.path.join(out, 'hit_mark.wav'), [(1600.0, 1.0)], 0.05, 90.0)
    click(os.path.join(out, 'hit_crit.wav'), [(1100.0, 1.0), (1650.0, 0.35)], 0.09, 70.0)
    click(os.path.join(out, 'hit_kill.wav'), [(880.0, 1.0), (440.0, 0.7)], 0.16, 45.0)
    for name in ('hit_mark.wav', 'hit_crit.wav', 'hit_kill.wav'):
        print(os.path.join(out, name))


if __name__ == '__main__':
    main()
