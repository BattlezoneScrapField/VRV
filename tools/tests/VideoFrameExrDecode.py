"""Independent consumer proof: FFmpeg decodes production EXRs to native floats."""
from pathlib import Path
import struct
import subprocess
import sys


def main():
    folder = Path(sys.argv[1])
    files = sorted(folder.glob("*.exr"))
    if not files:
        raise RuntimeError("No EXR fixture files were produced")
    samples = 0
    for path in files:
        expected = path.with_suffix(".expected").read_bytes()
        result = subprocess.run(
            ["ffmpeg", "-v", "error", "-gamma", "1", "-i", str(path),
             "-pix_fmt", "gbrapf32le", "-f", "rawvideo", "pipe:1"],
            check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        ).stdout
        if result != expected:
            index = next((i for i, pair in enumerate(zip(result, expected))
                          if pair[0] != pair[1]), min(len(result), len(expected)))
            offset = index // 4 * 4
            actual_value = struct.unpack("<f", result[offset:offset + 4])[0] if offset + 4 <= len(result) else None
            expected_value = struct.unpack("<f", expected[offset:offset + 4])[0] if offset + 4 <= len(expected) else None
            raise RuntimeError(f"{path.name}: byte {index}, {actual_value!r} != {expected_value!r}; sizes {len(result)}/{len(expected)}")
        samples += len(expected) // 4
    print(f"Independent FFmpeg OpenEXR decode: {len(files)} files, {samples} bit-exact float channels PASS")


if __name__ == "__main__":
    main()
