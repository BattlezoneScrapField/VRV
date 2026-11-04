"""Collect supplied native bitmap fonts into a bounded, deduplicated library.

Uses only Python's standard library and the Windows Compression API. Original
files are read only. Each VFZ1 member contains exact BMF/BM2 bytes, bounded
lengths and their SHA-256; the game verifies the digest after decompression.
"""
from __future__ import annotations

import argparse
import ctypes
from ctypes import wintypes
from dataclasses import dataclass
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import tempfile

METRICS_BYTES = 256 + 256 * 256
MAX_FONT_BYTES = 16 * 1024 * 1024
HEADER = struct.Struct("<4sIII32s")
ALGORITHM = 4  # XPRESS_HUFF, buffer mode (no COMPRESS_RAW).


def validate_font(data: bytes, metrics: bytes) -> None:
    if not 8 <= len(data) <= MAX_FONT_BYTES or data[:4] != b"FONT":
        raise ValueError("missing or oversized FONT payload")
    count, height, ascent, descent = data[4:8]
    if not count or not height or ascent > height or descent > height:
        raise ValueError("invalid font metrics")
    if len(metrics) != METRICS_BYTES:
        raise ValueError("incomplete BM2 left offsets/kerning")
    at = 8 + count * 6
    if at > len(data):
        raise ValueError("truncated glyph table")
    seen: set[int] = set()
    for i in range(count):
        code, advance, x, y, right, bottom = data[8 + i * 6:14 + i * 6]
        if code in seen or right < x or bottom < y or at + 2 > len(data):
            raise ValueError("invalid glyph rectangle, ID or payload")
        seen.add(code)
        left = struct.unpack_from("b", metrics, code)[0]
        if advance + left < 0:
            raise ValueError("negative effective advance")
        width, rows = data[at:at + 2]
        at += 2
        if right - x != width or bottom - y != rows:
            raise ValueError("glyph rectangle disagrees with pixels")
        at += width * rows
        if at > len(data):
            raise ValueError("truncated glyph pixels")
    if at != len(data):
        raise ValueError("trailing bytes")


class Codec:
    def __init__(self) -> None:
        if os.name != "nt":
            raise RuntimeError("VFZ1 generation requires the Windows Compression API")
        self.api = ctypes.WinDLL("cabinet", use_last_error=True)
        for name in ("CreateCompressor", "CreateDecompressor"):
            call = getattr(self.api, name)
            call.argtypes = [wintypes.DWORD, ctypes.c_void_p, ctypes.POINTER(ctypes.c_void_p)]
            call.restype = wintypes.BOOL
        for name in ("Compress", "Decompress"):
            call = getattr(self.api, name)
            call.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_size_t,
                             ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t)]
            call.restype = wintypes.BOOL
        for name in ("CloseCompressor", "CloseDecompressor"):
            call = getattr(self.api, name)
            call.argtypes = [ctypes.c_void_p]
            call.restype = wintypes.BOOL

    def transform(self, source: bytes, expected: int | None = None) -> bytes:
        decode = expected is not None
        create = self.api.CreateDecompressor if decode else self.api.CreateCompressor
        close = self.api.CloseDecompressor if decode else self.api.CloseCompressor
        run = self.api.Decompress if decode else self.api.Compress
        handle = ctypes.c_void_p()
        if not create(ALGORITHM, None, ctypes.byref(handle)):
            raise ctypes.WinError(ctypes.get_last_error())
        try:
            data = ctypes.create_string_buffer(source)
            size = ctypes.c_size_t()
            if expected is None:
                result = run(handle, data, len(source), None, 0, ctypes.byref(size))
                if result or ctypes.get_last_error() != 122 or not 0 < size.value <= MAX_FONT_BYTES + METRICS_BYTES + 1024 * 1024:
                    raise ValueError("unexpected compression allocation response")
                capacity = size.value
            else:
                capacity = expected
            target = ctypes.create_string_buffer(capacity)
            if not run(handle, data, len(source), target, capacity, ctypes.byref(size)):
                raise ctypes.WinError(ctypes.get_last_error())
            if size.value > capacity or (decode and size.value != expected):
                raise ValueError("codec returned the wrong length")
            return target.raw[:size.value]
        finally:
            close(handle)

    def unpack(self, bundle: bytes) -> tuple[bytes, bytes]:
        if len(bundle) < HEADER.size:
            raise ValueError("truncated VFZ1 header")
        magic, font_size, metrics_size, packed_size, digest = HEADER.unpack_from(bundle)
        if magic != b"VFZ1" or not 8 <= font_size <= MAX_FONT_BYTES or metrics_size != METRICS_BYTES or packed_size != len(bundle) - HEADER.size:
            raise ValueError("invalid VFZ1 lengths")
        raw = self.transform(bundle[HEADER.size:], font_size + metrics_size)
        if hashlib.sha256(raw).digest() != digest:
            raise ValueError("VFZ1 checksum mismatch")
        font, metrics = raw[:font_size], raw[font_size:]
        validate_font(font, metrics)
        return font, metrics

    def pack(self, font: bytes, metrics: bytes) -> bytes:
        validate_font(font, metrics)
        raw = font + metrics
        packed = self.transform(raw)
        result = HEADER.pack(b"VFZ1", len(font), len(metrics), len(packed), hashlib.sha256(raw).digest()) + packed
        if self.unpack(result) != (font, metrics):
            raise ValueError("compressed font failed exact round-trip")
        return result


def replace_file(path: Path, data: bytes) -> None:
    if path.is_symlink():
        raise ValueError(f"refusing linked output: {path}")
    if path.is_file() and path.read_bytes() == data:
        return
    descriptor, temporary = tempfile.mkstemp(prefix=".font-stage-", dir=path.parent)
    try:
        with os.fdopen(descriptor, "wb") as stream:
            stream.write(data)
            stream.flush()
            os.fsync(stream.fileno())
        os.replace(temporary, path)
    finally:
        if os.path.exists(temporary):
            os.unlink(temporary)


@dataclass
class SourceFamily:
    name: str
    root: Path
    label: str
    prefix: str = ""
    # Stock and BZ1 fonts are already installed: rows name them, no copies.
    reference: str = ""


def family_label(name: str) -> str:
    """Readable menu label; the source directory stays in the manifest."""
    if name == "interface":
        return "Supplied original"
    stem = name.removeprefix("interface_")
    backup = re.fullmatch(r"backup_(.+)_(\d{6,})", stem)
    label = (backup[1] if backup else stem).replace("_", " ").strip() or stem
    return f"{label} (backup {backup[2]})" if backup else label


def build(source: Path, stock: Path, bz1: Path, output: Path) -> dict:
    source, stock, bz1 = (path.resolve(strict=True) for path in (source, stock, bz1))
    output = output.absolute()
    if any(parent.is_symlink() for parent in (output, *output.parents)):
        raise ValueError("linked output ancestors are not allowed")
    for root in (source, stock, bz1):
        if output == root or output in root.parents or root in output.parents:
            raise ValueError("input and output trees must be disjoint")
    if output.exists() and any(output.iterdir()) and not (output / "vrv_fonts.sources.json").is_file():
        raise ValueError("nonempty output lacks its producer manifest")
    if (output / "vrv_fonts.sources.json").exists():
        manifest = json.loads((output / "vrv_fonts.sources.json").read_text(encoding="utf-8"))
        if manifest.get("schema") != "vrv-font-library-1":
            raise ValueError("output producer manifest has an unsupported schema")
    output.mkdir(parents=True, exist_ok=True)
    if not (output / "vrv_fonts.sources.json").exists():
        replace_file(output / "vrv_fonts.sources.json", b'{"schema":"vrv-font-library-1","state":"building"}\n')
    codec = Codec()
    inputs = [SourceFamily("stock", stock, "Stock game", reference="S"),
              SourceFamily("bz1", bz1, "BZ1 UI", "vac34_ex_bzui_", reference="R")]
    inputs += [SourceFamily(path.name, path, family_label(path.name))
               for path in sorted(source.glob("interface*")) if path.is_dir() and not path.is_symlink()]
    families: dict[str, dict] = {}
    assets: dict[str, dict] = {}
    rejected: list[dict] = []
    unpaired: list[dict] = []
    references: dict[tuple[str, str, int], str] = {}
    for family in inputs:
        entries: dict[tuple[str, int], str] = {}
        origins: dict[tuple[str, int], str] = {}
        pattern = family.prefix + "*.bmf"
        for path in sorted(family.root.rglob(pattern)):
            if path.is_symlink():
                rejected.append({"source": family.name, "file": path.relative_to(family.root).as_posix(), "reason": "linked input"})
                continue
            relative = path.relative_to(family.root).as_posix()
            try:
                font = path.read_bytes()
                pair = path.with_suffix(".bm2")
                metrics = pair.read_bytes() if pair.is_file() and not pair.is_symlink() else bytes(METRICS_BYTES)
                validate_font(font, metrics)
                stem = path.stem.lower().removeprefix(family.prefix)
                match = re.fullmatch(r"([a-z0-9_]+)_(\d{1,3})", stem)
                face, size = (match[1], int(match[2])) if match else (stem + "_legacy", int(font[5]))
                if not re.fullmatch(r"[a-z0-9_]{1,48}", face) or not 1 <= size <= 255:
                    raise ValueError("unsupported face name or nominal size")
                digest = hashlib.sha256(font + metrics).hexdigest()
                key = (face, size)
                if key in entries and entries[key] != digest:
                    raise ValueError("conflicting native face/size in one source family")
                if family.reference:
                    # Installed resource: the stock path under bz2r_res, or the
                    # BZ1 extra's own resource name. A missing BM2 reads as zero
                    # offsets/kerning in the game too (recorded below).
                    entries[key], origins[key] = digest, relative
                    if not pair.is_file():
                        unpaired.append({"source": family.name, "file": relative, "metrics": "installed without BM2; read as zero left-offset/kerning"})
                    references[(family.name, face, size)] = ("interface/" + relative) if family.reference == "S" else path.name
                    continue
                entries[key], origins[key] = digest, relative
                name = "vrv_f_" + digest[:24] + ".vfz"
                if digest not in assets:
                    target = output / name
                    if target.is_symlink():
                        raise RuntimeError(f"linked producer asset: {target}")
                    bundle = None
                    if target.is_file():
                        try:
                            previous = target.read_bytes()
                            if codec.unpack(previous) == (font, metrics):
                                bundle = previous
                        except (ValueError, OSError):
                            pass
                    if bundle is None:
                        bundle = codec.pack(font, metrics)
                        replace_file(target, bundle)
                    assets[digest] = {"file": name, "sha256": digest, "packed_bytes": len(bundle), "font_bytes": len(font), "metrics_bytes": len(metrics)}
                if not pair.is_file():
                    unpaired.append({"source": family.name, "file": relative, "metrics": "explicit zero left-offset/kerning sidecar synthesized"})
            except (ValueError, OSError) as error:
                rejected.append({"source": family.name, "file": relative, "reason": str(error)})
        if not entries:
            rejected.append({"source": family.name, "file": "", "reason": "no admitted native font payload"})
            continue
        signature = hashlib.sha256(json.dumps(sorted((face, size, digest) for (face, size), digest in entries.items()), separators=(",", ":")).encode()).hexdigest()
        identity = family.name if family.name in ("stock", "bz1") else "f_" + signature[:20]
        aliases = {"source": family.name, "files": [{"face": face, "size": size, "path": origins[(face, size)]} for face, size in sorted(entries)]}
        if identity in families:
            families[identity]["aliases"].append(aliases)
        else:
            families[identity] = {"id": identity, "label": family.label.replace("\t", " ").replace("\n", " "),
                                  "signature": signature, "aliases": [aliases], "entries": entries}
        print(f"font source: {family.name}: {len(entries)} admitted", flush=True)
    rows = ["VRV-FONTS 2"]
    published = []

    def order(item):
        identity, family = item
        fixed = ("stock", "bz1")
        return (fixed.index(identity) if identity in fixed else 2, "(backup" in family["label"], family["label"].lower(), identity)
    for identity, family in sorted(families.items(), key=order):
        rows.append("\t".join(("F", identity, family["label"])))
        for (face, size), digest in sorted(family["entries"].items()):
            if (identity, face, size) in references:
                kind = "S" if identity == "stock" else "R"
                rows.append("\t".join((kind, identity, face, str(size), references[(identity, face, size)])))
            else:
                rows.append("\t".join(("P", identity, face, str(size), assets[digest]["file"])))
        published.append({key: value for key, value in family.items() if key != "entries"})
    # Remove only this producer's stale members (exact owned name pattern).
    wanted = {value["file"] for value in assets.values()}
    for stale in sorted(output.glob("vrv_f_*.vfz")):
        if re.fullmatch(r"vrv_f_[0-9a-f]{24}\.vfz", stale.name) and stale.name not in wanted and not stale.is_symlink():
            stale.unlink()
    manifest = {"schema": "vrv-font-library-1", "state": "ready", "families": published, "assets": list(assets.values()), "rejected": rejected, "synthesized_metrics": unpaired}
    replace_file(output / "vrv_fonts.list", ("\n".join(rows) + "\n").encode("utf-8"))
    replace_file(output / "vrv_fonts.sources.json", (json.dumps(manifest, ensure_ascii=False, indent=2) + "\n").encode("utf-8"))
    return {"sources": len(inputs), "families": len(families), "assets": len(assets), "packed_bytes": sum(value["packed_bytes"] for value in assets.values()), "rejected": len(rejected), "synthesized_metrics": len(unpaired)}


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--stock", type=Path, required=True)
    parser.add_argument("--bz1", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    print(json.dumps(build(args.source, args.stock, args.bz1, args.output), indent=2), flush=True)


if __name__ == "__main__":
    main()
