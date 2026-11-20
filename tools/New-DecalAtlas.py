#!/usr/bin/env python3
"""Make VRV's ground decal atlas (T-832) from the owner's pictures
media/decals/SCORCH1..3.png, GARGSTOMP.png and BIGBLOOD1..2.png.

Every picture is one colour (near black scorch, black crack, dark red blood)
whose look lies in its alpha. The atlas keeps only that alpha on straight white
(rgb = 1, alpha = A, linear UNORM): the host tints it with linear RGB + alpha
and draws it with standard alpha blend (srcalpha / invsrcalpha), so the ground
becomes lerp(ground, tone, A x fade) and the DX11 pixel shader fades the decal
into distance fog identically to the terrain, with no bright fog halos and full
support for dark, coloured, or white blood.

The pictures' borders are not clear (alpha up to 0.7 at the edge): a round
window fades each to nothing before its cell's edge, so no square shows.

Cells, 4 x 4 of 256 px (1024 x 1024, BC3 UNORM with mips), in
CombatVisualGeometry.h kDECAL_* order:
  0 SCORCH1, 1 SCORCH2, 2 SCORCH3, 3 GARGSTOMP, 4 BIGBLOOD1, 5 BIGBLOOD2,
  6..13 BLOOD1..BLOOD8, 14 and 15 empty.

Usage: python New-DecalAtlas.py [--source dir] [--dds-dir mod/Data] [--png-dir build/decals]
"""
import argparse
import math
import struct
import subprocess
import zlib
from pathlib import Path

try:
    import numpy as np
    from PIL import Image
    HAS_NUMPY_PIL = True
except ImportError:
    HAS_NUMPY_PIL = False

CELL = 256
COLUMNS, ROWS = 4, 4
MARGIN = 8  # empty texels around each picture, against bleeding in the mips
NAMES = [
    "SCORCH1", "SCORCH2", "SCORCH3", "GARGSTOMP", "BIGBLOOD1", "BIGBLOOD2",
    "BLOOD1", "BLOOD2", "BLOOD3", "BLOOD4", "BLOOD5", "BLOOD6", "BLOOD7", "BLOOD8",
]


def _read_png_alpha(path: Path):
    data = path.read_bytes()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"not a PNG: {path}")
    pos = 8
    w = h = 0
    idat = bytearray()
    while pos < len(data):
        length, ctype = struct.unpack(">I4s", data[pos:pos + 8])
        chunk = data[pos + 8:pos + 8 + length]
        pos += 12 + length
        if ctype == b"IHDR":
            w, h, depth, ctype_id, _, _, _ = struct.unpack(">IIBBBBB", chunk)
            if depth != 8 or ctype_id != 6:
                raise ValueError(f"expected 8-bit RGBA PNG: {path}")
        elif ctype == b"IDAT":
            idat.extend(chunk)
        elif ctype == b"IEND":
            break
    raw = zlib.decompress(bytes(idat))
    stride = w * 4
    prev = bytearray(stride)
    alpha = []
    idx = 0
    for _ in range(h):
        f = raw[idx]
        idx += 1
        row = bytearray(raw[idx:idx + stride])
        idx += stride
        if f == 1:
            for i in range(4, stride):
                row[i] = (row[i] + row[i - 4]) & 0xFF
        elif f == 2:
            for i in range(stride):
                row[i] = (row[i] + prev[i]) & 0xFF
        elif f == 3:
            for i in range(stride):
                a = row[i - 4] if i >= 4 else 0
                row[i] = (row[i] + ((a + prev[i]) >> 1)) & 0xFF
        elif f == 4:
            for i in range(stride):
                a = row[i - 4] if i >= 4 else 0
                b = prev[i]
                c = prev[i - 4] if i >= 4 else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                row[i] = (row[i] + pr) & 0xFF
        prev = row
        alpha.append([row[i] / 255.0 for i in range(3, stride, 4)])
    return w, h, alpha


def _write_png(path: Path, width: int, height: int, channels: int, rows_bytes):
    def chunk(tag: bytes, payload: bytes) -> bytes:
        return struct.pack(">I", len(payload)) + tag + payload + struct.pack(">I", zlib.crc32(tag + payload) & 0xFFFFFFFF)

    ctype = 6 if channels == 4 else 2
    ihdr = struct.pack(">IIBBBBB", width, height, 8, ctype, 0, 0, 0)
    raw = b"".join(b"\x00" + r for r in rows_bytes)
    out = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b"")
    path.write_bytes(out)


def _lanczos3(x: float) -> float:
    ax = abs(x)
    if ax < 1e-7:
        return 1.0
    if ax >= 3.0:
        return 0.0
    px = math.pi * x
    return (math.sin(px) / px) * (math.sin(px / 3.0) / (px / 3.0))


def _resample_weights(src_n: int, dst_n: int):
    scale = src_n / dst_n
    support = 3.0 * max(1.0, scale)
    inv_scale = 1.0 / max(1.0, scale)
    table = []
    for d in range(dst_n):
        center = (d + 0.5) * scale - 0.5
        lo = max(0, int(math.floor(center - support)))
        hi = min(src_n - 1, int(math.ceil(center + support)))
        ws = []
        total = 0.0
        for s in range(lo, hi + 1):
            w = _lanczos3((s - center) * inv_scale)
            if w != 0.0:
                ws.append((s, w))
                total += w
        if total != 0.0:
            ws = [(s, w / total) for s, w in ws]
        table.append(ws)
    return table


def _smooth_scalar(edge0: float, edge1: float, x: float) -> float:
    t = max(0.0, min(1.0, (x - edge0) / (edge1 - edge0)))
    return t * t * (3.0 - 2.0 * t)


def smooth(edge0, edge1, x):
    t = np.clip((x - edge0) / (edge1 - edge0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def cell(path):
    """The picture's alpha on a CELL x CELL grid, faded before the edge."""
    inner = CELL - 2 * MARGIN
    if HAS_NUMPY_PIL:
        picture = Image.open(path).convert("RGBA")
        alpha = picture.getchannel("A").resize((inner, inner), Image.LANCZOS)
        a = np.zeros((CELL, CELL))
        a[MARGIN:MARGIN + inner, MARGIN:MARGIN + inner] = np.asarray(alpha, dtype=np.float64) / 255
        g = (np.indices((CELL, CELL)) + 0.5) / CELL * 2 - 1
        a *= smooth(1.0, 0.8, np.hypot(g[0], g[1]) * CELL / inner)
        return np.clip(a, 0, 1)
    w, h, src = _read_png_alpha(path)
    wx = _resample_weights(w, inner)
    wy = _resample_weights(h, inner)
    horiz = []
    for y in range(h):
        srow = src[y]
        horiz.append([sum(srow[sx] * weight for sx, weight in wx[dx]) for dx in range(inner)])
    grid = [[0.0] * CELL for _ in range(CELL)]
    for dy in range(inner):
        y_weights = wy[dy]
        gy = ((MARGIN + dy + 0.5) / CELL * 2.0 - 1.0) * CELL / inner
        out_row = grid[MARGIN + dy]
        for dx in range(inner):
            val = sum(horiz[sy][dx] * weight for sy, weight in y_weights)
            val = max(0.0, min(1.0, val))
            gx = ((MARGIN + dx + 0.5) / CELL * 2.0 - 1.0) * CELL / inner
            win = _smooth_scalar(1.0, 0.8, math.hypot(gy, gx))
            out_row[MARGIN + dx] = max(0.0, min(1.0, val * win))
    return grid


def main():
    root = Path(__file__).resolve().parents[1]
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--source", type=Path, default=root / "media/decals")
    parser.add_argument("--png-dir", type=Path, default=root / "build/decals")
    parser.add_argument("--dds-dir", type=Path, default=root / "mod/Data")
    parser.add_argument("--texconv", type=Path, default=root.parent / "tools/DirectXTex/texconv.exe")
    parser.add_argument("--no-dds", action="store_true")
    args = parser.parse_args()
    args.png_dir.mkdir(parents=True, exist_ok=True)
    png = args.png_dir / "vrv_decals.png"
    if HAS_NUMPY_PIL:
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
        white = np.full_like(texels, 255)
        rgba = np.stack([white, white, white, texels], axis=-1)
        Image.fromarray(rgba, "RGBA").save(png)
        rows = []
        for ground, tone in (((120, 104, 80), (0.0, 0.0, 0.0)), ((70, 92, 52), (0.0, 0.0, 0.0)),
                             ((120, 104, 80), (0.143, 0.002, 0.001)), ((150, 150, 156), (0.143, 0.002, 0.001))):
            base = (np.array(ground) / 255.0) ** 2.2
            a = sheet[..., None] * 0.85
            shown = base * (1 - a) + a * np.array(tone)
            rows.append(np.clip(shown, 0, 1) ** (1 / 2.2))
        preview = (np.concatenate(rows, axis=0) * 255 + 0.5).astype(np.uint8)
        Image.fromarray(preview).resize((preview.shape[1] // 2, preview.shape[0] // 2), Image.LANCZOS).save(args.png_dir / "decals_preview.png")
    else:
        full_h = ROWS * CELL
        full_w = COLUMNS * CELL
        sheet = [[0.0] * full_w for _ in range(full_h)]
        for n, name in enumerate(NAMES):
            path = args.source / (name + ".png")
            if not path.exists():
                raise SystemExit("missing %s" % path)
            a = cell(path)
            row, column = divmod(n, COLUMNS)
            y0, x0 = row * CELL, column * CELL
            total = 0.0
            peak = 0.0
            for y in range(CELL):
                arow = a[y]
                srow = sheet[y0 + y]
                for x in range(CELL):
                    v = arow[x]
                    srow[x0 + x] = v
                    total += v
                    if v > peak:
                        peak = v
            print("%s: cell %d, mean alpha %.3f, peak %.3f" % (name, n, total / (CELL * CELL), peak))
        rgba_rows = []
        for y in range(full_h):
            srow = sheet[y]
            buf = bytearray(full_w * 4)
            for x in range(full_w):
                b = int(max(0.0, min(1.0, srow[x])) * 255.0 + 0.5)
                i = x * 4
                buf[i] = 255
                buf[i + 1] = 255
                buf[i + 2] = 255
                buf[i + 3] = b
            rgba_rows.append(bytes(buf))
        _write_png(png, full_w, full_h, 4, rgba_rows)
    if not args.no_dds:
        texconv = args.texconv if args.texconv.exists() else root / "tools/DirectXTex/texconv.exe"
        args.dds_dir.mkdir(parents=True, exist_ok=True)
        subprocess.run([str(texconv), "-nologo", "-y", "-f", "BC3_UNORM", "-m", "0", "-o", str(args.dds_dir), str(png)], check=True)
    print("decal atlas", png)


if __name__ == "__main__":
    main()
