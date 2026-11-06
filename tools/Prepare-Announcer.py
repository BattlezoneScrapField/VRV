"""Inventory local voices; derive deterministic PCM16 mono without touching sources.

No voices belong in the release. Output is a user profile Announcer directory.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import io
import shutil
import struct
import subprocess
import wave
from pathlib import Path

SCHEMA = 1
SETTINGS_HEADER = "VRV-ANNOUNCER 3"
CONVERSION = "pcm16-mono-average-v1; preserve rate/frames; no gain"
EVENT_HINTS = {
    "firstblood": "firstblood", "doublekill": "double", "triplekill": "triple",
    "ultrakill": "ultra", "multikill": "multi", "monsterkill": "ultra",
    # T-649: no separate Killing Spree..Godlike events; their clips name spree tiers.
    "killingspree": "combo3", "rampage": "combo4", "unstoppable": "combo6",
    "godlike": "combo10", "dominating": "domination", "humiliation": "humiliation",
    "quadrakill": "multi", "pentakill": "ultra", "hexakill": "ultra",
    "shutdown": "shutdown", "revenge": "revenge", "vengeance": "revenge",
    "payback": "revenge", "retribution": "revenge", "teamkill": "teamkill",
}


FOLDERS = {
    "1_firstblood": "firstblood", "2_doublekill": "double", "3_triplekill": "triple",
    "4_quadrakill": "multi", "5_pentakill": "ultra", "ace": "ace",
    **{f"combo_{i}+": f"combo{i}" for i in range(3, 11)},
    "leaved_solo": "last_alive", "lose": "lose", "win": "win", "sniped": "sniped", "teamkiller": "teamkill",
    "humiliation": "humiliation",
}
HITMARKS = {"hit_mark", "hit_crit", "hit_kill"}


def assignment(rel: str) -> tuple[str, str]:
    parts = Path(rel).parts
    # Folder meaning wins over individual clip names (e.g. multikill in doublekill).
    folder = parts[0].lower() if len(parts) > 1 else ""
    if folder in FOLDERS:
        return FOLDERS[folder], folder
    if len(parts) > 2 and folder == "hitmark" and parts[1].lower() in HITMARKS:
        return parts[1].lower(), parts[1].lower()
    category = next((v for k, v in EVENT_HINTS.items() if k in rel.lower()), "unassigned")
    return category, ""


def pcm_samples(data: bytes, width: int) -> list[int]:
    if width not in (1, 2, 3, 4) or len(data) % width:
        raise ValueError("unsupported or truncated PCM sample data")
    if width == 1:
        return [x - 128 for x in data]
    return [int.from_bytes(data[i:i + width], "little", signed=True)
            for i in range(0, len(data), width)]


def reusable(row: dict, cache: Path, digest: str) -> bool:
    if row.get("status") != "ready" or row.get("sha256") != digest or cache.is_symlink():
        return False
    try:
        if hashlib.sha256(cache.read_bytes()).hexdigest() != row.get("cache_sha256"):
            return False
        with wave.open(str(cache), "rb") as wav:
            return (wav.getnchannels(), wav.getsampwidth(), wav.getframerate(), wav.getnframes(), wav.getcomptype()) == (
                1, 2, row.get("sample_rate"), row.get("frames"), "NONE")
    except (OSError, wave.Error, EOFError):
        return False


def write_metadata(path: Path, text: str) -> None:
    temp = path.with_name(path.name + ".tmp")
    temp.write_text(text, encoding="utf-8")
    temp.replace(path)


def prepare(source: Path, output: Path, *, rebuild: bool = False, hitmarks: Path | None = None, use_folders: bool = False) -> dict:
    source, output = source.resolve(strict=True), output.resolve()
    if output == source or source in output.parents or output in source.parents:
        raise ValueError("source and output trees must be disjoint")
    output.mkdir(parents=True, exist_ok=True)
    previous = {}
    try:
        old = json.loads((output / "manifest.json").read_text(encoding="utf-8"))
        if old.get("schema") == SCHEMA and old.get("conversion") == CONVERSION:
            previous = {row["path"]: row for row in old.get("assets", []) if isinstance(row, dict) and "path" in row}
    except (OSError, ValueError, AttributeError):
        pass
    assets, defaults, groups, pools = [], {}, {}, {}
    paths = [(p, p.relative_to(source).as_posix()) for p in source.rglob("*")]
    if hitmarks is not None:
        hitmarks = hitmarks.resolve(strict=True)
        if output == hitmarks or hitmarks in output.parents or output in hitmarks.parents:
            raise ValueError("hitmark source and output trees must be disjoint")
        paths += [(p, "hitmark/" + p.relative_to(hitmarks).as_posix()) for p in hitmarks.rglob("*")
                  if len(p.relative_to(hitmarks).parts) > 1 and p.relative_to(hitmarks).parts[0].lower() in HITMARKS]
    for path, rel in sorted(paths, key=lambda entry: entry[1].casefold()):
        if not path.is_file():
            continue
        if path.is_symlink() or not any(root is not None and root in path.resolve().parents for root in (source, hitmarks)):
            raise ValueError(f"source escape: {path}")
        original = path.read_bytes()
        digest = hashlib.sha256(original).hexdigest()
        if path.suffix.lower() not in {".wav", ".mp3", ".ogg", ".flac"}:
            continue
        category, pool = assignment(rel)
        row = dict(path=rel, sha256=digest, bytes=len(original), category=category,
                   licensing="unknown; local use only; not redistributable", status="unsupported")
        groups.setdefault(digest, []).append(rel)
        cache_name = "vrv_ann_" + digest[:24] + "_pcm16m_v1.wav"
        if category in HITMARKS:
            cache_name = "vrv_" + category + "_" + digest[:24] + "_pcm16m_v1.wav"
        cache = output / cache_name
        old_row = previous.get(rel, {})
        if not rebuild and reusable(old_row, cache, digest):
            row = dict(old_row, category=category, pool=pool, cache=cache_name)
            assets.append(row)
            if pool:
                pools.setdefault(pool, []).append(cache_name)
            if category != "unassigned":
                defaults.setdefault(category, "@" + pool if pool else cache_name)
            continue
        try:
            decoded = None
            if path.suffix.lower() != ".wav":
                if not shutil.which("ffmpeg") or not shutil.which("ffprobe"):
                    raise ValueError("ffmpeg/ffprobe unavailable for compressed source")
                probe = json.loads(subprocess.run(["ffprobe", "-v", "error", "-show_streams", "-show_format", "-of", "json", str(path)],
                                                 check=True, capture_output=True, timeout=30).stdout)
                streams = [s for s in probe["streams"] if s.get("codec_type") == "audio"]
                if len(streams) != 1:
                    raise ValueError("exactly one audio stream required")
                row["source_format"] = streams[0]
                row["decoder"] = subprocess.run(["ffmpeg", "-version"], check=True, capture_output=True, timeout=10).stdout.decode().splitlines()[0]
                decoded = subprocess.run(["ffmpeg", "-v", "error", "-i", str(path), "-map", "0:a:0", "-f", "wav", "-acodec", "pcm_s16le", "pipe:1"],
                                         check=True, capture_output=True, timeout=60).stdout
            with wave.open(io.BytesIO(decoded) if decoded is not None else str(path), "rb") as wav:
                channels, width, rate, frames = wav.getnchannels(), wav.getsampwidth(), wav.getframerate(), wav.getnframes()
                if wav.getcomptype() != "NONE" or channels < 1 or channels > 8 or not 8000 <= rate <= 192000:
                    raise ValueError("unsupported PCM format")
                data = wav.readframes(frames)
                if decoded is not None:
                    frames = len(data) // (width * channels) # pipe WAVE uses an unknown RIFF length
                if len(data) != frames * width * channels:
                    raise ValueError("truncated PCM frames")
            samples = pcm_samples(data, width)
            scale = float(1 << (width * 8 - 1))
            peak = max((abs(v) for v in samples), default=0) / scale
            rms = math.sqrt(sum((v / scale) ** 2 for v in samples) / max(1, len(samples)))
            # Integer averaging towards zero, fixed width conversion; never normalize/clamp gain.
            mono = [max(-32768, min(32767, int(sum(samples[i:i + channels]) * 32768 / (scale * channels))))
                    for i in range(0, len(samples), channels)]
            if peak and not any(mono):
                raise ValueError("complete channel cancellation; choose another source")
            temp = cache.with_suffix(".tmp")
            with wave.open(str(temp), "wb") as wav:
                wav.setparams((1, 2, rate, frames, "NONE", "not compressed"))
                wav.writeframes(struct.pack("<" + "h" * len(mono), *mono))
            temp.replace(cache)
            row.update(container=probe["format"].get("format_name", "compressed") if decoded is not None else "RIFF/WAVE",
                       codec=streams[0].get("codec_name") if decoded is not None else "PCM",
                       sample_rate=rate, channels=channels,
                       bit_depth=None if decoded is not None else width * 8, frames=frames, duration=frames / rate, peak=peak, rms=rms,
                       pool=pool, cache=cache_name, cache_sha256=hashlib.sha256(cache.read_bytes()).hexdigest(), status="ready")
            if pool:
                pools.setdefault(pool, []).append(cache_name)
            if category != "unassigned":
                defaults.setdefault(category, "@" + pool if pool else cache_name)
        except (wave.Error, ValueError, EOFError, OSError, subprocess.SubprocessError) as exc:
            row.update(status="unreadable", error=str(exc))
        assets.append(row)
    # Keep the requested canonical aliases for inspection/compatibility, but
    # play content-specific names: game streams already contain hit_mark.wav.
    for kind in sorted(HITMARKS):
        row = next((a for a in assets if a["category"] == kind and a["status"] == "ready"), None)
        if row:
            alias = output / (kind + ".wav")
            data = (output / row["cache"]).read_bytes()
            if not alias.exists() or alias.read_bytes() != data:
                temp = alias.with_suffix(".tmp")
                temp.write_bytes(data)
                temp.replace(alias)
    # Humiliation (PvP / environmental local death) speaks the defeat voice
    # (LOSE/humiliation.wav) unless a humiliation folder or clip exists.
    if "humiliation" not in defaults and "lose" in defaults:
        defaults["humiliation"] = defaults["lose"]
    write_metadata(output / "pools.txt", "".join(f"{pool}={name}\n" for pool, names in sorted(pools.items()) for name in dict.fromkeys(names)))
    manifest = dict(schema=SCHEMA, conversion=CONVERSION,
                    assets=assets, duplicates=[v for v in groups.values() if len(v) > 1])
    write_metadata(output / "manifest.json", json.dumps(manifest, ensure_ascii=False, indent=2) + "\n")
    write_metadata(output / "catalog.txt", "".join(f"{a['cache']}={a['path']}\n" for a in assets if a["status"] == "ready"))
    suggestions = "# VRV announcer mapping v1: event=cache filename (local only)\n" + "".join(
        f"{key}={value}\n" for key, value in sorted(defaults.items()))
    write_metadata(output / "suggested-mapping.txt", suggestions)
    write_metadata(output / "folder-mapping.txt", suggestions)
    # Existing user mappings survive repeated inventory/cache refreshes.
    mapping = output / "mapping.txt"
    if not mapping.exists():
        write_metadata(mapping, suggestions)
    if use_folders:
        settings = output / "settings.txt"
        # An older file keeps its header: the DLL moves its old defaults on load.
        text = settings.read_text(encoding="utf-8") if settings.exists() else SETTINGS_HEADER + "\n"
        if text.splitlines()[0] not in ("VRV-ANNOUNCER 1", "VRV-ANNOUNCER 2", SETTINGS_HEADER):
            raise ValueError("cannot apply folder mappings to unsupported settings")
        events = set(FOLDERS.values()) | set(EVENT_HINTS.values()) | {"suicide"}
        values = {key + ".sound": defaults.get(key, "") for key in events if key not in HITMARKS}
        values["humanShips"] = "1"
        lines = []
        for line in text.splitlines():
            key = line.split("=", 1)[0]
            lines.append(key + "=" + values.pop(key) if key in values else line)
        lines += [key + "=" + value for key, value in sorted(values.items())]
        write_metadata(settings, "\n".join(lines) + "\n")
    return manifest


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--rebuild", action="store_true", help="rebuild even hash-verified compatible cache files")
    parser.add_argument("--hitmarks", type=Path, help="optional sound/hitmark root; only the three event subfolders are used")
    parser.add_argument("--use-folders", action="store_true", help="apply folder sound selections while preserving all other settings")
    args = parser.parse_args()
    result = prepare(args.source, args.output, rebuild=args.rebuild, hitmarks=args.hitmarks, use_folders=args.use_folders)
    print(json.dumps(dict(assets=len(result["assets"]), ready=sum(a["status"] == "ready" for a in result["assets"]),
                          duplicates=len(result["duplicates"]), output=str(args.output))))
