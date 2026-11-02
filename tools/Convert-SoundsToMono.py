#!/usr/bin/env python3
"""Audit owned PCM WAVs; --apply averages channels without resampling.

Originals are required in --backup before replacement. Mono inputs are byte
identical. Check the packaged sound/*.wav and source/generated Extras,
including silent entries; nested sound reference recordings are not shipped.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import tempfile
import wave


def downmix(data: bytes, channels: int, width: int) -> bytes:
    if channels == 1:
        return data
    if width not in (1, 2, 3, 4) or len(data) % (channels * width):
        raise ValueError("Unsupported or incomplete PCM frames")
    result = bytearray()
    for start in range(0, len(data), channels * width):
        samples = [int.from_bytes(data[i:i + width], "little", signed=width != 1)
                   for i in range(start, start + channels * width, width)]
        result.extend((sum(samples) // channels).to_bytes(width, "little", signed=width != 1))
    return bytes(result)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--apply", action="store_true")
    parser.add_argument("--backup", type=Path)
    parser.add_argument("--report", type=Path)
    args = parser.parse_args()
    if args.apply and args.backup is None:
        parser.error("--apply requires --backup")
    report = []
    checked = 0
    for folder in ("sound", "extras", "mod/Data"):
        paths = ((args.root / folder).glob("*.wav") if folder == "sound"
                 else (args.root / folder).rglob("*.wav"))
        for path in sorted(paths):
            checked += 1
            with wave.open(str(path), "rb") as source:
                params = source.getparams()
                data = source.readframes(params.nframes)
            if params.nchannels == 1:
                continue
            relative = path.relative_to(args.root)
            entry = dict(path=relative.as_posix(), channels=params.nchannels,
                         rate=params.framerate, bits=params.sampwidth * 8, frames=params.nframes,
                         before_sha256=hashlib.sha256(path.read_bytes()).hexdigest())
            if args.apply:
                backup = args.backup / relative
                backup.parent.mkdir(parents=True, exist_ok=True)
                if backup.exists():
                    raise FileExistsError(backup)
                shutil.copy2(path, backup)
                mono = downmix(data, params.nchannels, params.sampwidth)
                # Fail closed on phase cancellation rather than erase a sound.
                silence = 128 if params.sampwidth == 1 else 0
                if any(b != silence for b in data) and all(b == silence for b in mono):
                    raise ValueError(f"Channels cancel to silence: {path}")
                with tempfile.NamedTemporaryFile(dir=path.parent, suffix=".wav", delete=False) as temporary:
                    temp = Path(temporary.name)
                try:
                    with wave.open(str(temp), "wb") as output:
                        output.setparams(params._replace(nchannels=1))
                        output.writeframes(mono)
                    with wave.open(str(temp), "rb") as output:
                        assert output.getparams() == params._replace(nchannels=1)
                    temp.replace(path)
                finally:
                    temp.unlink(missing_ok=True)
                entry["after_sha256"] = hashlib.sha256(path.read_bytes()).hexdigest()
            report.append(entry)
    # Silent replacement sounds must also be mono; preserve their frame count.
    manifest = args.root / "extras/less_sound/silent.txt"
    lines = manifest.read_text(encoding="utf-8").splitlines()
    silent_count = 0
    for index, line in enumerate(lines):
        if not line or line.startswith("#"):
            continue
        fields = line.split()
        channels = int(fields[1])
        if channels != 1:
            silent_count += 1
            if args.apply:
                if int(fields[4]) % channels:
                    raise ValueError(f"Incomplete silent PCM frame: {line}")
                fields[1], fields[4] = "1", str(int(fields[4]) // channels)
                lines[index] = " ".join(fields)
    if args.apply and silent_count:
        backup = args.backup / "extras/less_sound/silent.txt"
        backup.parent.mkdir(parents=True, exist_ok=True)
        if backup.exists():
            raise FileExistsError(backup)
        shutil.copy2(manifest, backup)
        manifest.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    result = dict(checked_wavs=checked, changed_wavs=report, stereo_silent_entries=silent_count,
                  applied=args.apply)
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(f"{'Converted' if args.apply else 'Found'} {len(report)} multichannel WAVs / {checked}; "
          f"{silent_count} multichannel silent entries")
    return 0 if args.apply or (not report and not silent_count) else 1


if __name__ == "__main__":
    raise SystemExit(main())
