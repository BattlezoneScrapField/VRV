"""Generates the jet's placeholder sounds, one a race (sound/jet_<race>.wav).

The owner (2026-10-22): soft, quiet whooshes that rise like something
starting up, pleasant to the ear, with some bass, each race its own
character. Synthesised from seeded noise and tones, so the files are VRV's
own and the same on every run:

  jet_isdf.wav     a jetpack's hiss: band-passed noise sweeping up, a warm
                   low rumble and a short rising thump under it
  jet_scion.wav    an alien breath: a softer sweep with a rising shimmer of
                   detuned tones that sway
  jet_hadean.wav   a machine spinning up: a metallic FM tone rising over a
                   ringing comb of noise and a slow pulse
  jet_cerberi.wav  something dark waking: a deep growl that sinks, a whoosh
                   that falls and a slow-beating tritone

Peaks at 0.4 of full scale (the game plays a 3D sound at its file's
level). Python standard library only.

    python tools/New-JetSounds.py
"""
import math
import os
import random
import struct
import wave

RATE = 44100


def envelope(t, attack, hold, release):
    """Smooth rise over attack s, flat until hold s, then a fall over release s."""
    if t < attack:
        return 0.5 - 0.5 * math.cos(math.pi * t / attack)
    if t < hold:
        return 1.0
    if t < hold + release:
        return 0.5 + 0.5 * math.cos(math.pi * (t - hold) / release)
    return 0.0


def band_pass(samples, centre, q):
    """State-variable band-pass; centre in Hz, a number or a function of time."""
    low = band = 0.0
    out = []
    for i, x in enumerate(samples):
        c = centre(i / RATE) if callable(centre) else centre
        f = 2.0 * math.sin(math.pi * min(c, RATE / 6.0) / RATE)
        low += f * band
        high = x - low - band / q
        band += f * high
        out.append(band)
    return out


def low_pass(samples, cutoff, poles=2):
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


def finish(samples, peak=0.4):
    """No click at either end, soft saturation, peak at `peak`."""
    n = len(samples)
    fade = int(0.01 * RATE)
    out = list(samples)
    for i in range(fade):
        out[i] *= i / fade
        out[n - 1 - i] *= i / fade
    out = [math.tanh(1.2 * x) for x in out]
    top = max(abs(x) for x in out) or 1.0
    return [x * peak / top for x in out]


def isdf():
    rng = random.Random(624970)
    length = 1.3
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    hiss = band_pass(noise, lambda t: 700.0 + 1500.0 * (1.0 - math.exp(-t / 0.25)), 1.4)
    rumble = low_pass(noise, 170.0, 3)
    out, phase = [], 0.0
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.05, 0.55, 0.7)
        freq = 45.0 + 25.0 * (1.0 - math.exp(-t / 0.2))
        phase += 2.0 * math.pi * freq / RATE
        thump = math.sin(phase) * envelope(t, 0.015, 0.05, 0.4)
        out.append(env * (0.55 * hiss[i] + 3.2 * rumble[i]) + 0.55 * thump)
    return finish(out)


def scion():
    rng = random.Random(1325933293)
    length = 1.4
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    breath = band_pass(noise, lambda t: 400.0 + 800.0 * (1.0 - math.exp(-t / 0.35)), 0.9)
    breath = low_pass(breath, 2600.0, 1)
    phases = [0.0, 0.0, 0.0]
    detune = [1.0, 1.007, 0.994]
    sub = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.09, 0.6, 0.75)
        glide = 220.0 + 220.0 * (1.0 - math.exp(-t / 0.4))
        vibrato = 1.0 + 0.012 * math.sin(2.0 * math.pi * 6.0 * t)
        tone = 0.0
        for k in range(3):
            phases[k] += 2.0 * math.pi * glide * detune[k] * vibrato / RATE
            tone += math.sin(phases[k]) + 0.3 * math.sin(2.0 * phases[k])
        shimmer = 0.75 + 0.25 * math.sin(2.0 * math.pi * 11.0 * t)
        sub += 2.0 * math.pi * 50.0 / RATE
        out.append(env * (0.6 * breath[i] + 0.06 * tone * shimmer + 0.22 * math.sin(sub)))
    return finish(out)


def hadean():
    rng = random.Random(3820486276)
    length = 1.35
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    # A ringing comb: noise fed back through a short delay, then softened.
    delay = int(RATE / 330.0)
    comb = [0.0] * n
    for i in range(n):
        comb[i] = noise[i] + (0.72 * comb[i - delay] if i >= delay else 0.0)
    comb = low_pass(band_pass(comb, lambda t: 600.0 + 900.0 * t, 1.2), 3000.0, 1)
    carrier = modulator = sub = 0.0
    out = []
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.06, 0.6, 0.7)
        freq = 110.0 + 70.0 * (1.0 - math.exp(-t / 0.3))
        modulator += 2.0 * math.pi * freq * 1.5 / RATE
        index = 0.8 + 2.2 * math.exp(-t / 0.25)
        carrier += 2.0 * math.pi * freq / RATE
        fm = math.sin(carrier + index * math.sin(modulator))
        pulse = 0.8 + 0.2 * math.sin(2.0 * math.pi * 18.0 * t)
        sub += 2.0 * math.pi * 45.0 / RATE
        out.append(env * pulse * (0.16 * fm + 0.05 * comb[i] + 0.25 * math.sin(sub)))
    return finish(out)


def cerberi():
    rng = random.Random(1800746781)
    length = 1.6
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    whoosh = low_pass(noise, lambda t: 400.0 + 1100.0 * math.exp(-t / 0.35), 2)
    growl, phase, p1, p2 = [], 0.0, 0.0, 0.0
    for i in range(n):
        t = i / RATE
        freq = 36.0 + 6.0 * math.exp(-t / 0.4)
        phase += 2.0 * math.pi * freq / RATE
        # A dull saw: the first harmonics, falling off.
        growl.append(sum(math.sin(k * phase) / k for k in range(1, 9)))
    growl = low_pass(growl, 320.0, 2)
    out = []
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.14, 0.7, 0.8)
        p1 += 2.0 * math.pi * 98.0 / RATE
        p2 += 2.0 * math.pi * 138.6 / RATE
        beat = 0.6 + 0.4 * math.sin(2.0 * math.pi * 1.7 * t)
        out.append(env * (0.5 * growl[i] + 1.6 * whoosh[i] + 0.05 * beat * (math.sin(p1) + math.sin(p2))))
    return finish(out)


def write(path, samples):
    with wave.open(path, 'wb') as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(RATE)
        out.writeframes(b''.join(struct.pack('<h', int(max(-1.0, min(1.0, x)) * 32767)) for x in samples))


def main():
    folder = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'sound')
    for name, make in (('jet_isdf.wav', isdf), ('jet_scion.wav', scion), ('jet_hadean.wav', hadean), ('jet_cerberi.wav', cerberi)):
        write(os.path.join(folder, name), make())
        print('Wrote', name)


if __name__ == '__main__':
    main()
