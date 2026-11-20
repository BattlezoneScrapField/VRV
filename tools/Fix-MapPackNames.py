"""Make every map's embedded msn_filename match its own file name (T-865).

The engine opens a .bzn by the name it was asked for, then resolves the
terrain and companion files from the msn_filename record inside the file. A
map whose record still carries an older name (Hard's vsrhard.bzn embedded
hard3.bzn, White as Snow's whiteassnow.bzn embedded white.bzn, Greenyard's
vsrgreenyard.bzn embedded map1.bzn) therefore asks a stock 2.0.206 install for
terrain the pack does not ship: "Map 'hard3.bzn' not found".

Only the two leading name records change — msn_filename and the 100-byte
terrain base name — so every other byte, object and save record is preserved.
The rewrite is idempotent: a second run reports "already".

Binary BZN string record: 02 01 00 <len> 02 <len16 LE> <bytes>
Terrain base record:     02 64 00 <stem> 00 62 7a 6e 00 <zero padding to 100>

usage:
  python -I Fix-MapPackNames.py <pack dir> [<pack dir> ...]
  python -I Fix-MapPackNames.py --apply --backup <dir> <pack dir> ...

Exit codes: 0 every map embeds its own name (or was fixed), 2 a mismatch was
found in check mode, 1 a file could not be read or rewritten.
"""
import argparse
import hashlib
import shutil
import sys
from pathlib import Path

HEADER_END = b"binarySave [1] =\r\ntrue\r\n"
MAX_HEADER_SCAN = 64


def string_record(name: bytes) -> bytes:
    return bytes([2, 1, 0, len(name), 2]) + len(name).to_bytes(2, "little") + name


def stem_buffer(stem: bytes) -> bytes:
    return b"\x02\x64\x00" + (stem + b"\x00bzn\x00").ljust(100, b"\x00")


def read_record(data: bytes, start: int) -> tuple[bytes, int, int]:
    """Return the first BZN string record at or just after start, and its span."""
    for at in range(start, min(len(data), start + MAX_HEADER_SCAN)):
        if data[at:at + 3] != b"\x02\x01\x00" or data[at + 4] != 2:
            continue
        length = data[at + 3]
        if length == 0 or at + 7 + length > len(data):
            continue
        name = data[at + 7:at + 7 + length]
        if all(0x20 <= byte < 0x7f for byte in name):
            return name, at, at + 7 + length
    raise ValueError("no msn_filename string record after the binarySave header")


def fix(data: bytes, old: bytes, new: bytes) -> bytes:
    header = data.index(HEADER_END) + len(HEADER_END)
    name, name_start, name_end = read_record(data, header)
    if name != old:
        raise ValueError(f"unexpected msn_filename {name!r}, expected {old!r}")
    if old == new:
        return data
    if not old.endswith(b".bzn") or not new.endswith(b".bzn"):
        raise ValueError(f"unexpected map name suffix: {old!r} -> {new!r}")
    offset = data.find(b"\x02\x64\x00" + old[:-4] + b"\x00", name_end)
    if offset < 0 or offset - name_end > MAX_HEADER_SCAN:
        raise ValueError("terrain base name record is not next to msn_filename")
    return (data[:name_start] + string_record(new) + data[name_end:offset] +
            stem_buffer(new[:-4]) + data[offset + 103:])


def inspect(path: Path) -> tuple[bytes, bytes]:
    data = path.read_bytes()
    header = data.index(HEADER_END) + len(HEADER_END)
    name, _, _ = read_record(data, header)
    return data, name


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("root", nargs="+", type=Path, help="map pack folder(s) searched for *.bzn")
    parser.add_argument("--apply", action="store_true", help="rewrite mismatched files instead of only reporting")
    parser.add_argument("--backup", type=Path, help="backup folder for the originals (required with --apply)")
    args = parser.parse_args()
    if args.apply and not args.backup:
        parser.error("--apply needs --backup")

    maps = sorted(path for root in args.root for path in root.rglob("*.bzn"))
    if args.apply:
        # A backup taken inside the scanned tree keeps the originals; never
        # treat those as fresh defects on a second run.
        backup_root = args.backup.resolve()
        maps = [path for path in maps if backup_root not in path.resolve().parents]
    if not maps:
        print(f"no .bzn files under {', '.join(map(str, args.root))}")
        return 1

    mismatched = errors = 0
    for path in maps:
        expected = path.name.encode("ascii", "strict")
        try:
            data, embedded = inspect(path)
            if embedded == expected:
                print(f"ok       {path} ({hashlib.sha256(data).hexdigest()[:16]})")
                continue
            before = hashlib.sha256(data).hexdigest()[:16]
            fixed = fix(data, embedded, expected)
            after_sha = hashlib.sha256(fixed).hexdigest()[:16]
            print(f"mismatch {path}: {embedded.decode('ascii', 'replace')} -> {expected.decode()}, "
                  f"{len(data)} -> {len(fixed)} bytes, sha256 {before} -> {after_sha}")
            if not args.apply:
                mismatched += 1
                continue
            target = args.backup / path.relative_to(args.root[0])
            target.parent.mkdir(parents=True, exist_ok=True)
            if not target.exists():
                shutil.copy2(path, target)
            path.write_bytes(fixed)
            mismatched += 1
        except (OSError, ValueError) as error:
            print(f"error    {path}: {error}")
            errors += 1
    if errors:
        print(f"FAIL: {errors} map file(s) could not be checked")
        return 1
    if mismatched:
        if args.apply:
            print(f"FIXED: {mismatched} map file(s) rewritten; originals in {args.backup}")
            return 0
        print(f"FAIL: {mismatched} map file(s) embed another map's name; "
              f"rerun with --apply --backup <dir>")
        return 2
    print(f"PASS: {len(maps)} map file(s) embed their own name")
    return 0


if __name__ == "__main__":
    sys.exit(main())
