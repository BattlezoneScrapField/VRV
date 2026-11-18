#!/usr/bin/env python3
"""Make VRV's ground decal atlas (T-832) from the owner's pictures
media/decals/SCORCH1..3.png, GARGSTOMP.png and BIGBLOOD1..2.png.

Every picture is one colour (near black scorch, black crack, dark red blood)
whose look lies in its alpha. The atlas keeps only that alpha, premultiplied
white (rgb = alpha = A, linear UNORM): the host tints it with the pass colour
and draws it with the multiply blend (dstcolor / invsrcalpha), so the ground
becomes ground x lerp(1, tone, A x fade) and keeps its own colour, as the
holes do (T-827).

The pictures' borders are not clear (alpha up to 0.7 at the edge): a round
window fades each to nothing before its cell's edge, so no square shows.

Cells, 4 x 2 of 256 px (1024 x 512, BC3 UNORM with mips), in
CombatVisualGeometry.h kDECAL_* order:
  0 SCORCH1, 1 SCORCH2, 2 SCORCH3, 3 GARGSTOMP, 4 BIGBLOOD1, 5 BIGBLOOD2,
  6 and 7 empty.

Usage: python New-DecalAtlas.py [--source dir] [--dds-dir mod/Data] [--png-dir build/decals]
"""
import argparse
import subprocess
from pathlib import Path

import numpy as np
from PIL import Image

CELL = 256
COLUMNS, ROWS = 4, 2
MARGIN = 8  # empty texels around each picture, against bleeding in the mips
NAMES = ["SCORCH1", "SCORCH2", "SCORCH3", "GARGSTOMP", "BIGBLOOD1", "BIGBLOOD2"]


def smooth(edge0, edge1, x):
    t = np.clip((x - edge0) / (edge1 - edge0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def cell(path):
    """The picture's alpha on a CELL x CELL grid, faded before the edge."""
    picture = Image.open(path).convert("RGBA")
    inner = CELL - 2 * MARGIN
    alpha = picture.getchannel("A").resize((inner, inner), Image.LANCZOS)
    a = np.zeros((CELL, CELL))
    a[MARGIN:MARGIN + inner, MARGIN:MARGIN + inner] = np.asarray(alpha, dtype=np.float64) / 255
    g = (np.indices((CELL, CELL)) + 0.5) / CELL * 2 - 1
    a *= smooth(1.0, 0.8, np.hypot(g[0], g[1]) * CELL / inner)
    return np.clip(a, 0, 1)


def main():
    root = Path(__file__).resolve().parents[1]
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--source", type=Path, default=root / "media/decals")
    parser.add_argument("--png-dir", type=Path, default=root / "build/decals")
    parser.add_argument("--dds-dir", type=Path, default=root / "mod/Data")
    parser.add_argument("--texconv", type=Path, default=root.parent / "tools/DirectXTex/texconv.exe")
    parser.add_argument("--no-dds", action="store_true")
    args = parser.parse_args()
    sheet = np.zeros((ROWS * CELL, COLUMNS * CELL))
    for n, name in enumerate(NAMES):
        path = args.source / (name + ".png")
        if not path.exists():
            raise SystemExit("missing %s" % path)
        a = cell(path)
        row, column = divmod(n, COLUMNS)
        sheet[row * CELL:(row + 1) * CELL, column * CELL:(column + 1) * CELL] = a
        print("%s: cell %d, mean alpha %.3f, peak %.3f" % (name, n, a.mean(), a.max()))
    texels = (np.clip(sheet, 0, 1) * 255 + 0.5).astype(np.uint8)
    rgba = np.stack([texels, texels, texels, texels], axis=-1)
    args.png_dir.mkdir(parents=True, exist_ok=True)
    png = args.png_dir / "vrv_decals.png"
    Image.fromarray(rgba, "RGBA").save(png)
    # A preview: each decal on four ground colours, as the multiply blend draws it.
    rows = []
    for ground, tone in (((120, 104, 80), (0.0, 0.0, 0.0)), ((70, 92, 52), (0.0, 0.0, 0.0)),
                         ((120, 104, 80), (0.45, 0.03, 0.02)), ((150, 150, 156), (0.45, 0.03, 0.02))):
        base = (np.array(ground) / 255.0) ** 2.2
        a = sheet[..., None] * 0.85
        shown = base * (1 - a + a * np.array(tone))
        rows.append(np.clip(shown, 0, 1) ** (1 / 2.2))
    preview = (np.concatenate(rows, axis=0) * 255 + 0.5).astype(np.uint8)
    Image.fromarray(preview).resize((preview.shape[1] // 2, preview.shape[0] // 2), Image.LANCZOS).save(args.png_dir / "decals_preview.png")
    if not args.no_dds:
        texconv = args.texconv if args.texconv.exists() else root / "tools/DirectXTex/texconv.exe"
        args.dds_dir.mkdir(parents=True, exist_ok=True)
        subprocess.run([str(texconv), "-nologo", "-y", "-f", "BC3_UNORM", "-m", "0", "-o", str(args.dds_dir), str(png)], check=True)
    print("decal atlas", png)


if __name__ == "__main__":
    main()
