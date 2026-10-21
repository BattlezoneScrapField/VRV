"""Generates VRV's own distant explosion sounds (sound/vrv_far_boom1.wav, 2).

Far away an explosion is a deep boom, not a crack: the high frequencies die
in the air, so what arrives is a low thump whose pitch falls, then a rumble
that rolls on, gets duller and fades as it travels away and echoes off the
hills, like distant thunder. Synthesised from seeded noise and a falling
tone, so the files are VRV's own and the same on every run. Python standard
library only.

    python tools/New-DistantBoom.py
"""
import math
import os
import random
import struct
import wave

RATE = 44100
LENGTH = 4.0  # seconds


def low_pass(samples, cutoff, poles=4):
    """Low-pass, cutoff in Hz: a fixed number or a function of time."""
    out = list(samples)
    for _ in range(poles):
        y, filtered = 0.0, []
        for i, x in enumerate(out):
            c = cutoff(i / RATE) if callable(cutoff) else cutoff
            a = math.exp(-2.0 * math.pi * c / RATE)
            y = (1.0 - a) * x + a * y
            filtered.append(y)
        out = filtered
    return out


def boom(seed, thump_from, thump_to, roll_tau, rolls, echoes):
    rng = random.Random(seed)
    n = int(RATE * LENGTH)
    white = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    # The thump: a tone falling from thump_from to thump_to Hz, quick to
    # come, quick to go.
    thump, phase = [], 0.0
    for i in range(n):
        t = i / RATE
        freq = thump_to + (thump_from - thump_to) * math.exp(-t / 0.25)
        phase += 2.0 * math.pi * freq / RATE
        env = (1.0 - math.exp(-t / 0.012)) * math.exp(-t / 0.32)
        thump.append(math.sin(phase) * env)
    # The rumble: deep noise that gets duller as it rolls away (200 Hz at the
    # start, 45 Hz at the end), in a few swells that each come later and
    # weaker, like thunder.
    rumble = low_pass(white, lambda t: 45.0 + 155.0 * math.exp(-t / 0.7))
    swells = [(0.0, 1.0)] + [(rng.uniform(0.25, 0.6) * (k + 1), 0.75 ** (k + 1)) for k in range(rolls)]
    dry = []
    for i in range(n):
        t = i / RATE
        env = 0.0
        for start, gain in swells:
            if t >= start:
                s = t - start
                env += gain * (1.0 - math.exp(-s / 0.05)) * math.exp(-s / roll_tau)
        dry.append(1.6 * thump[i] + 9.0 * rumble[i] * env)
    # Echoes off distant hills: later, quieter and duller still.
    mixed = list(dry)
    for delay, gain, cutoff in echoes:
        shifted = [0.0] * int(delay * RATE) + low_pass(dry, cutoff, 2)
        for i in range(n):
            mixed[i] += gain * shifted[i]
    # No click at either end: the last 0.6 s fades to silence.
    fade = int(0.6 * RATE)
    for i in range(n - fade, n):
        mixed[i] *= 0.5 + 0.5 * math.cos(math.pi * (i - (n - fade)) / fade)
    peak = max(abs(x) for x in mixed) or 1.0
    scale = 0.85 / peak  # the mission DLL sets the actual volume
    return [x * scale for x in mixed]


def write(path, samples):
    with wave.open(path, 'wb') as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(RATE)
        out.writeframes(b''.join(struct.pack('<h', int(max(-1.0, min(1.0, x)) * 32767)) for x in samples))


def main():
    folder = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'sound')
    write(os.path.join(folder, 'vrv_far_boom1.wav'),
          boom(624970, 70.0, 34.0, 0.9, 3, [(0.45, 0.35, 120.0), (1.05, 0.2, 80.0)]))
    write(os.path.join(folder, 'vrv_far_boom2.wav'),
          boom(3820486276, 62.0, 30.0, 1.1, 4, [(0.6, 0.3, 110.0), (1.3, 0.18, 70.0)]))


if __name__ == '__main__':
    main()
