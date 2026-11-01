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
EVENT_HINTS = {
    "firstblood": "firstblood", "doublekill": "double", "triplekill": "triple",
    "ultrakill": "ultra", "multikill": "multi", "monsterkill": "monster",
    "killingspree": "spree", "rampage": "rampage", "unstoppable": "unstoppable",
    "godlike": "godlike", "dominating": "domination", "humiliation": "death",
}


def pcm_samples(data: bytes, width: int) -> list[int]:
    if width not in (1, 2, 3, 4) or len(data) % width:
        raise ValueError("unsupported or truncated PCM sample data")
    if width == 1:
        return [x - 128 for x in data]
    return [int.from_bytes(data[i:i + width], "little", signed=True)
            for i in range(0, len(data), width)]


def prepare(source: Path, output: Path) -> dict:
    source, output = source.resolve(strict=True), output.resolve()
    if output == source or source in output.parents or output in source.parents:
        raise ValueError("source and output trees must be disjoint")
    output.mkdir(parents=True, exist_ok=True)
    assets, defaults, groups = [], {}, {}
    for path in sorted(source.rglob("*"), key=lambda p: p.relative_to(source).as_posix().casefold()):
        if not path.is_file():
            continue
        if path.is_symlink() or source not in path.resolve().parents:
            raise ValueError(f"source escape: {path}")
        original = path.read_bytes()
        digest = hashlib.sha256(original).hexdigest()
        rel = path.relative_to(source).as_posix()
        category = next((v for k, v in EVENT_HINTS.items() if k in path.stem.lower()), "unassigned")
        row = dict(path=rel, sha256=digest, bytes=len(original), category=category,
                   licensing="unknown; local use only; not redistributable", status="unsupported")
        groups.setdefault(digest, []).append(rel)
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
            cache_name = "vrv_ann_" + digest[:24] + "_pcm16m_v1.wav"
            cache = output / cache_name
            temp = cache.with_suffix(".tmp")
            with wave.open(str(temp), "wb") as wav:
                wav.setparams((1, 2, rate, frames, "NONE", "not compressed"))
                wav.writeframes(struct.pack("<" + "h" * len(mono), *mono))
            temp.replace(cache)
            row.update(container=probe["format"].get("format_name", "compressed") if decoded is not None else "RIFF/WAVE",
                       codec=streams[0].get("codec_name") if decoded is not None else "PCM",
                       sample_rate=rate, channels=channels,
                       bit_depth=None if decoded is not None else width * 8, frames=frames, duration=frames / rate, peak=peak, rms=rms,
                       cache=cache_name, cache_sha256=hashlib.sha256(cache.read_bytes()).hexdigest(), status="ready")
            if category != "unassigned":
                defaults.setdefault(category, cache_name)
        except (wave.Error, ValueError, EOFError, OSError, subprocess.SubprocessError) as exc:
            row.update(status="unreadable", error=str(exc))
        assets.append(row)
    manifest = dict(schema=SCHEMA, conversion="pcm16-mono-average-v1; preserve rate/frames; no gain",
                    assets=assets, duplicates=[v for v in groups.values() if len(v) > 1])
    (output / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    (output / "catalog.txt").write_text("".join(f"{a['cache']}={a['path']}\n" for a in assets if a["status"] == "ready"), encoding="utf-8")
    # Existing user mappings survive repeated inventory/cache refreshes.
    mapping = output / "mapping.txt"
    if not mapping.exists():
        mapping.write_text("# VRV announcer mapping v1: event=cache filename (local only)\n" +
                           "".join(f"{key}={value}\n" for key, value in sorted(defaults.items())), encoding="utf-8")
    return manifest


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    result = prepare(args.source, args.output)
    print(json.dumps(dict(assets=len(result["assets"]), ready=sum(a["status"] == "ready" for a in result["assets"]),
                          duplicates=len(result["duplicates"]), output=str(args.output))))
