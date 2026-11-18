#!/usr/bin/env python3
"""Generate VRV's own bullet-hole atlas (T-826): 8 x 8 holes, 128 px each.

Every hole is procedural (seeded noise; no picture is copied): a black core
with a torn edge, a lip that catches the light, a mottled rim of bent
material and a soft shadow around it.

Combat visuals draws the atlas with a multiply blend (src dstcolor, dst
invsrcalpha): on screen surface x (1 + a x (rgb - alpha)), in linear light,
a = the hole's opacity. So a texel tells how much the hole darkens
(alpha = 1 - F) or lights (rgb = F - 1) whatever lies under it: terrain,
wall or hull keep their colour. F = 1 at every cell's edge, so no square
shows around a hole, and the cells' margins keep mip maps from bleeding.

Usage: python New-HoleAtlas.py [--png out.png] [--dds-dir mod/Data] [--preview p.png]
"""
import argparse
import subprocess
from pathlib import Path

import numpy as np
from PIL import Image

CELL = 128
GRID = 8
SUPER = 2  # supersampling, for clean torn edges
SEED = 826
GAMMA = 2.2  # a display-space factor F darkens linear light by F ** GAMMA


def smooth(edge0, edge1, x):
    t = np.clip((x - edge0) / (edge1 - edge0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def around(rng, theta, low, high, amp, falloff):
    """Smooth noise around the circle: random harmonics low..high."""
    out = np.zeros_like(theta)
    for k in range(low, high + 1):
        out += amp * rng.normal() / k ** falloff * np.cos(k * theta + rng.uniform(0, 2 * np.pi))
    return out


def noise(rng, size, base, octaves):
    """fBm of smooth value noise, 0..1, on a size x size grid."""
    total = np.zeros((size, size))
    weight = 0.0
    amp = 1.0
    for octave in range(octaves):
        g = base * 2 ** octave
        lattice = rng.random((g + 1, g + 1))
        x = np.linspace(0, g, size, endpoint=False)
        i = x.astype(int)
        f = x - i
        f = f * f * (3 - 2 * f)
        a = lattice[np.ix_(i, i)]
        b = lattice[np.ix_(i, i + 1)]
        c = lattice[np.ix_(i + 1, i)]
        d = lattice[np.ix_(i + 1, i + 1)]
        fx = f[None, :]
        fy = f[:, None]
        total += amp * ((a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy)
        weight += amp
        amp *= 0.5
    return total / weight


def hole(rng, size):
    """One hole as a display-space factor F (0 black .. 1 untouched .. 2 lit)."""
    y, x = np.mgrid[0:size, 0:size]
    u0 = (x + 0.5) / size * 2 - 1
    v0 = (y + 0.5) / size * 2 - 1
    cx, cy = rng.uniform(-0.04, 0.04, 2)
    u, v = u0 - cx, v0 - cy
    r = np.hypot(u, v)
    t = np.arctan2(v, u)
    kind = rng.choice(["punch", "torn", "petal"], p=[0.35, 0.4, 0.25])
    light = rng.uniform(0, 2 * np.pi)
    lit = np.cos(t - light)

    radius = rng.uniform(0.29, 0.38)
    stretch = rng.uniform(0.0, 0.16)
    tilt = rng.uniform(0, np.pi)
    jag = 0.012 if kind == "punch" else 0.03
    # The outline without its jagged edge throws the shadow (no radial streaks).
    outline = radius * (1 + stretch * np.cos(2 * (t - tilt)) + around(rng, t, 3, 9, 0.05, 0.8))
    core = outline + radius * around(rng, t, 10, 30, jag, 0.3)
    rho = r / core
    grain = noise(rng, size, 6, 3)
    flakes = noise(rng, size, 12, 2)

    # The rim of bent material: wider and flakier on a torn hole.
    width = {"punch": 0.16, "torn": 0.34, "petal": 0.26}[kind]
    swell = 1.12 + width * (0.6 + 0.4 * np.clip(around(rng, t, 2, 7, 0.9, 0.5), -1, 1))
    rim = core * swell
    shade = rng.uniform(0.45, 0.7)
    spread = rng.uniform(0.08, 0.14)

    # Shadow outside the rim, darker away from the light.
    out = np.maximum(r - outline * swell, 0)
    F = 1 - shade * np.exp(-out / spread) * (1 - 0.3 * lit)

    # Rim: mottled metal, lit toward the light; bright flakes on torn holes.
    metal = 0.62 + 0.55 * (grain - 0.5) + 0.32 * lit
    if kind == "torn":
        metal = np.where(flakes > 0.56, 1.25 + 0.35 * lit, metal - 0.12)
    if kind == "petal":
        petals = np.cos(rng.integers(3, 7) * (t - rng.uniform(0, np.pi)))
        metal += 0.35 * np.maximum(petals, 0) * (0.6 + 0.4 * lit)
    inRim = smooth(rim + 0.012, rim - 0.012, r)
    F = F * (1 - inRim) + metal * inRim

    # Lip: the edge of the core catches the light, a dark crescent opposite.
    lipWidth = rng.uniform(0.08, 0.16)
    lip = smooth(1 + lipWidth, 1 + lipWidth * 0.3, rho) * smooth(0.97, 1.0, rho)
    lipF = 1.0 + 0.75 * lit + 0.25 * (grain - 0.5)
    F = F * (1 - lip) + lipF * lip

    # Core: black, its far wall faintly lit.
    wall = 0.02 + 0.2 * smooth(0.7, 1.0, rho) * np.maximum(-lit, 0)
    inCore = smooth(1.0 + 0.02, 1.0 - 0.02, rho)
    F = F * (1 - inCore) + wall * inCore

    # Nothing reaches the cell's edge.
    window = smooth(0.97, 0.82, np.hypot(u0, v0))
    F = 1 + (np.clip(F, 0, 1.9) - 1) * window
    return F


def atlas(seed):
    rng = np.random.default_rng(seed)
    size = CELL * SUPER
    sheet = np.ones((GRID * CELL, GRID * CELL))
    for n in range(GRID * GRID):
        F = hole(rng, size).reshape(CELL, SUPER, CELL, SUPER).mean(axis=(1, 3))
        row, column = divmod(n, GRID)
        sheet[row * CELL:(row + 1) * CELL, column * CELL:(column + 1) * CELL] = F
    return sheet


def encode(F):
    """RGBA texels: alpha = 1 - F, rgb = F - 1, both in linear light."""
    light = np.clip(F, 0, 2) ** GAMMA
    alpha = np.clip(1 - light, 0, 1)
    lit = np.clip(light - 1, 0, 1)
    rgba = np.stack([lit, lit, lit, alpha], axis=-1)
    return (rgba * 255 + 0.5).astype(np.uint8)


def preview(rgba, path):
    """The first 16 holes on sand, metal, a green hull and snow."""
    texel = rgba.astype(np.float64) / 255
    part = texel[:4 * CELL, :4 * CELL]
    tiles = []
    for surface in ((107, 85, 56), (92, 96, 102), (60, 78, 48), (214, 220, 226)):
        base = (np.array(surface) / 255.0) ** GAMMA
        factor = 1 + part[..., :3] - part[..., 3:4]
        shown = np.clip(base * factor, 0, 1) ** (1 / GAMMA)
        tiles.append((shown * 255 + 0.5).astype(np.uint8))
    Image.fromarray(np.concatenate(tiles, axis=1)).save(path)


def main():
    root = Path(__file__).resolve().parents[1]
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--png", type=Path, default=root / "build/holes/vrv_holes.png")
    parser.add_argument("--dds-dir", type=Path, default=root / "mod/Data")
    parser.add_argument("--preview", type=Path, default=root / "build/holes/preview.png")
    parser.add_argument("--texconv", type=Path, default=root.parent / "tools/DirectXTex/texconv.exe")
    parser.add_argument("--no-dds", action="store_true")
    args = parser.parse_args()
    rgba = encode(atlas(SEED))
    args.png.parent.mkdir(parents=True, exist_ok=True)
    Image.fromarray(rgba, "RGBA").save(args.png)
    if args.preview:
        args.preview.parent.mkdir(parents=True, exist_ok=True)
        preview(rgba, args.preview)
    if not args.no_dds:
        texconv = args.texconv if args.texconv.exists() else root / "tools/DirectXTex/texconv.exe"
        args.dds_dir.mkdir(parents=True, exist_ok=True)
        # BC3: alpha carries the darkening at 8 bits; full mip chain.
        subprocess.run([str(texconv), "-nologo", "-y", "-f", "BC3_UNORM", "-m", "0",
                        "-o", str(args.dds_dir), str(args.png)], check=True)
    print("holes atlas", args.png, "%dx%d" % (rgba.shape[1], rgba.shape[0]))


if __name__ == "__main__":
    main()
