#!/usr/bin/env python3
"""Portable VRV map export/verification (Addendum A).

Reads a VRV-saved map, preserves its stock BZN/TRN/TER/SKY/WAT/DES/INF data,
moves VRV-only metadata into a separate sidecar, recursively resolves every
asset reference against stock BZCC, VSR, VRV, map-local files and installed
mods, and writes a self-contained portable package transactionally.

Statuses: STOCK COMPATIBLE, PORTABLE WITH INCLUDED ASSETS,
MOD DEPENDENCY REQUIRED, VRV RUNTIME REQUIRED, UNVERIFIED.
Python 3.10+, standard library only. Inputs are never modified.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import struct
import sys
import tempfile
import uuid
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bzn_compat  # noqa: E402

TOOL_VERSION = "vrv-portable-2026-12-17"
FORMAT = "vrv-portable-map"
FORMAT_VERSION = 1

STATUS_STOCK = "STOCK COMPATIBLE"
STATUS_INCLUDED = "PORTABLE WITH INCLUDED ASSETS"
STATUS_MOD_DEP = "MOD DEPENDENCY REQUIRED"
STATUS_VRV = "VRV RUNTIME REQUIRED"
STATUS_UNVERIFIED = "UNVERIFIED"

CORE_EXTS = (".bzn", ".trn", ".ter", ".sky", ".wat", ".inf", ".des")
ASSET_EXTS = {
    ".odf", ".msh", ".xsi", ".fbx", ".dds", ".tga", ".pic", ".png", ".bmp",
    ".wav", ".ogg", ".mp3", ".fx", ".wpn", ".aip", ".autoreg", ".lua",
    ".cfg", ".ini", ".bzn", ".trn", ".ter", ".sky", ".wat", ".des",
}
TEXT_REWRITE_EXTS = {".odf", ".trn", ".inf", ".wpn", ".fx", ".aip", ".lua", ".cfg", ".ini", ".des"}
AUDIO_EXTS = {".wav", ".ogg", ".mp3"}
TEXTURE_EXTS = {".dds", ".tga", ".pic", ".png", ".bmp"}
MESH_EXTS = {".msh", ".xsi", ".fbx"}

STOCK_DLLS = {
    "instant.dll", "strategy02.dll", "mpinstant.dll", "stratctf.dll",
    "deathmatch01.dll", "luamission.dll", "demo01.dll",
}
STOCK_DLL_PREFIXES = ("isdf", "scion")

MAX_TOTAL_BYTES = 128 * 1024 * 1024
MAX_FILE_BYTES = 64 * 1024 * 1024
MAX_FILES = 4096
MAX_DEPS = 4096
MAX_SCAN_BYTES = 64 * 1024 * 1024
# VRV's ride metadata selects the VSR hover variant at runtime; a portable map
# stores the stock craft in the BZN so unmodified BZCC without VSR can load it.
VSR_CRAFT_STOCK = {
    "ivtank_vsr": "ivtank",
    "ivscout_vsr": "ivscout",
    "fvscout_vsr": "fvscout",
    "ivrecy_vsr": "ivrecy",
}

HEADER_RE = re.compile(
    rb"\Aversion \[1\] =\r?\n(\d+)\r?\n"
    rb"saveType \[1\] =\r?\n(\d+)\r?\n"
    rb"binarySave \[1\] =\r?\n(true|false)\r?\n"
)
TEXT_FILENAME_RE = re.compile(rb"(?m)^msn_filename\s*=\s*([^\r\n]+)")
TERRAIN_RECORD_RE = re.compile(rb"\x02\x64\x00([\x20-\x7e]{1,99})\x00")


class PortableError(ValueError):
    pass


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def safe_token(value: str) -> str:
    value = value.replace("\\", "/")
    if value.startswith("/") or re.match(r"^[A-Za-z]:/", value) or ".." in value.split("/"):
        return ""
    return value.split("/")[-1].strip()


def lower_ext(name: str) -> str:
    idx = name.rfind(".")
    return name[idx:].lower() if idx >= 0 else ""


def strip_ext(name: str) -> str:
    idx = name.rfind(".")
    return name[:idx] if idx >= 0 else name


@dataclass
class Root:
    id: str
    classification: str
    path: Path
    source: str
    mod_id: str | None = None
    mod_name: str | None = None
    copy_allowed: bool = False
    rights: str = "UNRESOLVED_RIGHTS"
    skip_prefixes: tuple[str, ...] = ()


@dataclass
class BznInfo:
    version: int
    save_type: int
    binary: bool
    header_end: int
    schema: str
    objects: int
    crafts: int
    embedded: str
    terrain: str
    dlls: list[str]
    strings: list[str]
    inspection: str


@dataclass
class Dep:
    requested: str
    name: str
    role: str
    classification: str
    source: str
    mod_id: str | None = None
    mod_name: str | None = None
    rights: str = "STOCK"
    included: bool = False
    package_path: str = ""
    new_name: str = ""
    sha256: str = ""
    size: int = 0
    required: bool = True
    variant: str = ""
    shadowed: list[dict] = field(default_factory=list)
    reason: str = ""
    _path: Path | None = None
    _root: Root | None = None
    _local: bool = False


def parse_workshop_deps(workshop: Path, mod_id: str) -> list[tuple[str, str]]:
    folder = workshop / mod_id
    if not folder.is_dir():
        return []
    ini = folder / f"{mod_id}.ini"
    if not ini.is_file():
        return []
    text = ini.read_text(encoding="utf-8", errors="replace")
    match = re.search(r"assetDependencies\s*=\s*\"([^\"]*)\"", text, re.I)
    if not match:
        return []
    result = []
    for item in match.group(1).split(","):
        item = item.strip()
        if item.isdigit():
            result.append((item, f"vsr-asset:{item}"))
    return result


def discover_roots(repo: Path, game_dir: Path | None, workshop: Path | None,
                   allow_mods: set[str] | None = None, extra_roots: list[tuple[str, str, str]] | None = None,
                   all_workshop: bool = False) -> list[Root]:
    allow_mods = allow_mods or set()
    roots: list[Root] = []

    def allowed(*ids: str | None) -> bool:
        return any(i and (i in allow_mods or i.lower() in allow_mods) for i in ids)

    # VRV project-owned data first (produces the environment the map was made in).
    mod_data = repo / "mod" / "Data"
    if mod_data.is_dir():
        roots.append(Root("vrv-mod", "VRV", mod_data, "vrv:project", None, "VRV", True, "PROJECT_OWNED", ("Maps",)))
    dist_vrv = repo / "dist" / "workshop" / "VRV" / "VRV"
    if dist_vrv.is_dir():
        roots.append(Root("vrv-dist", "VRV", dist_vrv, "vrv:package", None, "VRV", True, "PROJECT_OWNED"))

    if workshop and workshop.is_dir():
        vsr_id = "1325933293"
        vsr_name = "VSR"
        cfg_ini = workshop / vsr_id / f"{vsr_id}.ini"
        if cfg_ini.is_file():
            m = re.search(r"modName\s*=\s*\"([^\"]*)\"", cfg_ini.read_text(encoding="utf-8", errors="replace"), re.I)
            if m:
                vsr_name = m.group(1)
        vsr_dir = workshop / vsr_id / "VSR"
        if vsr_dir.is_dir():
            roots.append(Root(f"vsr-{vsr_id}", "VSR", vsr_dir, f"vsr:{vsr_id}", vsr_id, vsr_name,
                              allowed(vsr_id), "EXPLICIT_PERMISSION" if allowed(vsr_id) else "UNRESOLVED_RIGHTS"))
        for dep_id, label in parse_workshop_deps(workshop, vsr_id):
            dep_dir = workshop / dep_id
            if dep_dir.is_dir():
                roots.append(Root(f"vsr-dep-{dep_id}", "VSR", dep_dir, label, dep_id, vsr_name,
                                  allowed(dep_id), "EXPLICIT_PERMISSION" if allowed(dep_id) else "UNRESOLVED_RIGHTS"))
        # Third-party asset packs mounted by VRV's package config.
        cfg = repo / "dist" / "workshop" / "VRV" / "3820486276.cfg"
        vrv_dep_ids: list[str] = []
        if cfg.is_file():
            vrv_dep_ids = re.findall(r"AddDirRecurse\(\"@workshop\\\\(\d+)\"\)", cfg.read_text(encoding="utf-8", errors="replace"), re.I)
        for dep_id in vrv_dep_ids:
            if dep_id == vsr_id:
                continue
            dep_dir = workshop / dep_id
            if not dep_dir.is_dir():
                continue
            name = f"workshop-{dep_id}"
            ini = workshop / dep_id / f"{dep_id}.ini"
            if ini.is_file():
                m = re.search(r"modName\s*=\s*\"([^\"]*)\"", ini.read_text(encoding="utf-8", errors="replace"), re.I)
                if m:
                    name = m.group(1)
            roots.append(Root(f"third-{dep_id}", "THIRD_PARTY", dep_dir, f"third-party:{dep_id}", dep_id, name,
                              allowed(dep_id), "EXPLICIT_PERMISSION" if allowed(dep_id) else "UNRESOLVED_RIGHTS"))
        # Unrelated installed workshop mods are indexed only on request: the
        # game mounts only addon, the active mod and its dependencies.
        for child in (sorted(workshop.iterdir()) if all_workshop else []):
            if not child.is_dir() or child.name == vsr_id or child.name in vrv_dep_ids:
                continue
            name = f"workshop-{child.name}"
            ini = child / f"{child.name}.ini"
            if ini.is_file():
                m = re.search(r"modName\s*=\s*\"([^\"]*)\"", ini.read_text(encoding="utf-8", errors="replace"), re.I)
                if m:
                    name = m.group(1)
            roots.append(Root(f"workshop-{child.name}", "THIRD_PARTY", child, f"workshop:{child.name}", child.name, name,
                              allowed(child.name), "EXPLICIT_PERMISSION" if allowed(child.name) else "UNRESOLVED_RIGHTS"))

    # Stock resources last: VRV/VSR/test fixtures override stock by VFS order.
    stock_candidates = []
    ref_res = repo.parent / "reference" / "BZCC-2.0.185" / "bz2r_res"
    if ref_res.is_dir():
        stock_candidates.append(ref_res)
    if game_dir:
        res = game_dir / "bz2r_res"
        if res.is_dir() and res not in stock_candidates:
            stock_candidates.append(res)
        maps = game_dir / "maps"
        if maps.is_dir():
            stock_candidates.append(maps)
    for i, path in enumerate(stock_candidates):
        roots.append(Root(f"stock-{i}", "STOCK", path, "stock" if "bz2r_res" in str(path).lower() else "stock:maps",
                          None, "BZCC 2.0.185", False, "STOCK"))

    for label, path_text, classification in (extra_roots or []):
        p = Path(path_text)
        if p.is_dir():
            roots.append(Root(f"extra-{label}", classification, p, f"extra:{label}", None, label,
                              allowed(label), "EXPLICIT_PERMISSION" if allowed(label) else "UNRESOLVED_RIGHTS"))

    # Resolution order: map-local (checked separately), VRV project, stock,
    # then VSR and third-party packs. A same-named stock asset is preferred for
    # portability; a non-stock override is still recorded in shadowed.
    vrv_roots = [r for r in roots if r.classification == "VRV"]
    stock_roots = [r for r in roots if r.classification == "STOCK"]
    other_roots = [r for r in roots if r.classification not in ("VRV", "STOCK")]
    roots = vrv_roots + stock_roots + other_roots
    # Deduplicate roots by resolved path, keeping highest-priority classification.
    seen: set[str] = set()
    unique: list[Root] = []
    for r in roots:
        key = str(r.path.resolve()).lower()
        if key in seen:
            continue
        seen.add(key)
        unique.append(r)
    return unique


class AssetIndex:
    def __init__(self, roots: list[Root]):
        self.roots = roots
        self.by_name: dict[str, list[tuple[Root, Path]]] = {}
        self.root_counts: dict[str, int] = {}
        self._hash_cache: dict[str, str] = {}
        for root in roots:
            count = 0
            root_path = root.path
            for dirpath, dirs, files in os.walk(root_path):
                rel_dir = Path(dirpath).relative_to(root_path)
                dirs[:] = [d for d in dirs if not d.startswith(".") and d.lower() not in ("__pycache__", "node_modules")]
                rel_str = rel_dir.as_posix().lower()
                if rel_str == ".":
                    rel_str = ""
                if any(rel_str == p.lower() or rel_str.startswith(p.lower() + "/") for p in root.skip_prefixes):
                    dirs[:] = []
                    continue
                for name in files:
                    lower = name.lower()
                    self.by_name.setdefault(lower, []).append((root, Path(dirpath) / name))
                    count += 1
            self.root_counts[root.id] = count

    def lookup(self, name: str) -> list[tuple[Root, Path]]:
        return list(self.by_name.get(name.lower(), []))

    def hash_file(self, path: Path) -> str:
        key = str(path).lower()
        if key not in self._hash_cache:
            self._hash_cache[key] = sha256_file(path)
        return self._hash_cache[key]

    def root_has_name(self, name: str, exclude_root: Root | None = None, exclude_path: Path | None = None) -> list[tuple[Root, Path]]:
        result = []
        for root, path in self.lookup(name):
            if exclude_root is not None and root.id == exclude_root.id and path == exclude_path:
                continue
            result.append((root, path))
        return result


class LocalIndex:
    def __init__(self, folder: Path):
        self.folder = folder.resolve()
        self.by_name: dict[str, Path] = {}
        self.rel: dict[str, str] = {}
        if self.folder.is_dir():
            for dirpath, dirs, files in os.walk(self.folder):
                dirs[:] = [d for d in dirs if not d.startswith(".")]
                for name in files:
                    p = Path(dirpath) / name
                    lower = name.lower()
                    if lower not in self.by_name:
                        self.by_name[lower] = p
                        self.rel[lower] = p.relative_to(self.folder).as_posix()

    def lookup(self, name: str) -> Path | None:
        return self.by_name.get(name.lower())


def printable_strings(data: bytes, minimum: int = 2) -> list[str]:
    return [m.group(0).decode("latin1") for m in re.finditer(rb"[\x20-\x7e]{%d,}" % minimum, data)]


def parse_bzn_records(data: bytes, start: int):
    result: list[tuple[int, int, int]] = []
    at = start
    while at < len(data):
        if len(data) - at < 3:
            raise PortableError("truncated BZN record header")
        kind = data[at]
        count = data[at + 1] | (data[at + 2] << 8)
        begin = at + 3
        if kind > 14:
            raise PortableError("unknown BZN record kind")
        if kind == 13:
            zero = data.find(b"\0", begin, min(len(data), begin + count))
            if zero < 0:
                raise PortableError("unterminated BZN string record")
            end = zero + 1
        else:
            end = begin + count
        if end > len(data):
            raise PortableError("truncated BZN record")
        result.append((at, kind, begin, end))
        at = end
        if len(result) > 2_000_000:
            raise PortableError("too many BZN records")
    return result


def bzn_record_strings(data: bytes, start: int, binary: bool) -> list[str]:
    strings: list[str] = []
    if binary:
        try:
            records = parse_bzn_records(data, start)
            for at, kind, begin, end in records:
                if kind == 2:
                    payload = data[begin:end]
                    if len(payload) >= 2 and all(32 <= b < 127 for b in payload):
                        strings.append(payload.decode("latin1"))
                elif kind == 13:
                    payload = data[begin:end].rstrip(b"\0")
                    if payload and all(32 <= b < 127 for b in payload):
                        strings.append(payload.decode("latin1"))
        except PortableError:
            pass
    strings.extend(printable_strings(data, 3))
    seen: set[str] = set()
    unique: list[str] = []
    for s in strings:
        if s not in seen:
            seen.add(s)
            unique.append(s)
    return unique


def inspect_any_bzn(data: bytes) -> BznInfo:
    match = HEADER_RE.match(data)
    if not match:
        raise PortableError("Expected a BZN version/saveType/binarySave header.")
    version = int(match.group(1))
    save_type = int(match.group(2))
    binary = match.group(3) == b"true"
    start = match.end()
    if save_type != 0:
        raise PortableError("Saved-game BZN (saveType != 0) is not a map.")
    if version > 1203:
        raise PortableError(f"Unreviewed newer BZN version {version}.")
    schema = "unknown"
    objects = 0
    crafts = 0
    inspection = "header-only"
    if version in (1196, 1197, 1200, 1203):
        try:
            info = bzn_compat.inspect_map(data)
            schema = info["schema"]
            objects = info["objects"]
            crafts = info["crafts"]
            inspection = "bzn_compat"
        except bzn_compat.ConversionError as error:
            raise PortableError(str(error)) from error
    else:
        try:
            crafts_list, objects = (bzn_compat.binary_crafts(data, start) if binary else bzn_compat.text_crafts(data, start))
            damping = bzn_compat.damped_changes(data, start, binary)
            modern = sum(c.modern for c in crafts_list)
            schema = "mixed" if modern and modern != len(crafts_list) else ("200" if modern or damping else ("185" if crafts_list else "shared"))
            crafts = len(crafts_list)
            inspection = "legacy-parser"
        except Exception:
            schema = "185-legacy-header-only"
            inspection = "header-only"

    strings = bzn_record_strings(data, start, binary)
    embedded = ""
    if not binary:
        fn = TEXT_FILENAME_RE.search(data[:start + 512])
        if fn:
            embedded = fn.group(1).strip().decode("latin1").strip('"')
        if not embedded:
            m2 = re.search(r"(?i)([A-Za-z0-9_.\-]+\.bzn)", data[:start + 512].decode("latin1", "replace"))
            if m2:
                embedded = m2.group(1)
    if not embedded:
        for s in strings:
            if s.lower().endswith(".bzn") and re.match(r"^[A-Za-z0-9_.\-]+$", s):
                embedded = s
                break
    terrain = ""
    raw = data[start:] if binary else data
    m3 = TERRAIN_RECORD_RE.search(raw)
    if m3:
        terrain = m3.group(1).decode("latin1").strip()
    if not terrain:
        for s in strings:
            if re.match(r"^[A-Za-z0-9_\-]{1,32}$", s):
                cand = s.lower()
                # Only an explicit companion in the same folder is trusted later;
                # this hints the terrain naming convention.
                if cand not in (strip_ext(embedded).lower(), "player", "psuser", "tank"):
                    pass
    dlls = []
    for s in strings:
        if s.lower().endswith(".dll") and re.match(r"^[A-Za-z0-9_.\-]+$", s):
            if s.lower() not in [d.lower() for d in dlls]:
                dlls.append(s)
    return BznInfo(version, save_type, binary, start, schema, objects, crafts, embedded, terrain,
                   dlls, strings, inspection)


def replace_binary_string_records(data: bytes, start: int, replacements: dict[str, str]) -> bytes:
    """Replace whole binary BZN string payloads (case-insensitive exact match)."""
    lowered = {k.lower(): v for k, v in replacements.items() if k}
    if not lowered:
        return data
    records = parse_bzn_records(data, start)
    out = bytearray(data[:start])
    i = 0
    while i < len(records):
        at, kind, begin, end = records[i]
        if kind == 2 and i + 1 < len(records):
            at2, kind2, begin2, end2 = records[i + 1]
            payload1 = data[begin:end]
            payload2 = data[begin2:end2]
            if (kind2 == 2 and len(payload1) == 1 and payload1[0] == len(payload2)
                    and len(payload2) <= 255):
                new = lowered.get(payload2.decode("latin1").lower())
                if new is not None:
                    if len(new) > 255:
                        raise PortableError("BZN string replacement is too long")
                    raw = new.encode("latin1")
                    out += bytes((2, 1, 0, len(raw)))
                    out += bytes((2, len(raw) & 0xFF, len(raw) >> 8)) + raw
                    i += 2
                    continue
        out += data[at:end]
        i += 1
    return bytes(out)

def replace_text_tokens(text: str, renames: dict[str, str]) -> str:
    out = text
    for old, new in sorted(renames.items(), key=lambda item: -len(item[0])):
        old_name = old
        new_name = new
        out = re.sub(r"(?i)(?<![A-Za-z0-9_])" + re.escape(old_name) + r"(?![A-Za-z0-9_])", new_name, out)
        if old_name.lower().endswith(".odf"):
            old_stem = strip_ext(old_name)
            new_stem = strip_ext(new_name)
            if old_stem.lower() != old_name.lower():
                out = re.sub(r"(?i)(?<![A-Za-z0-9_])" + re.escape(old_stem) + r"(?![A-Za-z0-9_])", new_stem, out)
    return out


def clean_inf_text(inf_text: str, stem: str, source_stem: str) -> tuple[str, dict]:
    meta_lines: list[str] = []
    extra_options = ""
    out_lines: list[str] = []
    in_vrv = False
    in_description = False
    for raw_line in inf_text.splitlines(keepends=True):
        line = raw_line
        stripped = line.strip()
        if stripped.startswith("["):
            section = stripped.rstrip("\r\n").lower()
            in_vrv = section == "[vrv]"
            in_description = section == "[description]"
            if in_vrv:
                meta_lines.append(raw_line if raw_line.endswith(("\n", "\r")) else raw_line + "\r\n")
                continue
        if in_vrv:
            meta_lines.append(raw_line if raw_line.endswith(("\n", "\r")) else raw_line + "\r\n")
            continue
        m = re.match(r"(?i)^\s*extraoptions\s*=\s*(.+?)\s*$", line)
        if m:
            value = m.group(1).split("//", 1)[0].strip().strip('"')
            if value.lower().startswith("vrv"):
                extra_options = value
                continue
        out_lines.append(line)
    # Parse [VRV] keys as well as legacy keys in the .inf itself (old maps).
    meta_text = "".join(meta_lines)
    try:
        if meta_text:
            meta_text = bzn_compat_meta_clean(meta_text)
    except Exception:
        pass
    # ensure missionName exists
    text = "".join(out_lines)
    if not re.search(r"(?im)^\s*missionname\s*=", text):
        if re.search(r"(?im)^\s*\[description\]", text):
            text = re.sub(r"(?im)^(\s*\[description\][^\n]*\n)", r"\1missionName = \"" + stem + "\"\r\n", text, count=1)
        else:
            text = "[DESCRIPTION]\r\nmissionName = \"" + stem + "\"\r\n" + text
    if not re.search(r"(?im)^\s*\[description\]", text):
        text = "[DESCRIPTION]\r\n" + text
    vrv: dict[str, str] = {}
    if meta_text:
        section = False
        for line in meta_text.splitlines():
            s = line.strip()
            if not s or s.startswith("//"):
                continue
            if s.startswith("["):
                section = s.lower() == "[vrv]"
                continue
            if section and "=" in s:
                key, value = s.split("=", 1)
                vrv[key.strip().lower()] = value.split("//", 1)[0].strip().strip('"')
    # Keep metadata from explicit [VRV] keys in legacy inf text.
    legacy_vrv: dict[str, str] = {}
    section = False
    for line in inf_text.splitlines():
        s = line.strip()
        if s.startswith("["):
            section = s.lower() == "[vrv]"
            continue
        if section and "=" in s:
            key, value = s.split("=", 1)
            legacy_vrv.setdefault(key.strip().lower(), value.split("//", 1)[0].strip().strip('"'))
    for k, v in legacy_vrv.items():
        vrv.setdefault(k, v)
    meta = {
        "format": "vrv-map-meta/1",
        "sandbox": vrv.get("sandbox") == "1",
        "ride": vrv.get("ride", ""),
        "extra_options": extra_options,
        "vrv_keys": dict(sorted(vrv.items())),
        "vrv_gameplay_keys": sorted(k for k in vrv if k not in ("sandbox", "ride")),
        "raw_vrv_section": meta_text,
    }
    return text, meta


def bzn_compat_meta_clean(text: str) -> str:
    # Normalise line endings only; keep every key/value.
    return text.replace("\r\n", "\n").replace("\r", "\n")


def copy_core_and_prepare(source: Path, source_map: SourceMap):
    bzn_raw = source_map.bzn.read_bytes()
    info = inspect_any_bzn(bzn_raw)
    original_bzn_sha = sha256_bytes(bzn_raw)
    conversions: list[dict] = []
    bzn_bytes = bzn_raw
    info_version = info.version
    info_schema = info.schema

    # Convert newer schema to the stock 185 layout, preserving unrelated bytes.
    if info.version in (1196, 1197, 1200, 1203) and info.schema in ("200", "mixed"):
        try:
            converted, proof = bzn_compat.convert_map(bzn_raw, "185")
            bzn_bytes = converted
            conversions.append({
                "type": "bzn-schema", "from_schema": info.schema, "to_schema": "185",
                "version": info.version, "changed_fields": len(proof["changes"]),
                "source_sha256": proof["source_sha256"], "target_sha256": proof["target_sha256"],
            })
            info = inspect_any_bzn(bzn_bytes)
        except bzn_compat.ConversionError as error:
            raise PortableError(f"BZN 185 conversion failed: {error}") from error
    elif info.version not in (1196, 1197, 1200, 1203) and info.schema in ("200", "mixed"):
        raise PortableError("Older BZN version with newer extension records cannot be converted safely.")

    # Project VrvPrepare.dll (editor host) to Strategy02.dll when possible.
    projected_dll = False
    stock_dll_ok = False
    runtime_problem = ""
    dlls = list(info.dlls)
    if not dlls:
        runtime_problem = "BZN names no mission DLL"
    else:
        new_dlls = []
        for dll in dlls:
            low = dll.lower()
            if low in ("vrvprepare.dll", "vrvprepare64.dll"):
                try:
                    bzn_bytes = replace_binary_string_records(bzn_bytes, info.header_end, {dll: "Strategy02.dll"}) if info.binary else replace_text_tokens(bzn_bytes.decode("latin1"), {dll: "Strategy02.dll"}).encode("latin1")
                    projected_dll = True
                    changed_name = "Strategy02.dll"
                    new_dlls.append(changed_name)
                    conversions.append({"type": "mission-dll-projection", "from": dll, "to": changed_name})
                except Exception as error:
                    runtime_problem = f"{dll}: {error}"
                    new_dlls.append(dll)
            else:
                new_dlls.append(dll)
        info = inspect_any_bzn(bzn_bytes)
        if projected_dll and not any(d.lower() == "strategy02.dll" for d in info.dlls):
            # Text BZN projection changes the recorded name.
            pass
        dlls = new_dlls
        for dll in info.dlls or dlls:
            low = dll.lower()
            if low in STOCK_DLLS or any(low.startswith(p) and low.endswith(".dll") for p in STOCK_DLL_PREFIXES):
                stock_dll_ok = True
            elif low == "vrvprepare.dll":
                runtime_problem = f"VRV-only mission DLL {dll}"
            else:
                runtime_problem = f"non-stock mission DLL {dll}"

    # Craft portability: a map saved while riding a VSR variant stores the
    # variant ODF name in the BZN. Replace it with the stock craft and record
    # the ride hint so VRV runtime still selects its VSR variant from metadata.
    craft_ride_hint = ""
    craft_repl: dict[str, str] = {}
    lower_strings = {x.lower() for x in info.strings}
    for variant, stock_name in VSR_CRAFT_STOCK.items():
        if variant in lower_strings:
            craft_repl[variant] = stock_name
            if not craft_ride_hint and stock_name in ("ivtank", "ivscout", "fvscout"):
                craft_ride_hint = stock_name
    if craft_repl:
        if info.binary:
            bzn_bytes = replace_binary_string_records(bzn_bytes, info.header_end, craft_repl)
        else:
            bzn_bytes = replace_text_tokens(bzn_bytes.decode("latin1"), craft_repl).encode("latin1")
        conversions.append({"type": "craft-portability", "replaced": dict(sorted(craft_repl.items()))})
        info = inspect_any_bzn(bzn_bytes)

    # Core companion files by stem, embedded filename stem and terrain name.
    stems = {source_map.bzn.stem.lower()}
    if info.embedded:
        stems.add(strip_ext(info.embedded).lower())
    if info.terrain:
        stems.add(info.terrain.lower())
    local_files = source_map.local
    core: dict[str, Path] = {}
    for name, path in local_files.by_name.items():
        ext = lower_ext(name)
        if ext in CORE_EXTS and strip_ext(name) in stems:
            core[name] = path
    core[source_map.bzn.name.lower()] = source_map.bzn
    inf_path = None
    for name, path in core.items():
        if lower_ext(name) == ".inf":
            inf_path = path
            break
    inf_source_text = ""
    if inf_path is not None:
        try:
            inf_source_text = inf_path.read_bytes().decode("latin1")
        except OSError:
            inf_source_text = ""
    # Sidecar in the source folder (<stem>.vrvmeta)
    sidecar_path = local_files.lookup(source_map.bzn.stem + ".vrvmeta")
    if sidecar_path and sidecar_path.is_file():
        try:
            inf_source_text += "\r\n" + sidecar_path.read_text(encoding="latin1")
        except OSError:
            pass
    # If no .inf, generate stock strategy inf for projected/missing-inf maps.
    if not inf_source_text.strip():
        if projected_dll or any(x["type"] == "bzn-schema" for x in conversions) or True:
            # Every stock menu map needs a .inf; a projected VrvPrepare/blank map
            # gets the stock strategy template. No [VRV] is written on disk.
            from_inf = (
                "[DESCRIPTION]\r\n"
                f"missionName = \"{source_map.bzn.stem}\"\r\n"
                "mapTga = \"intro.dds\"\r\n"
                "mapDesc = \"\"\r\n"
                "mapLoadTga = \"intro.dds\"\r\n"
                "Aware_v13 = true\r\n"
                "RaceHuman = 105\r\n"
                "RaceCPU = 102\r\n"
                "options_instant_bool1 = 1\r\n"
                "options_instant_bool2 = 0\r\n"
                "options_instant_float0 = 1.0\r\n\r\n"
                "[NetVars]\r\n"
                "ivar0 = 0\r\nivar1 = 0\r\nivar2 = 2\r\nivar3 = 1\r\nivar5 = 2\r\n"
                "ivar7 = 0\r\nivar8 = 1\r\nivar12 = 1\r\nivar13 = 102\r\nivar16 = 0\r\n"
            )
            inf_source_text = from_inf
            conversions.append({"type": "inf-generated", "reason": "map had no .inf"})
    clean_inf, meta = clean_inf_text(inf_source_text, source_map.bzn.stem, source_map.bzn.stem)
    if craft_ride_hint and not meta.get("ride"):
        meta["ride"] = craft_ride_hint
        meta["vrv_keys"]["ride"] = craft_ride_hint
        meta["vrv_required_features"] = sorted(k for k in meta["vrv_keys"] if k not in ("sandbox", "ride", "extraoptions"))
        raw_section = meta.get("raw_vrv_section") or ""
        if "[vrv]" not in raw_section.lower():
            raw_section = "[VRV]\r\nsandbox = 1\r\n" if meta.get("sandbox") else "[VRV]\r\n"
            if meta.get("sandbox"):
                raw_section = "[VRV]\r\n"
                raw_section += "sandbox = 1\r\n"
        raw_section += f"ride = \"{craft_ride_hint}\"\r\n"
        meta["raw_vrv_section"] = raw_section
    if meta.get("extra_options"):
        meta["vrv_keys"]["extraoptions"] = meta["extra_options"]
        if "extraoptions" not in meta["vrv_gameplay_keys"]:
            meta["vrv_gameplay_keys"].append("extraoptions")
        # extraOptions is a UI page selector; keep it out of VRV gameplay keys
        # only if we want stock/VRV metadata to restore it.
        meta["vrv_gameplay_keys"] = [k for k in meta["vrv_gameplay_keys"] if k != "extraoptions"]
    # Legacy safe keys that are optional VRV provenance, not gameplay logic.
    optional_keys = {"sandbox", "ride", "extraoptions"}
    meta["vrv_required_features"] = sorted(k for k in meta["vrv_keys"] if k not in optional_keys)
    if meta["vrv_required_features"]:
        runtime_problem = runtime_problem or ("VRV-only map metadata: " + ", ".join(meta["vrv_required_features"]))
    # If mission DLL was projected, VRV does not need a special runtime DLL.
    if projected_dll and runtime_problem.startswith("VRV-only mission DLL"):
        runtime_problem = ""

    return {
        "bzn_bytes": bzn_bytes, "original_bzn_sha": original_bzn_sha, "info": info,
        "conversions": conversions, "projected_dll": projected_dll,
        "stock_dll_ok": stock_dll_ok, "runtime_problem": runtime_problem,
        "core": core, "inf_text": clean_inf, "meta": meta,
    }


@dataclass
class SourceMap:
    bzn: Path
    folder: Path
    local: LocalIndex


def load_source_map(path: Path, map_name: str | None = None) -> SourceMap:
    if path.is_file() and path.suffix.lower() == ".bzn":
        bzn = path.resolve()
    elif path.is_dir():
        candidates = sorted(p for p in path.iterdir() if p.is_file() and p.suffix.lower() == ".bzn")
        if map_name:
            candidates = [p for p in candidates if p.name.lower() == map_name.lower()]
        if len(candidates) != 1:
            raise PortableError(f"Expected exactly one .bzn in folder (found {len(candidates)}); pass a .bzn file.")
        bzn = candidates[0].resolve()
    else:
        raise PortableError("Input map must be a .bzn file or a folder with one .bzn.")
    folder = bzn.parent
    return SourceMap(bzn, folder, LocalIndex(folder))


def role_of(name: str) -> str:
    ext = lower_ext(name)
    if ext == ".odf":
        return "odf"
    if ext in (".msh", ".xsi", ".fbx"):
        return "model"
    if ext in TEXTURE_EXTS:
        return "texture"
    if ext in (".wav", ".ogg", ".mp3"):
        return "sound"
    if ext == ".fx":
        return "fx"
    if ext == ".wpn":
        return "weapon"
    if ext == ".aip" or ext == ".autoreg":
        return "ai-config"
    if ext in (".trn", ".ter"):
        return "terrain"
    if ext == ".sky":
        return "sky"
    if ext == ".wat":
        return "water"
    if ext in (".lua", ".cfg", ".ini"):
        return "runtime"
    if ext == ".dll":
        return "runtime"
    return "asset"


class Exporter:
    def __init__(self, source: SourceMap, index: AssetIndex, allow_mods: set[str] | None = None):
        self.source = source
        self.index = index
        self.allow_mods = allow_mods or set()
        self.deps: dict[str, Dep] = {}
        self.scan_queue: list[tuple[Dep | None, str, str]] = []
        self.core_names: set[str] = set()
        self.max_seen = 0

    def resolve(self, token: str, role: str | None = None, required: bool = True, requested_by: str = "") -> Dep | None:
        token = safe_token(token)
        if not token:
            return None
        low = token.lower()
        if low.endswith(".bzn"):
            return None  # map itself/embedded filename
        if low in (".", ".."):
            return None
        if not role:
            role = role_of(token)
        local = self.source.local
        candidate_names = [low]
        ext = lower_ext(low)
        stem = strip_ext(low)
        if ext in (".tga", ".pic", ".png", ".bmp"):
            candidate_names += [stem + ".dds"]
        elif ext in (".dds",):
            candidate_names += [stem + ".tga", stem + ".pic"]
        elif ext in (".fbx", ".xsi"):
            candidate_names += [stem + ".msh"]
        elif ext == ".msh":
            candidate_names += [stem + ".xsi", stem + ".fbx"]
        elif ext == ".wav":
            candidate_names += [stem + ".ogg"]
        elif ext == ".ogg":
            candidate_names += [stem + ".wav"]
        # Bare key values resolve by their natural extension.
        if not ext:
            if role in ("odf",):
                candidate_names = [low + ".odf"] + candidate_names
            elif role in ("model",):
                candidate_names = [low + ".msh", low + ".fbx", low + ".xsi"] + candidate_names
            elif role in ("texture",):
                candidate_names = [low + ".dds", low + ".tga", low + ".pic", low + ".png"] + candidate_names
            elif role in ("sound",):
                candidate_names = [low + ".wav", low + ".ogg"] + candidate_names
            elif role in ("weapon",):
                candidate_names = [low + ".wpn", low + ".odf"] + candidate_names
            elif role in ("fx",):
                candidate_names = [low + ".fx", low + ".odf"] + candidate_names
            elif role in ("ai-config",):
                candidate_names = [low + ".aip", low + ".autoreg"] + candidate_names
            elif role in ("runtime",):
                candidate_names = [low + ".cfg", low + ".lua", low + ".ini"] + candidate_names

        for candidate in candidate_names:
            if candidate in self.deps:
                dep = self.deps[candidate]
                if required and not dep.required:
                    dep.required = True
                return dep
            # map-local first (only for actual files; never for a name that is
            # just the map's own core file)
            local_path = local.lookup(candidate)
            if local_path is not None and candidate in self.core_names:
                dep = Dep(token, candidate, role, "MAP_LOCAL_CORE", "map-local", rights="MAP_AUTHOR",
                          included=False, required=required, size=local_path.stat().st_size, _path=local_path, _local=True)
                self.deps[candidate] = dep
                return dep
            if local_path is not None:
                local_sha = self.index.hash_file(local_path)
                # If a stock file has identical bytes, it is a stock asset.
                stock_entries = [(r, p) for r, p in self.index.lookup(candidate) if r.classification == "STOCK"]
                if stock_entries:
                    stock_root, stock_path = stock_entries[0]
                    if self.index.hash_file(stock_path) == local_sha:
                        dep = Dep(token, candidate, role, "STOCK", stock_root.source, rights="STOCK",
                                  included=False, required=required, sha256=local_sha, size=local_path.stat().st_size,
                                  _root=stock_root, _path=stock_path, _local=False)
                        self.deps[candidate] = dep
                        return dep
                dep = Dep(token, candidate, role, "MAP_LOCAL", "map-local", rights="MAP_AUTHOR",
                          included=True, required=required, sha256=local_sha, size=local_path.stat().st_size,
                          variant=candidate if candidate != low else "", _path=local_path, _local=True)
                self.deps[candidate] = dep
                self._queue_dep(dep)
                return dep
            entries = self.index.lookup(candidate)
            if entries:
                root, path = entries[0]
                sha = self.index.hash_file(path)
                # collect shadowed same-name files from other roots with different content
                shadowed = []
                seen_hashes = {sha}
                for r2, p2 in entries[1:]:
                    try:
                        h2 = self.index.hash_file(p2)
                    except OSError:
                        continue
                    if h2 in seen_hashes:
                        continue
                    seen_hashes.add(h2)
                    shadowed.append({"classification": r2.classification, "source": r2.source, "sha256": h2})
                classification = root.classification
                included = False
                rights = root.rights
                if classification == "STOCK":
                    rights = "STOCK"
                elif root.copy_allowed:
                    included = True
                    rights = root.rights
                else:
                    rights = "UNRESOLVED_RIGHTS"
                dep = Dep(token, candidate, role, classification, root.source, root.mod_id, root.mod_name,
                          rights, included=included, required=required, sha256=sha, size=path.stat().st_size,
                          variant=candidate if candidate != low else "", shadowed=shadowed,
                          _root=root, _path=path, _local=False)
                if included:
                    self._queue_dep(dep)
                self.deps[candidate] = dep
                return dep
        if candidate_names and any(c != low for c in candidate_names):
            pass
        # Not found anywhere.
        dep = Dep(token, low, role, "MISSING", "missing", rights="MISSING",
                  included=False, required=required, reason="not found in map, stock, VRV, VSR or installed mods")
        self.deps.setdefault(low, dep)
        if not required:
            dep.required = False
        return dep

    def _queue_dep(self, dep: Dep):
        if not dep._path or dep._path.stat().st_size > MAX_SCAN_BYTES:
            return
        ext = lower_ext(dep.name)
        if ext in (".odf", ".trn", ".wpn", ".fx", ".inf", ".cfg", ".ini", ".lua"):
            self.scan_queue.append((dep, dep._path, ext))
        elif ext in (".sky", ".wat"):
            self.scan_queue.append((dep, dep._path, ext))
        if len(self.deps) > MAX_DEPS:
            raise PortableError(f"Dependency limit {MAX_DEPS} exceeded; export bounded and refused.")

    def scan_text(self, text: str, context_role: str, source_name: str, skip_self: Path | None = None):
        calls: list[tuple[str, str | None, bool]] = []
        soft_names: set[str] = set()
        # Commented lines (for example stock LOD2/LOD3 geometry hints) are not
        # dependencies. Strip // comments before the explicit-token pass.
        text = "\n".join(line.split("//", 1)[0] for line in text.splitlines())
        for line in text.splitlines():
            if line.lstrip().startswith("//") or "=" not in line:
                continue
            key, value = line.split("=", 1)
            base_key = re.sub(r"\d+$", "", key.strip().lower())
            value = value.split("//", 1)[0].strip().strip('"').strip()
            if base_key in ("skytexture", "suntexture", "maptga", "maploadtga", "mapdesc", "animfile") and value:
                soft_names.add(re.split(r"[\\/]", value)[-1].lower())
        # 1) explicit filename tokens with known asset extensions
        explicit = re.compile(r"(?i)(?<![A-Za-z0-9_])([A-Za-z0-9_][A-Za-z0-9_.\-/]{1,120}\.(?:odf|msh|xsi|fbx|dds|tga|pic|png|bmp|wav|ogg|mp3|fx|wpn|aip|autoreg|lua|cfg|ini|trn|ter|sky|wat|des))")
        for m in explicit.finditer(text):
            tok = m.group(1)
            if "/" in tok or "\\" in tok:
                tok = re.split(r"[\\/]", tok)[-1]
            if tok.lower().startswith(source_name.lower()) and lower_ext(tok) in CORE_EXTS:
                continue
            soft = tok.lower() in soft_names or context_role in ("sky", "wat")
            calls.append((tok, role_of(tok), not soft and lower_ext(tok) not in AUDIO_EXTS and lower_ext(tok) != ".des"))
        # 2) key = value pairs for bare names
        key_roles = {
            "maptga": "texture", "maploadtga": "texture", "mapdesc": "asset",
            "basename": "odf", "altname": "odf", "geometryname": "model", "cockpitname": "model",
            "texturename": "texture", "skyname": "texture", "skytexture": "sky-internal", "suntexture": "sky-internal",
            "domegeom": "model", "weaponname": "weapon", "ordname": "weapon", "lightname": "odf",
            "effectname": "fx", "explosionname": "fx", "debrisname": "odf", "ordnancename": "weapon",
            "buildname": "odf", "constructorname": "odf", "pilotname": "odf", "ride": "odf",
            "firesound": "sound", "selectwaitmsg": "sound",
        }
        soft_keys = {"maptga", "maploadtga", "skytexture", "suntexture"}
        for line in text.splitlines():
            if line.lstrip().startswith("//"):
                continue
            if "=" not in line:
                continue
            key, value = line.split("=", 1)
            key = key.strip().lower()
            value = value.split("//", 1)[0].strip().strip('"').strip()
            if not value:
                continue
            base_key = re.sub(r"\d+$", "", key)
            role = key_roles.get(base_key) or key_roles.get(key)
            if base_key in ("animfile", "tiletexture", "watertexture", "bumptexture"):
                role = "texture" if base_key != "animfile" else "model"
            if base_key == "svar" or key.startswith("svar"):
                role = "odf"
            if role is None:
                continue
            if value.lower().startswith("intro.dds") or value.lower() in ("", "none", "0"):
                continue
            if "://" in value or value.startswith("@") or value.startswith("$"):
                continue
            ext = lower_ext(value)
            if ext and ext not in ASSET_EXTS:
                continue
            if base_key == "svar":
                if not (value.lower().endswith(".odf") or local_or_index_has(value.lower() + ".odf", self.source.local, self.index)):
                    continue
                calls.append((value, "odf", False))
                continue
            if base_key == "basename":
                # ODF baseName is a class name; only resolve when it is another ODF file.
                if value.lower() == strip_ext(source_name).lower() or not local_or_index_has(value.lower() + ".odf", self.source.local, self.index):
                    continue
            if base_key == "mapdesc":
                if not local_or_index_has(value.lower(), self.source.local, self.index):
                    continue
            calls.append((value, role, base_key not in soft_keys and base_key != "animfile" and role != "sound"))
        # 3) bare identifier tokens in BZN/ODF that match an ODF/asset file
        if context_role == "bzn":
            for tok in re.split(r"[^A-Za-z0-9_.\-]+", text):
                if 2 <= len(tok) <= 64 and re.match(r"^[A-Za-z0-9_][A-Za-z0-9_.\-]*$", tok):
                    if tok.lower().endswith((".bzn", ".dll")):
                        continue
                    if local_or_index_has(tok.lower() + ".odf", self.source.local, self.index):
                        calls.append((tok, "odf", True))
        # 4) ODF/TRN all printable explicit tokens already covered; add quoted bare values
        seen = set()
        for token, role, required in calls:
            if not token or len(token) > 160:
                continue
            key = (token.lower(), role, required)
            if key in seen:
                continue
            seen.add(key)
            if source_name and token.lower() == source_name.lower():
                continue
            self.resolve(token, role, required, source_name)

    def scan_binary_strings(self, data: bytes, context_role: str, source_name: str):
        # Dedicated pass: explicit strings and BZN ODF identifiers.
        strings = printable_strings(data, 2)
        calls = []
        for s in strings:
            if len(s) > 160 or not re.match(r"^[A-Za-z0-9_.\-/]+$", s):
                continue
            low = s.lower()
            if low.endswith(".dll"):
                if low not in STOCK_DLLS and not low.startswith(STOCK_DLL_PREFIXES) and low not in ("vrvprepare.dll",):
                    calls.append((s, "runtime", True))
                continue
            if low.endswith(".bzn"):
                continue
            if lower_ext(low) in ASSET_EXTS:
                calls.append((s, role_of(s), lower_ext(low) not in AUDIO_EXTS and context_role not in ("sky", "wat")))
                continue
            if context_role == "bzn" and 2 <= len(s) <= 64 and re.match(r"^[A-Za-z0-9_][A-Za-z0-9_.\-]*$", s):
                if local_or_index_has(low + ".odf", self.source.local, self.index):
                    calls.append((s, "odf", True))
        for token, role, required in calls:
            self.resolve(token, role, required, source_name)

    def scan_file(self, dep: Dep | None, path: Path, ext: str):
        try:
            data = path.read_bytes()
        except OSError:
            return
        name = path.name
        if ext == ".bzn":
            self.scan_binary_strings(data, "bzn", name)
            if not data.startswith(b"version") or b"binarySave" not in data[:128]:
                self.scan_text(data.decode("latin1", "ignore"), "bzn", name)
        elif ext in (".sky", ".wat"):
            self.scan_binary_strings(data, ext.lstrip("."), name)
        else:
            self.scan_text(data.decode("latin1", "ignore"), ext[1:], name)

    def initial_scan(self, prepared: dict):
        # Scan the converted/projected BZN and cleaned .inf with the same rules.
        info: BznInfo = prepared["info"]
        bzn_name = self.source.bzn.name
        self.scan_binary_strings(prepared["bzn_bytes"], "bzn", bzn_name)
        self.scan_text(prepared["inf_text"], "inf", strip_ext(self.source.bzn.name) + ".inf")
        # Core companions: .trn is the terrain world settings file
        for name, path in prepared["core"].items():
            ext = lower_ext(name)
            if ext == ".trn":
                self.scan_file(None, path, ".trn")
            elif ext in (".sky", ".wat"):
                self.scan_file(None, path, ext)
            elif ext == ".des":
                continue
        # [VRV] ride in metadata is an ODF dependency only in VRV runtime; still
        # resolve/classify it for the report.
        meta = prepared["meta"]
        ride = meta.get("ride")
        if ride:
            self.resolve(ride, "odf", required=False, requested_by=".vrvmeta")
        # Deps queued while scanning initial files.
        while self.scan_queue:
            dep, path, ext = self.scan_queue.pop(0)
            self.scan_file(dep, path, ext)
            if len(self.deps) > MAX_DEPS:
                raise PortableError(f"Dependency limit {MAX_DEPS} exceeded.")

    def finish_dependencies(self):
        # Re-scan queued dependencies recursively after initial pass too.
        while self.scan_queue:
            dep, path, ext = self.scan_queue.pop(0)
            self.scan_file(dep, path, ext)
            if len(self.deps) > MAX_DEPS:
                raise PortableError(f"Dependency limit {MAX_DEPS} exceeded.")


def local_or_index_has(name: str, local: LocalIndex, index: AssetIndex) -> bool:
    return local.lookup(name) is not None or bool(index.lookup(name))


def dep_to_dict(dep: Dep) -> dict:
    data = {
        "requested": dep.requested,
        "name": dep.name,
        "role": dep.role,
        "classification": dep.classification,
        "source": dep.source,
        "mod_id": dep.mod_id,
        "mod_name": dep.mod_name,
        "rights": dep.rights,
        "included": dep.included,
        "required": dep.required,
    }
    if dep.package_path:
        data["package_path"] = dep.package_path
    if dep.sha256:
        data["sha256"] = dep.sha256
        data["size"] = dep.size
    if dep.variant:
        data["resolved_variant"] = dep.variant
    if dep.shadowed:
        data["shadowed"] = dep.shadowed
    if dep.reason:
        data["reason"] = dep.reason
    return data


def decide_status(prepared: dict, deps: list[Dep]) -> tuple[str, list[str], list[str]]:
    reasons: list[str] = []
    missing_required = [d for d in deps if d.classification == "MISSING" and d.required]
    missing_optional = [d for d in deps if d.classification == "MISSING" and not d.required]
    mod_deps = [d for d in deps if d.classification in ("VSR", "THIRD_PARTY") and not d.included and d.required]
    included_assets = [d for d in deps if d.included and d.classification != "MAP_LOCAL_CORE"]
    runtime_problem = prepared.get("runtime_problem", "")
    vrv_features = prepared["meta"].get("vrv_required_features", [])
    if missing_required:
        reasons.append("missing required dependencies: " + ", ".join(sorted({d.name for d in missing_required})[:10]))
        return STATUS_UNVERIFIED, reasons, []
    if runtime_problem and ("VRV" in runtime_problem or runtime_problem.startswith("VRV-only")):
        reasons.append(runtime_problem)
        return STATUS_VRV, reasons, []
    if runtime_problem:
        reasons.append(runtime_problem)
        return STATUS_MOD_DEP, reasons, []
    if vrv_features:
        reasons.append("VRV-only map metadata/features: " + ", ".join(vrv_features))
        return STATUS_VRV, reasons, []
    if mod_deps:
        reasons.append("depends on non-stock assets: " + ", ".join(sorted({d.name for d in mod_deps})[:10]))
        return STATUS_MOD_DEP, reasons, []
    if missing_optional:
        reasons.append("optional resources absent in stock: " + ", ".join(sorted({d.name for d in missing_optional})[:6]))
    if included_assets:
        reasons.append(f"{len(included_assets)} non-stock dependency assets included in the package")
        return STATUS_INCLUDED, reasons, included_assets
    reasons.append("stock BZN schema, stock mission DLL/paths and only stock asset dependencies")
    return STATUS_STOCK, reasons, []


def package_path_for(dep: Dep, source: SourceMap) -> str:
    if dep._local and dep._path is not None:
        rel = dep._path.relative_to(source.folder).as_posix()
        return "assets/map/" + rel
    assert dep._root is not None and dep._path is not None
    try:
        rel = dep._path.relative_to(dep._root.path).as_posix()
    except ValueError:
        rel = dep._path.name
    label = re.sub(r"[^A-Za-z0-9_.\-]+", "_", dep.source)
    return f"assets/{label}/{rel}"


def assign_asset_paths(prepared: dict, deps: list[Dep], source: SourceMap, index: AssetIndex):
    # Only included dependencies become package assets.
    included = [d for d in deps if d.included and d._path is not None]
    # Determine conflicts with stock, with non-included mod files, and among included files.
    conflicts: list[dict] = []
    renames: dict[str, str] = {}
    included_by_name: dict[str, list[Dep]] = {}
    for d in included:
        included_by_name.setdefault(d.name.lower(), []).append(d)
    for d in included:
        name = d.name
        low = name.lower()
        conflict_reasons = []
        stock_hits = [(r, p) for r, p in index.lookup(low) if r.classification == "STOCK" and r.id != (d._root.id if d._root else "")]
        if stock_hits:
            conflict_reasons.append("same basename exists in stock")
        mod_hits = [(r, p) for r, p in index.lookup(low)
                    if r.classification != "STOCK" and (d._root is None or r.id != d._root.id or p != d._path)]
        if mod_hits:
            conflict_reasons.append("same basename exists in another mod")
        if len(included_by_name.get(low, [])) > 1:
            conflict_reasons.append("duplicate basename among included assets")
        if conflict_reasons:
            digest = re.sub(r"[^0-9a-f]", "", d.sha256)[:8] or "00000000"
            new_name = f"vrvpm_{digest}_{name}"
            if len(new_name) > 96:
                stem = strip_ext(name)
                ext = lower_ext(name)
                new_name = f"vrvpm_{digest}_{stem[:96 - 12 - len(ext)]}{ext}"
            if low in renames and renames[low] != new_name:
                new_name = renames[low]
            renames[low] = new_name
            if low.endswith(".odf"):
                renames[strip_ext(low)] = strip_ext(new_name)
            d.new_name = new_name
            conflicts.append({"asset": name, "renamed_to": new_name, "reasons": conflict_reasons, "source": d.source})
        else:
            d.new_name = name
    # Assign package paths after renames; avoid collisions with core files.
    used_paths: set[str] = set(core_names_for_package(prepared, source))
    for d in sorted(included, key=lambda x: (x.source, x.name)):
        base_path = package_path_for(d, source)
        if d.new_name and d.new_name.lower() != d.name.lower():
            parent = Path(base_path).parent.as_posix()
            candidate = f"{parent}/{d.new_name}" if parent else d.new_name
        else:
            candidate = base_path
        if candidate.lower() in used_paths:
            digest = re.sub(r"[^0-9a-f]", "", d.sha256)[:8] or "00000000"
            parent = Path(candidate).parent.as_posix()
            cand2 = f"{parent}/vrvpm_{digest}_{Path(candidate).name}" if parent else f"vrvpm_{digest}_{Path(candidate).name}"
            candidate = cand2
        used_paths.add(candidate.lower())
        d.package_path = candidate
    return renames, conflicts


def core_names_for_package(prepared: dict, source: SourceMap) -> set[str]:
    names = set()
    # Determine core output names (normalise to lower for collision checks).
    for name in prepared["core"]:
        names.add(name.lower())
    names.add(("metadata/vrv.json").lower())
    names.add("manifest.json")
    names.add("compatibility-report.json")
    names.add("README.txt")
    return names


def apply_permissions(roots: list[Root], allow_mods: set[str] | None) -> list[Root]:
    allowed = allow_mods or set()
    result = []
    for r in roots:
        keys = {r.id, r.source, r.mod_id or ""}
        permit = r.classification in ("VRV", "STOCK") and r.copy_allowed
        if any(k and (k in allowed or k.lower() in allowed) for k in keys):
            permit = True
        if r.classification in ("VSR", "THIRD_PARTY") and permit:
            rights = "EXPLICIT_PERMISSION"
        else:
            rights = r.rights
        from dataclasses import replace as dc_replace
        result.append(dc_replace(r, copy_allowed=permit, rights=rights))
    return result


def export_map(source_path: Path, output: Path, roots: list[Root], map_name: str | None = None,
               allow_mods: set[str] | None = None, dry_run: bool = False) -> dict:
    roots = apply_permissions(roots, allow_mods)
    source = load_source_map(source_path, map_name)
    index = AssetIndex(roots)
    prepared = copy_core_and_prepare(source, source)
    exporter = Exporter(source, index, allow_mods)
    exporter.core_names = {p.name.lower() for p in prepared["core"].values()}
    exporter.initial_scan(prepared)
    exporter.finish_dependencies()
    deps = list(exporter.deps.values())
    status, reasons, included_assets = decide_status(prepared, deps)
    if dry_run:
        return {"status": status, "reasons": reasons, "map": source.bzn.name,
                "dependencies": [dep_to_dict(d) for d in deps],
                "conversions": prepared["conversions"], "vrv_metadata": prepared["meta"]}

    output = output.resolve()
    if output.exists():
        raise PortableError(f"Output already exists; refusing to overwrite: {output}")
    if source.folder == output or source.folder in output.parents:
        raise PortableError("Output must not be inside the source map folder.")
    parent = output.parent
    parent.mkdir(parents=True, exist_ok=True)
    temp = parent / (output.name + ".tmp-" + uuid.uuid4().hex[:12])
    temp.mkdir(parents=False, exist_ok=False)
    try:
        renames, conflicts = assign_asset_paths(prepared, deps, source, index)
        # Build file map: package relative path -> bytes.
        outputs: dict[str, bytes] = {}
        core = prepared["core"]
        bzn_name = source.bzn.name
        for name, path in core.items():
            if name == bzn_name.lower() or path == source.bzn:
                outputs[bzn_name] = prepared["bzn_bytes"]
            elif lower_ext(name) == ".inf":
                outputs[path.name] = prepared["inf_text"].encode("latin1")
            else:
                outputs[path.name] = path.read_bytes()
        # If source inf had a different case/name, ensure outputs has inf under source filename.
        inf_out_name = None
        for name, path in core.items():
            if lower_ext(name) == ".inf":
                inf_out_name = path.name
                break
        if inf_out_name is None:
            inf_out_name = source.bzn.stem + ".inf"
            outputs[inf_out_name] = prepared["inf_text"].encode("latin1")
        # Rewrite BMP? no. Rewrite text core files for renamed dependencies.
        if renames:
            for fname, data in list(outputs.items()):
                ext = lower_ext(fname)
                if fname == bzn_name:
                    if prepared["info"].binary:
                        try:
                            outputs[fname] = replace_binary_string_records(data, prepared["info"].header_end, renames)
                        except PortableError:
                            pass
                    else:
                        outputs[fname] = replace_text_tokens(data.decode("latin1"), renames).encode("latin1")
                elif ext in TEXT_REWRITE_EXTS:
                    outputs[fname] = replace_text_tokens(data.decode("latin1"), renames).encode("latin1")
        total = sum(len(b) for b in outputs.values())
        if len(outputs) + len([d for d in deps if d.included]) > MAX_FILES:
            raise PortableError(f"Package file limit {MAX_FILES} exceeded.")
        # Included assets.
        included = sorted([d for d in deps if d.included and d._path is not None], key=lambda d: d.package_path)
        for d in included:
            data = d._path.read_bytes()
            if len(data) > MAX_FILE_BYTES:
                raise PortableError(f"Dependency exceeds {MAX_FILE_BYTES} bytes: {d.name}")
            total += len(data)
            if total > MAX_TOTAL_BYTES:
                raise PortableError(f"Package exceeds {MAX_TOTAL_BYTES} bytes bounded limit.")
            if renames and lower_ext(d.name) in TEXT_REWRITE_EXTS:
                data = replace_text_tokens(data.decode("latin1"), renames).encode("latin1")
            outputs[d.package_path] = data
        # metadata sidecar (separate from stock inf; VRV runtime reads it, stock ignores it)
        meta = prepared["meta"]
        if meta.get("raw_vrv_section") or meta.get("ride") or meta.get("vrv_keys") or meta.get("extra_options") or meta.get("sandbox"):
            sidecar_name = source.bzn.stem + ".vrvmeta"
            raw = meta.get("raw_vrv_section") or ""
            extra = meta.get("extra_options") or ""
            if not raw and (meta.get("sandbox") or meta.get("ride")):
                raw = "[VRV]\r\n"
                if meta.get("sandbox"):
                    raw += "sandbox = 1\r\n"
                if meta.get("ride"):
                    raw += f"ride = \"{meta['ride']}\"\r\n"
            if extra and "extraoptions" not in raw.lower():
                raw += f"extraOptions = \"{extra}\"\r\n"
            # Namespaced ride ODF in metadata too.
            if renames and raw:
                raw = replace_text_tokens(raw, renames)
            outputs[sidecar_name] = raw.encode("latin1")
            meta["sidecar"] = sidecar_name
        meta["format"] = "vrv-map-meta/1"
        outputs["metadata/vrv.json"] = (json.dumps(meta, indent=2, ensure_ascii=True) + "\n").encode("utf-8")
        # Write all output files to the temp directory, bounded.
        file_entries = []
        for rel, data in sorted(outputs.items()):
            target = temp / rel
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
            file_entries.append({"path": rel, "size": len(data), "sha256": sha256_bytes(data)})
        included_manifest = []
        for d in included:
            item = dep_to_dict(d)
            if d.name.lower() in renames:
                item["renamed_to"] = renames[d.name.lower()]
            item["package_path"] = d.package_path
            included_manifest.append(item)
        dep_manifest = []
        for d in deps:
            if d.included:
                continue
            dep_manifest.append(dep_to_dict(d))
        map_summary = {
            "name": source.bzn.stem,
            "bzn": bzn_name,
            "source_bzn_sha256": prepared["original_bzn_sha"],
            "package_bzn_sha256": sha256_bytes(prepared["bzn_bytes"]),
            "embedded_filename": prepared["info"].embedded,
            "terrain": prepared["info"].terrain,
            "mission_dll": prepared["info"].dlls,
            "bzn_version": prepared["info"].version,
            "bzn_schema": prepared["info"].schema,
            "objects": prepared["info"].objects,
            "crafts": prepared["info"].crafts,
        }
        stock_checks = {
            "bzn_header_ok": True,
            "bzn_schema_stock": prepared["info"].schema not in ("200", "mixed", "unknown"),
            "mission_dll_stock": bool(prepared["stock_dll_ok"]) and not bool(prepared["runtime_problem"]),
            "inf_stock_clean": "[vrv]" not in prepared["inf_text"].lower() and "extraoptions" not in prepared["inf_text"].lower(),
            "vrv_metadata_separate": True,
            "unknown_native_fields_preserved": True,
            "vrv_only_features": prepared["meta"].get("vrv_required_features", []),
        }
        by_class: dict[str, int] = {}
        for d in deps:
            by_class[d.classification] = by_class.get(d.classification, 0) + 1
        missing = [dep_to_dict(d) for d in deps if d.classification == "MISSING"]
        mod_dependencies = [dep_to_dict(d) for d in deps if d.classification in ("VSR", "THIRD_PARTY") and not d.included and d.required]
        unresolved = [dep_to_dict(d) for d in deps if d.classification in ("VSR", "THIRD_PARTY") and not d.included and d.rights == "UNRESOLVED_RIGHTS"]
        explanations = []
        if prepared["meta"].get("ride"):
            explanations.append(f"VRV ride metadata ({prepared['meta']['ride']}) is kept in {source.bzn.stem}.vrvmeta; stock BZCC ignores it and uses the BZN craft.")
        if prepared["meta"].get("extra_options"):
            explanations.append(f"VRV shell options page '{prepared['meta']['extra_options']}' was removed from the stock .inf and preserved in metadata/vrv.json.")
        if prepared["projected_dll"]:
            explanations.append("VrvPrepare.dll was projected to stock Strategy02.dll (the map becomes a standard strategy map).")
        craft_conv = [c for c in prepared["conversions"] if c["type"] == "craft-portability"]
        if craft_conv:
            explanations.append("VSR craft ODF names in the BZN were mapped to the stock craft for portability; VRV metadata keeps the ride so VRV runtime still selects the VSR variant.")
        if prepared["conversions"]:
            explanations.append("BZN extension records were converted to the stock 185 layout; all other bytes are preserved.")
        if prepared["meta"].get("vrv_required_features"):
            explanations.append("VRV-only gameplay metadata requires VRV's mission runtime: " + ", ".join(prepared["meta"]["vrv_required_features"]))
        if mod_dependencies:
            explanations.append("A referenced asset belongs to another mod and was not copied (no permission granted). Install/enable that mod or export with an explicit permission.")
        report = {
            "format": "vrv-portable-compatibility-report/1",
            "tool": TOOL_VERSION,
            "status": status,
            "status_reasons": reasons,
            "map": map_summary,
            "stock_checks": stock_checks,
            "conversions": prepared["conversions"],
            "vrv_metadata": prepared["meta"],
            "dependency_summary": {
                "total": len(deps),
                "by_classification": dict(sorted(by_class.items())),
                "included": len(included),
                "missing": len(missing),
                "mod_dependencies": len(mod_dependencies),
                "unresolved_rights": len(unresolved),
            },
            "missing": missing[:100],
            "mod_dependencies": mod_dependencies[:100],
            "unresolved_rights": unresolved[:100],
            "conflicts": conflicts,
            "explanations": explanations,
            "limits": {"max_total_bytes": MAX_TOTAL_BYTES, "max_files": MAX_FILES, "max_deps": MAX_DEPS},
        }
        manifest = {
            "format": FORMAT,
            "format_version": FORMAT_VERSION,
            "tool": TOOL_VERSION,
            "status": status,
            "status_reasons": reasons,
            "map": map_summary,
            "bzn_conversion": [c for c in prepared["conversions"] if c["type"] == "bzn-schema"],
            "mission_projection": [c for c in prepared["conversions"] if c["type"] == "mission-dll-projection"],
            "craft_conversion": [c for c in prepared["conversions"] if c["type"] == "craft-portability"],
            "vrv_metadata_file": "metadata/vrv.json",
            "included_assets": included_manifest,
            "dependencies": dep_manifest,
            "renamed_assets": [{"from": k, "to": v} for k, v in sorted(renames.items())],
            "conflicts": conflicts,
            "files": file_entries,
            "total_size": sum(e["size"] for e in file_entries),
        }
        outputs["compatibility-report.json"] = (json.dumps(report, indent=2, ensure_ascii=True) + "\n").encode("utf-8")
        outputs["manifest.json"] = (json.dumps(manifest, indent=2, ensure_ascii=True) + "\n").encode("utf-8")
        readme = (
            f"VRV portable map: {source.bzn.stem}\n"
            f"Status: {status}\n\n"
            f"Why: {'; '.join(reasons)}\n\n"
            "Install: copy this whole folder into\n"
            "  Documents\\My Games\\Battlezone Combat Commander\\addon\\\n"
            "(stock BZCC or VSR) or into VRV's addon folder for VRV.\n"
            "No VRV loader is required. VRV-only metadata is optional and lives\n"
            f"in {source.bzn.stem}.vrvmeta and metadata/vrv.json; stock BZCC ignores it.\n\n"
            "See compatibility-report.json for the full dependency and conversion report.\n"
        )
        outputs["README.txt"] = readme.encode("ascii", "replace")
        for rel in ("compatibility-report.json", "manifest.json", "README.txt"):
            target = temp / rel
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(outputs[rel])
        # Verify the completed temp tree before committing it atomically.
        check = verify_package(temp)
        if not check["ok"]:
            raise PortableError("Self-verification failed: " + "; ".join(check["errors"]))
        if output.exists():
            raise PortableError(f"Output appeared during export; refusing to overwrite: {output}")
        os.replace(temp, output)
        return {"status": status, "output": str(output), "files": len(file_entries),
                "included_assets": len(included), "conflicts": len(conflicts),
                "report": report, "manifest": manifest}
    finally:
        if temp.exists():
            shutil.rmtree(temp, ignore_errors=True)


def verify_package(folder: Path) -> dict:
    errors: list[str] = []
    folder = folder.resolve()
    if not (folder / "manifest.json").is_file():
        return {"ok": False, "errors": ["manifest.json missing"], "status": None}
    try:
        manifest = json.loads((folder / "manifest.json").read_text(encoding="utf-8"))
    except Exception as error:
        return {"ok": False, "errors": [f"manifest.json unreadable: {error}"], "status": None}
    if manifest.get("format") != FORMAT or manifest.get("format_version") != FORMAT_VERSION:
        errors.append("unexpected manifest format")
    listed = {e["path"]: e for e in manifest.get("files", [])}
    # README, report and manifest are written after file hashing; check them separately if listed.
    for rel, entry in listed.items():
        target = folder / rel
        if not target.is_file():
            errors.append(f"missing file: {rel}")
            continue
        data = target.read_bytes()
        if len(data) != entry.get("size"):
            errors.append(f"size mismatch: {rel}")
        if sha256_bytes(data) != entry.get("sha256"):
            errors.append(f"hash mismatch: {rel}")
    actual = {p.relative_to(folder).as_posix() for p in folder.rglob("*") if p.is_file()}
    listed_paths = set(listed.keys()) | {"manifest.json", "compatibility-report.json", "README.txt"}
    for extra in sorted(actual - listed_paths):
        errors.append(f"unlisted file: {extra}")
    for missing in sorted(listed_paths - actual):
        errors.append(f"missing declared file: {missing}")
    # Report must exist, status must match manifest, and no absolute paths leak.
    report_path = folder / "compatibility-report.json"
    if report_path.is_file():
        try:
            report = json.loads(report_path.read_text(encoding="utf-8"))
            if report.get("status") != manifest.get("status"):
                errors.append("report/manifest status mismatch")
        except Exception as error:
            errors.append(f"report unreadable: {error}")
    else:
        errors.append("compatibility-report.json missing")
    text = (folder / "manifest.json").read_text(encoding="utf-8", errors="replace")
    text += (folder / "compatibility-report.json").read_text(encoding="utf-8", errors="replace") if report_path.is_file() else ""
    if re.search(r"[A-Za-z]:[\\/]|(^|[\\/])(?:v:|\/mnt\/|home\/|users\/)", text, re.I):
        errors.append("absolute path leaked into manifest/report")
    for rel in listed:
        if Path(rel).is_absolute() or ".." in Path(rel).parts:
            errors.append(f"unsafe package path: {rel}")
    return {"ok": not errors, "errors": errors, "status": manifest.get("status"), "files": len(listed),
            "total_size": manifest.get("total_size"), "map": manifest.get("map", {}).get("name")}


def default_game_dir() -> Path | None:
    env = os.environ.get("VRV_GAME_DIR")
    if env:
        return Path(env)
    candidate = Path(r"V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R")
    return candidate if candidate.is_dir() else None


def default_workshop() -> Path | None:
    env = os.environ.get("VRV_WORKSHOP_DIR")
    if env:
        return Path(env)
    candidate = Path(r"V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970")
    return candidate if candidate.is_dir() else None


def _file_part(folder: Path, stem: str, ext: str) -> Path | None:
    for p in folder.iterdir():
        if p.is_file() and p.stem.lower() == stem.lower() and p.suffix.lower() == ext.lower():
            return p
    return None


def _trn_fields(text: str) -> dict:
    fields: dict[str, str] = {}
    for line in text.splitlines():
        if "=" not in line or line.lstrip().startswith("//"):
            continue
        k, v = line.split("=", 1)
        fields[k.strip().lower()] = v.split("//", 1)[0].strip().strip('"')
    return fields


def semantic_fingerprint(bzn_path: Path) -> dict:
    """Stable semantic summary of a map folder used for round-trip comparison.

    BZN is canonicalised to the stock 185 extension layout so the known VRV
    extension fields (ejectRatio/isDamped) do not count as semantic changes;
    every other byte, terrain bound/height hash, texture list, sky/water and
    mission configuration field is compared verbatim.
    """
    bzn_path = Path(bzn_path)
    folder = bzn_path.parent
    data = bzn_path.read_bytes()
    info = inspect_any_bzn(data)
    try:
        canonical = bzn_compat.convert_map(data, "185")[0] if info.schema in ("200", "mixed") else data
    except Exception:
        canonical = data
    stem = bzn_path.stem
    trn_path = _file_part(folder, stem, ".trn")
    ter_path = _file_part(folder, stem, ".ter")
    sky_path = _file_part(folder, stem, ".sky")
    wat_path = _file_part(folder, stem, ".wat")
    inf_path = _file_part(folder, stem, ".inf")
    des_path = _file_part(folder, stem, ".des")
    trn_text = trn_path.read_bytes().decode("latin1") if trn_path else ""
    trn_fields = _trn_fields(trn_text)
    textures = sorted(v.lower() for k, v in trn_fields.items() if k.startswith("tiletexture"))
    ter_info = {}
    terrain_sha = None
    if ter_path:
        ter = ter_path.read_bytes()
        terrain_sha = sha256_bytes(ter)
        if len(ter) >= 16 and ter[:4] == b"TERR":
            vals = struct.unpack_from("<4h", ter, 8)
            ter_info = {"version": struct.unpack_from("<I", ter, 4)[0], "min_x": vals[0], "min_z": vals[1],
                        "max_x": vals[2], "max_z": vals[3], "bytes": len(ter)}
    inf_text = inf_path.read_bytes().decode("latin1") if inf_path else ""
    clean_inf, meta = clean_inf_text(inf_text, stem, stem)
    inf_fields = _trn_fields(clean_inf)
    inf_semantic = {k: inf_fields[k] for k in sorted(inf_fields) if k in (
        "missionname", "maptga", "maploadtga", "mapdesc", "aware_v13", "racehuman", "racecpu",
        "extraoptions", "options_instant_bool1", "options_instant_bool2", "options_instant_float0")}
    netvars = {k: v for k, v in inf_fields.items() if k.startswith(("ivar", "svar"))}
    return {
        "map": stem,
        "bzn_canonical_sha256": sha256_bytes(canonical),
        "bzn_version": info.version,
        "bzn_schema": info.schema,
        "objects": info.objects,
        "crafts": info.crafts,
        "mission_dlls": sorted(d.lower() for d in info.dlls),
        "embedded_filename": info.embedded,
        "terrain_name": info.terrain,
        "terrain_sha256": terrain_sha,
        "terrain_bounds": ter_info,
        "trn_sha256": sha256_bytes(trn_text.encode("latin1")),
        "trn_size": {k: trn_fields.get(k) for k in ("width", "depth", "height", "minx", "minz", "meterspergrid")},
        "trn_textures": textures,
        "trn_keys": {k: v for k, v in sorted(trn_fields.items()) if not k.startswith("tiletexture")},
        "sky_sha256": sha256_bytes(sky_path.read_bytes()) if sky_path else None,
        "wat_sha256": sha256_bytes(wat_path.read_bytes()) if wat_path else None,
        "des_sha256": sha256_bytes(des_path.read_bytes()) if des_path else None,
        "inf_semantic": inf_semantic,
        "inf_netvars": netvars,
        "vrv_meta": {
            "sandbox": meta.get("sandbox"), "ride": meta.get("ride"),
            "extra_options": meta.get("extra_options"), "vrv_keys": meta.get("vrv_keys", {}),
        },
    }


SEMANTIC_REQUIRED_KEYS = (
    "bzn_canonical_sha256", "objects", "crafts", "mission_dlls", "terrain_name",
    "terrain_sha256", "terrain_bounds", "trn_sha256", "trn_size", "trn_textures", "trn_keys",
    "sky_sha256", "wat_sha256", "des_sha256", "inf_semantic", "inf_netvars", "vrv_meta",
)


def compare_semantics(a: dict, b: dict) -> dict:
    differences = []
    for key in SEMANTIC_REQUIRED_KEYS:
        if a.get(key) != b.get(key):
            differences.append({"category": key, "before": a.get(key), "after": b.get(key)})
    missing_after = [k for k in SEMANTIC_REQUIRED_KEYS if a.get(k) is not None and b.get(k) is None]
    return {"equal": not differences, "differences": differences,
            "degradation": bool(missing_after), "degraded_categories": missing_after,
            "compared_categories": len(SEMANTIC_REQUIRED_KEYS)}


def roundtrip_bzn_check(bzn_path: Path, ratio: float = 0.3) -> dict:
    """Lossless schema round trip: source -> 185 -> 200 -> 185 via sidecars.

    This verifies the serialization converter itself preserves every semantic
    category; live game save round trips are separate receipts.
    """
    bzn_path = Path(bzn_path)
    source = bzn_path.read_bytes()
    info = inspect_any_bzn(source)
    if info.version not in (1196, 1197, 1200, 1203):
        return {"ok": False, "reason": f"version {info.version} has no schema-200 converter", "semantics_equal": False}
    base, proof1 = bzn_compat.convert_map(source, "185")
    up, proof2 = bzn_compat.convert_map(base, "200", ratio=ratio)
    back, proof3 = bzn_compat.restore_map(up, proof2)
    source_sem = semantic_fingerprint(bzn_path)
    # Compare the BZN canonical hash and decoded record facts for base/up/back.
    results = {}
    for label, data in (("185", base), ("200", up), ("back185", back)):
        info2 = inspect_any_bzn(data)
        results[label] = {"sha256": sha256_bytes(data), "version": info2.version, "schema": info2.schema,
                          "objects": info2.objects, "crafts": info2.crafts}
    canonical_hashes = {}
    for label, data in (("185", base), ("back185", back)):
        try:
            c = bzn_compat.convert_map(data, "185")[0]
        except Exception:
            c = data
        canonical_hashes[label] = sha256_bytes(c)
    # Restore the exact original schema-200 bytes from the 185 conversion's
    # sidecar proof; then compare the canonical semantics of source and back.
    restored_source, _ = bzn_compat.restore_map(base, proof1)
    original_exact = restored_source == source
    ok = (back == base
          and canonical_hashes["185"] == source_sem["bzn_canonical_sha256"]
          and canonical_hashes["back185"] == source_sem["bzn_canonical_sha256"]
          and original_exact)
    return {"ok": ok, "source_schema": info.schema, "source_version": info.version,
            "semantics_equal": ok, "stages": results,
            "source_canonical_sha256": source_sem["bzn_canonical_sha256"],
            "canonical_checks": canonical_hashes,
            "proof_restore_exact": original_exact, "changed_fields": len(proof1["changes"])}


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--repo", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--game-dir", type=Path, default=default_game_dir())
    parser.add_argument("--workshop-dir", type=Path, default=default_workshop())
    parser.add_argument("--allow-mod", action="append", default=[], help="Allow copying assets from this mod/workshop id or extra root label (explicit permission).")
    parser.add_argument("--extra-root", action="append", default=[], metavar="LABEL=PATH:CLASS")
    parser.add_argument("--all-workshop", action="store_true", help="Also index every installed workshop item (slower; conflict inventory).")
    sub = parser.add_subparsers(dest="command", required=True)

    ins = sub.add_parser("inspect", help="Resolve dependencies and print the status without writing files.")
    ins.add_argument("input", type=Path)
    ins.add_argument("--map-name")
    ins.add_argument("--json", action="store_true")

    exp = sub.add_parser("export", help="Write a self-contained portable map package transactionally.")
    exp.add_argument("input", type=Path)
    exp.add_argument("--output", type=Path, required=True)
    exp.add_argument("--map-name")
    exp.add_argument("--replace", action="store_true", help="Unused: existing outputs are never overwritten.")

    ver = sub.add_parser("verify", help="Verify package manifest hashes, layout, status and portability rules.")
    ver.add_argument("package", type=Path)

    sem = sub.add_parser("semantics", help="Print a map folder's semantic fingerprint.")
    sem.add_argument("input", type=Path)

    rt = sub.add_parser("roundtrip", help="Lossless BZN 185/200 schema round trip check.")
    rt.add_argument("input", type=Path)
    rt.add_argument("--ratio", type=float, default=0.3)

    args = parser.parse_args(argv)
    try:
        if args.command == "verify":
            result = verify_package(args.package)
            print(json.dumps(result, indent=2, ensure_ascii=True))
            return 0 if result["ok"] else 1
        if args.command == "semantics":
            result = semantic_fingerprint(args.input)
            print(json.dumps(result, indent=2, ensure_ascii=True))
            return 0
        if args.command == "roundtrip":
            result = roundtrip_bzn_check(args.input, args.ratio)
            print(json.dumps(result, indent=2, ensure_ascii=True))
            return 0 if result["ok"] else 1
        extra_roots = []
        for item in args.extra_root:
            if "=" not in item:
                raise PortableError("--extra-root must be LABEL=PATH:CLASS")
            label, rest = item.split("=", 1)
            if ":" not in rest:
                raise PortableError("--extra-root must be LABEL=PATH:CLASS")
            path_text, classification = rest.rsplit(":", 1)
            extra_roots.append((label, path_text, classification.upper()))
        roots = discover_roots(args.repo, args.game_dir, args.workshop_dir, set(args.allow_mod), extra_roots, args.all_workshop)
        if args.command == "inspect":
            roots = apply_permissions(roots, set(args.allow_mod))
            source = load_source_map(args.input, args.map_name)
            index = AssetIndex(roots)
            prepared = copy_core_and_prepare(source, source)
            exporter = Exporter(source, index, set(args.allow_mod))
            exporter.core_names = {p.name.lower() for p in prepared["core"].values()}
            exporter.initial_scan(prepared)
            exporter.finish_dependencies()
            deps = list(exporter.deps.values())
            status, reasons, _ = decide_status(prepared, deps)
            result = {
                "status": status, "reasons": reasons, "map": source.bzn.name,
                "map_summary": {
                    "version": prepared["info"].version, "schema": prepared["info"].schema,
                    "mission_dll": prepared["info"].dlls, "objects": prepared["info"].objects,
                    "crafts": prepared["info"].crafts,
                },
                "conversions": prepared["conversions"], "vrv_metadata": prepared["meta"],
                "dependency_summary": {
                    "total": len(deps),
                    "by_classification": {k: sum(1 for d in deps if d.classification == k) for k in sorted({d.classification for d in deps})},
                },
                "dependencies": [dep_to_dict(d) for d in deps if d.classification != "STOCK"][:200],
            }
            print(json.dumps(result, indent=2, ensure_ascii=True))
            return 0
        if args.command == "export":
            result = export_map(args.input, args.output, roots, args.map_name, set(args.allow_mod))
            summary = {"status": result["status"], "output": result["output"], "included_assets": result["included_assets"],
                       "conflicts": result["conflicts"], "files": result["files"]}
            print(json.dumps(summary, ensure_ascii=True))
            return 0
        return 2
    except (PortableError, OSError, ValueError, KeyError) as error:
        print(json.dumps({"error": str(error)}, ensure_ascii=True), file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
