#!/usr/bin/env python3
"""Make VRV's metal bullet-hole atlases (T-833) from the owner's pictures
media/decals/metal/Metal_Hole_01..04.png.

Every picture is a grey dented plate with a hole. A hole on a hull or a
building must take that object's own colour, not lie on it as a grey plate.
So each picture becomes a factor F relative to its own plate: F = 1 where the
plate is plain, below 1 in the hole and the dent's shade, above 1 on the lit
lip. F fades to 1 at the plate's torn edge and before the cell's edge, so no
square and no plate outline shows.

The hole is centred in its cell and scaled so the black core spans 0.3 of the
cell's half side, as in the procedural atlas (vrv_holes.dds): the quad size
per hole radius (CombatVisualGeometry.h kATLAS_QUAD) is the same.

Two atlases, 2 x 2 cells of 512 px, BC3 UNORM with mips:
- vrv_mhole1.dds, the multiply encoding of New-HoleAtlas.py: alpha = 1 - F,
  rgb = F - 1, in linear light (the engine takes UNORM texels as linear).
  Multiply mode: surface x (1 + a x (rgb - alpha)) keeps the surface colour;
  Add and Screen modes add rgb (the lit lip) only. Neutral texel 0 0 0 0.
- vrv_mhole2.dds, the plate as a picture around grey 0.5: rgb = 0.5 x F
  (linear), alpha = the plate's own outline. Alpha mode draws it as a decal;
  Overlay mode (src dstcolor, dst srccolor = 2 x texel x surface) leaves the
  surface where the texel is 0.5. Neutral texel 0.5 0.5 0.5 0.

Usage: python New-MetalHoleAtlas.py [--source dir] [--dds-dir mod/Data] [--png-dir build/holes]
"""
import argparse
import subprocess
from pathlib import Path

import numpy as np
from PIL import Image
from scipy import ndimage

CELL = 512
GRID = 2
GAMMA = 2.2
CORE = 0.15  # the core's radius, as a share of the cell's side
LIFT = 0.5  # how much of the plate's brightening is kept


def smooth(edge0, edge1, x):
    t = np.clip((x - edge0) / (edge1 - edge0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def factor(path):
    """The picture as (F, outline) on a CELL x CELL grid, hole in the middle."""
    rgba = np.asarray(Image.open(path).convert("RGBA"), dtype=np.float64) / 255
    shown = rgba[..., :3] @ np.array([0.2126, 0.7152, 0.0722])  # display-space luminance
    alpha = rgba[..., 3]
    inside = ndimage.binary_erosion(alpha > 0.99, iterations=6)
    plate = np.median(shown[inside])
    # The hole: the largest dark blob well inside the plate.
    dark = inside & (shown < 0.45 * plate)
    dark = ndimage.binary_opening(dark, iterations=2)
    labels, count = ndimage.label(dark)
    if not count:
        raise SystemExit("%s: no dark hole found" % path)
    sizes = ndimage.sum(dark, labels, range(1, count + 1))
    core = labels == (1 + int(np.argmax(sizes)))
    cy, cx = ndimage.center_of_mass(core)
    radius = np.sqrt(core.sum() / np.pi)
    # The plate's own level, without the hole and the dent around it.
    yy, xx = np.indices(shown.shape)
    away = np.hypot(yy - cy, xx - cx) > 2.5 * radius
    level = np.median(shown[inside & away]) if (inside & away).sum() > 100 else plate
    # The plate is lit unevenly (one side dark, one light): divide by its own
    # wide average (normalised convolution, 3 core radii), so only the dent
    # and the hole remain, and the lit side does not become a white crescent.
    weight = ndimage.gaussian_filter(inside.astype(np.float64), sigma=3 * radius)
    wide = ndimage.gaussian_filter(np.where(inside, shown, 0.0), sigma=3 * radius) / np.maximum(weight, 1e-6)
    wide = np.where(weight > 0.05, wide, level)
    F = np.where(alpha > 0, shown / np.maximum(wide, 1e-3), 1.0)
    # Bright lip and scratches stay a hint: half of their lift.
    F = np.where(F > 1, 1 + (F - 1) * LIFT, F)
    # A soft outline: the torn edge of the plate fades in over a few texels.
    soft = ndimage.gaussian_filter(alpha, sigma=radius * 0.12)
    soft = smooth(0.15, 0.85, soft)
    F = 1 + (F - 1) * soft
    # Crop a square around the hole, side = radius / CORE, and resample.
    side = radius / CORE
    scale = side / CELL
    gy, gx = np.indices((CELL, CELL)) + 0.5
    sy = cy + (gy - CELL / 2) * scale
    sx = cx + (gx - CELL / 2) * scale
    coords = np.stack([sy - 0.5, sx - 0.5])
    order = 1 if scale <= 1 else 3
    if scale > 1:  # downscale: prefilter against aliasing
        F = ndimage.gaussian_filter(F, sigma=0.5 * scale)
        soft = ndimage.gaussian_filter(soft, sigma=0.5 * scale)
    Fc = ndimage.map_coordinates(F, coords, order=order, mode="constant", cval=1.0)
    outline = ndimage.map_coordinates(soft, coords, order=order, mode="constant", cval=0.0)
    # Nothing reaches the cell's edge.
    u = (gx / CELL - 0.5) * 2
    v = (gy / CELL - 0.5) * 2
    window = smooth(0.95, 0.6, np.hypot(u, v))
    Fc = 1 + (np.clip(Fc, 0, 1.9) - 1) * window
    outline = np.clip(outline, 0, 1) * window
    return Fc, outline, dict(core=radius, level=level, side=side)


def multiply(F):
    light = np.clip(F, 0, 2) ** GAMMA
    alpha = np.clip(1 - light, 0, 1)
    lit = np.clip(light - 1, 0, 1)
    return np.stack([lit, lit, lit, alpha], axis=-1)


def picture(F, outline):
    grey = np.clip(0.5 * np.clip(F, 0, 2) ** GAMMA, 0, 1)
    grey = 0.5 + (grey - 0.5) * (outline > 0)  # 0.5 wherever there is no plate
    return np.stack([grey, grey, grey, outline], axis=-1)


def sheet(cells):
    out = np.zeros((GRID * CELL, GRID * CELL, 4))
    for n, cell in enumerate(cells):
        row, column = divmod(n, GRID)
        out[row * CELL:(row + 1) * CELL, column * CELL:(column + 1) * CELL] = cell
    return (np.clip(out, 0, 1) * 255 + 0.5).astype(np.uint8)


def preview(one, two, path):
    """Each hole on four hull colours: multiply, alpha, add, screen, overlay."""
    a = one.astype(np.float64) / 255
    b = two.astype(np.float64) / 255
    rows = []
    for surface in ((92, 96, 102), (60, 78, 48), (150, 120, 70), (40, 40, 44)):
        base = (np.array(surface) / 255.0) ** GAMMA
        base = np.broadcast_to(base, a.shape[:2] + (3,))
        modes = [
            base * (1 + a[..., :3] - a[..., 3:4]),
            b[..., :3] * 0.6 * b[..., 3:4] + base * (1 - b[..., 3:4]),
            base + a[..., :3],
            a[..., :3] * (1 - base) + base,
            2 * b[..., :3] * base,
        ]
        rows.append(np.concatenate([np.clip(m, 0, 1) ** (1 / GAMMA) for m in modes], axis=1))
    image = (np.concatenate(rows, axis=0) * 255 + 0.5).astype(np.uint8)
    Image.fromarray(image).resize((image.shape[1] // 4, image.shape[0] // 4), Image.LANCZOS).save(path)


def main():
    root = Path(__file__).resolve().parents[1]
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--source", type=Path, default=root / "media/decals/metal")
    parser.add_argument("--png-dir", type=Path, default=root / "build/holes")
    parser.add_argument("--dds-dir", type=Path, default=root / "mod/Data")
    parser.add_argument("--texconv", type=Path, default=root.parent / "tools/DirectXTex/texconv.exe")
    parser.add_argument("--no-dds", action="store_true")
    args = parser.parse_args()
    pictures = sorted(args.source.glob("Metal_Hole_0[1-4].png"))
    if len(pictures) != GRID * GRID:
        raise SystemExit("need Metal_Hole_01..04.png in %s, found %d" % (args.source, len(pictures)))
    ones, twos = [], []
    for path in pictures:
        F, outline, info = factor(path)
        print("%s: core %.1f px, plate level %.3f, crop %.0f px" % (path.name, info["core"], info["level"], info["side"]))
        ones.append(multiply(F))
        twos.append(picture(F, outline))
    one, two = sheet(ones), sheet(twos)
    args.png_dir.mkdir(parents=True, exist_ok=True)
    pngs = [args.png_dir / "vrv_mhole1.png", args.png_dir / "vrv_mhole2.png"]
    Image.fromarray(one, "RGBA").save(pngs[0])
    Image.fromarray(two, "RGBA").save(pngs[1])
    preview(one, two, args.png_dir / "metal_preview.png")
    if not args.no_dds:
        texconv = args.texconv if args.texconv.exists() else root / "tools/DirectXTex/texconv.exe"
        args.dds_dir.mkdir(parents=True, exist_ok=True)
        for png in pngs:
            subprocess.run([str(texconv), "-nologo", "-y", "-f", "BC3_UNORM", "-m", "0", "-o", str(args.dds_dir), str(png)], check=True)
    print("metal hole atlases", ", ".join(str(p) for p in pngs))


if __name__ == "__main__":
    main()
