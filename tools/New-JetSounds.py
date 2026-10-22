"""Generates the jet's placeholder sounds, one a race (sound/jet_<race>.wav).

The owner (2026-10-22): soft, quiet whooshes that rise like something
starting up, pleasant to the ear, with some bass, each race its own
character; then: mono and rougher, as a game of the early 2000s sounds, not
futuristic or too clean, yet soft enough to give goosebumps. So each is
mostly filtered noise with a little tone under it, a short room around it,
and then made as the game's own sounds are (325 of its files are 11025 Hz
mono): low-passed, taken down to 11025 Hz and to about ten bits, which
leaves a soft grain. Synthesised from seeded noise and tones, so the files
are VRV's own and the same on every run:

  jet_isdf.wav     a jetpack's hiss: noise sweeping up, a warm rumble and a
                   short rising thump under it
  jet_scion.wav    an alien breath: a vowel-like resonant sweep that sways,
                   with a faint rising hum
  jet_hadean.wav   a machine spinning up: a dull rising buzz, a ringing comb
                   of noise and a slow pulse
  jet_cerberi.wav  something dark waking: a deep growl that sinks, a falling
                   whoosh and a low hum that beats

Peaks at most 0.4 of full scale, none louder than the others (the game
plays a 3D sound at its file's level). Python standard library only.

    python tools/New-JetSounds.py
"""
import math
import os
import random
import struct
import wave

RATE = 44100      # synthesis
OUT_RATE = 11025  # the files, as most of the game's own
BITS = 10         # the grain: levels of a ten-bit sample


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


def room(samples, wet=0.2, tail=0.45):
    """A small, dark room (Schroeder: four combs, two all-passes), tail s long."""
    n = len(samples) + int(tail * RATE)
    dry = list(samples) + [0.0] * (n - len(samples))
    wet_sum = [0.0] * n
    for delay_ms, feedback in ((29.7, 0.62), (37.1, 0.6), (41.1, 0.58), (43.7, 0.56)):
        d = int(delay_ms * RATE / 1000.0)
        buf = [0.0] * n
        damp = 0.0
        for i in range(n):
            back = buf[i - d] if i >= d else 0.0
            damp = 0.6 * damp + 0.4 * back  # the walls take the highs
            buf[i] = dry[i] + feedback * damp
            wet_sum[i] += back
    out = wet_sum
    for delay_ms, gain in ((5.0, 0.7), (1.7, 0.7)):
        d = int(delay_ms * RATE / 1000.0)
        buf = [0.0] * n
        res = []
        for i in range(n):
            back = buf[i - d] if i >= d else 0.0
            buf[i] = out[i] + gain * back
            res.append(back - gain * buf[i])
        out = res
    return [dry[i] + wet * 0.25 * out[i] for i in range(n)]


def finish(samples, peak=0.4, loudness=0.1):
    """No click at either end, soft saturation; at most `peak`, and no race
    louder than the others (RMS at most `loudness`), at 44.1 kHz."""
    n = len(samples)
    fade = int(0.012 * RATE)
    out = list(samples)
    for i in range(fade):
        out[i] *= i / fade
        out[n - 1 - i] *= i / fade
    out = [math.tanh(1.3 * x) for x in out]
    top = max(abs(x) for x in out) or 1.0
    rms = math.sqrt(sum(x * x for x in out) / n) or 1.0
    scale = min(peak / top, loudness / rms)
    return [x * scale for x in out]


def lofi(samples):
    """As the game's own: low-passed, every fourth sample (11025 Hz), ten bits."""
    soft = low_pass(samples, 4200.0, 3)
    step = RATE // OUT_RATE
    levels = 2 ** (BITS - 1)
    return [round(soft[i] * levels) / levels for i in range(0, len(soft), step)]


def isdf():
    rng = random.Random(624970)
    length = 1.3
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    hiss = band_pass(noise, lambda t: 650.0 + 1300.0 * (1.0 - math.exp(-t / 0.25)), 1.2)
    rumble = low_pass(noise, 160.0, 3)
    out, phase = [], 0.0
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.05, 0.55, 0.7)
        freq = 45.0 + 25.0 * (1.0 - math.exp(-t / 0.2))
        phase += 2.0 * math.pi * freq / RATE
        thump = math.sin(phase) * envelope(t, 0.015, 0.05, 0.4)
        out.append(env * (0.6 * hiss[i] + 3.2 * rumble[i]) + 0.5 * thump)
    return finish(room(out, 0.22))


def scion():
    rng = random.Random(1325933293)
    length = 1.4
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    # A breath through a mouth that opens: two resonances sweeping up and
    # swaying, like a vowel.
    sway = lambda t: 1.0 + 0.06 * math.sin(2.0 * math.pi * 3.2 * t)
    vowel1 = band_pass(noise, lambda t: (320.0 + 380.0 * (1.0 - math.exp(-t / 0.4))) * sway(t), 6.0)
    vowel2 = band_pass(noise, lambda t: (900.0 + 700.0 * (1.0 - math.exp(-t / 0.4))) * sway(t + 0.1), 5.0)
    air = low_pass(band_pass(noise, 1400.0, 0.8), 2500.0, 1)
    out, hum = [], 0.0
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.1, 0.6, 0.75)
        hum += 2.0 * math.pi * (55.0 + 25.0 * (1.0 - math.exp(-t / 0.4))) / RATE
        out.append(env * (0.35 * vowel1[i] + 0.22 * vowel2[i] + 0.25 * air[i] + 0.2 * math.sin(hum)))
    return finish(room(out, 0.3, 0.55))


def hadean():
    rng = random.Random(3820486276)
    length = 1.35
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    # A ringing comb: noise fed back through a short delay, then softened.
    delay = int(RATE / 330.0)
    comb = [0.0] * n
    for i in range(n):
        comb[i] = noise[i] + (0.7 * comb[i - delay] if i >= delay else 0.0)
    comb = low_pass(band_pass(comb, lambda t: 600.0 + 900.0 * t, 1.2), 2600.0, 1)
    # A dull buzz rising: a square wave, its edges taken off.
    buzz, phase = [], 0.0
    for i in range(n):
        t = i / RATE
        phase += 2.0 * math.pi * (70.0 + 50.0 * (1.0 - math.exp(-t / 0.3))) / RATE
        buzz.append(1.0 if math.sin(phase) >= 0.0 else -1.0)
    buzz = low_pass(buzz, 600.0, 3)
    out, sub = [], 0.0
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.06, 0.6, 0.7)
        pulse = 0.8 + 0.2 * math.sin(2.0 * math.pi * 18.0 * t)
        sub += 2.0 * math.pi * 45.0 / RATE
        out.append(env * pulse * (0.5 * buzz[i] + 0.06 * comb[i] + 0.25 * math.sin(sub)))
    return finish(room(out, 0.22))


def cerberi():
    rng = random.Random(1800746781)
    length = 1.6
    n = int(RATE * length)
    noise = [rng.uniform(-1.0, 1.0) for _ in range(n)]
    whoosh = low_pass(noise, lambda t: 380.0 + 1000.0 * math.exp(-t / 0.35), 2)
    # A low hum that beats: noise rung at two notes a tritone apart.
    hum = band_pass(noise, 98.0, 14.0)
    hum2 = band_pass(noise, 138.6, 14.0)
    growl, phase = [], 0.0
    for i in range(n):
        t = i / RATE
        phase += 2.0 * math.pi * (36.0 + 6.0 * math.exp(-t / 0.4)) / RATE
        # A dull saw: the first harmonics, falling off.
        growl.append(sum(math.sin(k * phase) / k for k in range(1, 9)))
    growl = low_pass(growl, 300.0, 2)
    out = []
    for i in range(n):
        t = i / RATE
        env = envelope(t, 0.15, 0.7, 0.8)
        beat = 0.6 + 0.4 * math.sin(2.0 * math.pi * 1.7 * t)
        out.append(env * (0.5 * growl[i] + 1.6 * whoosh[i] + 0.9 * beat * (hum[i] + hum2[i])))
    return finish(room(out, 0.3, 0.6))


def write(path, samples):
    with wave.open(path, 'wb') as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(OUT_RATE)
        out.writeframes(b''.join(struct.pack('<h', int(max(-1.0, min(1.0, x)) * 32767)) for x in samples))


def main():
    folder = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'sound')
    for name, make in (('jet_isdf.wav', isdf), ('jet_scion.wav', scion), ('jet_hadean.wav', hadean), ('jet_cerberi.wav', cerberi)):
        write(os.path.join(folder, name), lofi(make()))
        print('Wrote', name)


if __name__ == '__main__':
    main()
