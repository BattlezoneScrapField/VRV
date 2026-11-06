"""The BZ2 Effects card's picture (T-663): VRV's own drawing, not BZ2's.

Short, thick cyan tracers flying to a star-rayed hit on a dark field, the
look the switch brings back. Output: extras/previews/bz2_effects.png
(256 x 256); tools/New-ModPreviews.ps1 makes the page's DDS from it.
"""
import math
import os
import sys

from PIL import Image

SIZE = 256


def main(out):
    w = h = SIZE
    # Linear light, added up, then to sRGB.
    acc = [[[0.0, 0.0, 0.0] for _ in range(w)] for _ in range(h)]

    def add(x, y, rgb, a):
        if 0 <= x < w and 0 <= y < h:
            p = acc[y][x]
            for k in range(3):
                p[k] += rgb[k] * a

    def streak(x0, y0, x1, y1, width, rgb, gain):
        dx, dy = x1 - x0, y1 - y0
        length = math.hypot(dx, dy)
        ux, uy = dx / length, dy / length
        minx, maxx = int(min(x0, x1) - width * 3), int(max(x0, x1) + width * 3)
        miny, maxy = int(min(y0, y1) - width * 3), int(max(y0, y1) + width * 3)
        for y in range(max(0, miny), min(h, maxy + 1)):
            for x in range(max(0, minx), min(w, maxx + 1)):
                px, py = x + 0.5 - x0, y + 0.5 - y0
                t = px * ux + py * uy
                if t < 0 or t > length:
                    continue
                d = abs(px * -uy + py * ux)
                along = t / length  # tail 0 .. head 1
                a = math.exp(-(d / width) ** 2) * (0.15 + 0.85 * along ** 1.5) * gain
                add(x, y, rgb, a)

    def star(cx, cy, radius, rays, rgb, gain):
        for y in range(int(cy - radius), int(cy + radius) + 1):
            for x in range(int(cx - radius), int(cx + radius) + 1):
                dx, dy = x + 0.5 - cx, y + 0.5 - cy
                r = math.hypot(dx, dy) / radius
                if r >= 1:
                    continue
                angle = math.atan2(dy, dx)
                ray = abs(math.cos(angle * rays / 2)) ** 40
                core = math.exp(-(r / 0.12) ** 2)
                halo = math.exp(-(r / 0.35) ** 2) * 0.5
                spikes = ray * (1 - r) ** 2 * 1.2
                add(x, y, rgb, (core * 2.5 + halo + spikes) * gain)

    # The field: dark, a little warm at the bottom (the ground).
    for y in range(h):
        for x in range(w):
            g = 0.004 + 0.012 * (y / h) ** 2
            acc[y][x] = [g * 1.1, g * 0.9, g * 0.6]
    cyan = (0.0, 0.42, 1.0)
    white = (0.8, 0.95, 1.0)
    for (x0, y0, x1, y1) in ((26, 214, 92, 150), (60, 236, 120, 168), (200, 226, 150, 160), (12, 160, 70, 118)):
        streak(x0, y0, x1, y1, 4.2, cyan, 1.6)
        streak(x0, y0, x1, y1, 1.6, white, 0.9)
    star(176, 86, 70, 4, (1.0, 0.85, 0.35), 1.0)
    star(176, 86, 40, 4, (1.0, 1.0, 0.9), 0.6)
    star(106, 128, 26, 4, (0.6, 0.85, 1.0), 0.7)

    image = Image.new("RGB", (w, h))
    px = image.load()
    for y in range(h):
        for x in range(w):
            rgb = []
            for v in acc[y][x]:
                v = 1 - math.exp(-v * 1.4)  # soft clip of the added light
                s = v * 12.92 if v <= 0.0031308 else 1.055 * v ** (1 / 2.4) - 0.055
                rgb.append(max(0, min(255, int(s * 255 + 0.5))))
            px[x, y] = tuple(rgb)
    image.save(out)
    print(out)


if __name__ == "__main__":
    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    main(sys.argv[1] if len(sys.argv) > 1 and sys.argv[1] else os.path.join(repo, "extras", "previews", "bz2_effects.png"))
