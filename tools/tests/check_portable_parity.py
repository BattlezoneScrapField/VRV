#!/usr/bin/env python3
"""Compare two portable map packages (C++ PortabilityTypes vs Python oracle)."""
import hashlib
import json
import sys
from pathlib import Path


def tree(root: Path) -> dict:
    out = {}
    for path in sorted(root.rglob("*")):
        if path.is_file():
            out[path.relative_to(root).as_posix()] = hashlib.sha256(path.read_bytes()).hexdigest()
    return out


def diff(a, b, path=""):
    errors = []
    if type(a) is not type(b):
        return [f"{path}: type {type(a).__name__} != {type(b).__name__}"]
    if isinstance(a, dict):
        for key in sorted(set(a) | set(b)):
            if key not in a:
                errors.append(f"{path}/{key}: only in second")
            elif key not in b:
                errors.append(f"{path}/{key}: only in first")
            else:
                errors += diff(a[key], b[key], path + "/" + key)
    elif isinstance(a, list):
        if len(a) != len(b):
            errors.append(f"{path}: length {len(a)} != {len(b)}")
        for i, (x, y) in enumerate(zip(a, b)):
            errors += diff(x, y, f"{path}[{i}]")
    elif a != b:
        errors.append(f"{path}: {a!r} != {b!r}")
    return errors


def main() -> int:
    if len(sys.argv) != 3:
        print("usage: check_portable_parity.py PACKAGE_A PACKAGE_B")
        return 2
    a, b = Path(sys.argv[1]), Path(sys.argv[2])
    errors = []
    fa, fb = tree(a), tree(b)
    if fa != fb:
        for name in sorted(set(fa) | set(fb)):
            if fa.get(name) != fb.get(name):
                errors.append(f"file {name}: {fa.get(name)} != {fb.get(name)}")
    for name in ("manifest.json", "compatibility-report.json", "metadata/vrv.json"):
        try:
            ja = json.loads((a / name).read_text(encoding="utf-8"))
            jb = json.loads((b / name).read_text(encoding="utf-8"))
        except Exception as exc:
            errors.append(f"{name}: {exc}")
            continue
        errors += diff(ja, jb, name)
    if errors:
        print("FAIL: " + str(len(errors)) + " differences")
        for line in errors[:40]:
            print("  " + line)
        return 1
    print(f"PASS: packages identical ({len(fa)} files)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
