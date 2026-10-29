"""Prepare Chillzone's map for VRV (T-493, chillzone/SOURCES.md).

Python 3.10+, standard library only. Two records change: the mission DLL
(Empty.dll, which no player has, becomes VRV's strategy02.dll) and the
spawners' kind (the game's "spawn" becomes the owner's "vrvcz_spawn", whose
units come piloted). One field goes: the map was saved by a later game
(version 1200), whose powered buildings carry scriptPowerOverride, unknown
to public 2.0.185 ("SAVEGAME CORRUPT AT OFFSET" on the first one, seen in
the game). Then the map takes 2.0.185's craft layout (bzn_compat.py). The
input is never overwritten; a JSON proof beside the output names every change.
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bzn_compat as compat  # noqa: E402

DLL_FROM, DLL_TO = b"Empty.dll", b"strategy02.dll"
SPAWN_FROM, SPAWN_TO = b"spawn", b"vrvcz_spawn"
# Text maps of version 1196 and later name the field (scriptPowerOverride),
# binary ones do not: these are the map's classes that carry it, reviewed
# against the text maps. Buildings keep it just before saveClass, after
# their own fields (navHandle, powerHandle); the Scion spire, a turret,
# just after saveClass, before the craft fields. A map of the editor has
# no override: -1.
POWER_BEFORE_CLASS = {b"ibsbay", b"ibsbay_vsr", b"ibcbun_vsr", b"ibtcen_vsr", b"ibtrain_vsr",
                      b"ibarmo_vsr", b"ibfact_vsr", b"ibrecy_vsr",
                      b"fbdowe", b"fbover", b"fbforg", b"fbrecy", b"fbstro"}
POWER_AFTER_CLASS = {b"fbspir"}
NO_OVERRIDE = b"\xff\xff\xff\xff"


def string_bytes(value: bytes) -> bytes:
    """A binary BZN string: 02 01 00 <len>, then 02 <len16> <bytes>."""
    if not 0 < len(value) < 256:
        raise compat.ConversionError("String length out of range.")
    return b"\x02\x01\x00" + bytes([len(value)]) + b"\x02" + struct.pack("<H", len(value)) + value


def object_starts(items: list[compat.Record]) -> list[tuple[int, bytes]]:
    """Each complete object header's first record index and class name."""
    body_starts = {body for body, _, _ in compat.object_headers(items)}
    result = []
    for index in range(len(items)):
        found = compat.string_at(items, index)
        if found is None or not found[0]:
            continue
        name, cursor = found
        if not compat.is_record(items, cursor, 4, 4):
            continue
        sequence = struct.unpack("<I", items[cursor].payload)[0]
        cursor += 2
        if not sequence & 0x800000:
            label = compat.string_at(items, cursor)
            if label is None:
                continue
            cursor = label[1]
        if cursor + 3 in body_starts:
            result.append((index, name))
    return result


def power_overrides(items: list[compat.Record], removed: bool = False) -> list[int]:
    """The record index of each scriptPowerOverride, exactly one in every
    object of the reviewed classes and none elsewhere (none at all once
    removed), or a refusal."""
    found = []
    heads = compat.object_headers(items)
    for ordinal, (body, name, sequence) in enumerate(heads):
        end = heads[ordinal + 1][0] if ordinal + 1 < len(heads) else len(items)
        stop = next((i for i in range(body, end) if items[i].kind == 9), end)
        before, after = [], []
        for index in range(body, stop):
            string = compat.string_at(items, index)
            if string is None:
                continue
            cursor = string[1]
            # A building: the override, then saveClass, then illumination.
            if (index > body and compat.is_record(items, index - 1, 4, 4)
                    and items[index - 1].payload == NO_OVERRIDE and compat.is_record(items, cursor, 5, 4)):
                before.append(index - 1)
            # A turret: saveClass, the override, abandoned, three ammo
            # floats and the pilot.
            elif (compat.is_record(items, cursor, 4, 4) and items[cursor].payload == NO_OVERRIDE
                    and compat.is_record(items, cursor + 1, 4, 4)
                    and all(compat.is_record(items, cursor + 2 + k, 5, 4) for k in range(3))
                    and compat.string_at(items, cursor + 5) is not None):
                after.append(cursor)
        kind = name.lower()
        want = (0, 0) if removed else (int(kind in POWER_BEFORE_CLASS), int(kind in POWER_AFTER_CLASS))
        if (len(before), len(after)) != want:
            raise compat.ConversionError(
                f"Unreviewed power override layout in {name.decode('latin-1')!r}, sequence {sequence:x}: "
                f"{len(before)} before and {len(after)} after saveClass.")
        found += before + after
    return found


def prepare(data: bytes) -> tuple[bytes, dict]:
    start, binary = compat.header(data)
    if not binary:
        raise compat.ConversionError("Chillzone is a binary map.")
    items = compat.records(data, start)
    changes = []
    overrides = power_overrides(items)
    for index in overrides:
        changes.append((items[index].offset, data[items[index].offset:items[index].end], b""))
    spawners = 0
    for index, name in object_starts(items):
        if name != SPAWN_FROM:
            continue
        first, last = items[index], items[index + 1]
        changes.append((first.offset, data[first.offset:last.end], string_bytes(SPAWN_TO)))
        spawners += 1
    dlls = [i for i in range(len(items) - 1)
            if compat.string_at(items, i) is not None and compat.string_at(items, i)[0] == DLL_FROM]
    if len(dlls) != 1:
        raise compat.ConversionError(f"Expected one {DLL_FROM.decode()} record, found {len(dlls)}.")
    first, last = items[dlls[0]], items[dlls[0] + 1]
    changes.append((first.offset, data[first.offset:last.end], string_bytes(DLL_TO)))
    if not spawners:
        raise compat.ConversionError("No spawners found.")
    changes.sort()
    parts, previous = [], 0
    for offset, removed, inserted in changes:
        parts += [data[previous:offset], inserted]
        previous = offset + len(removed)
    parts.append(data[previous:])
    patched = b"".join(parts)
    before = compat.inspect_map(data)
    after = compat.inspect_map(patched)
    if before["objects"] != after["objects"] or before["crafts"] != after["crafts"]:
        raise compat.ConversionError("The patched map lost objects.")
    power_overrides(compat.records(patched, start), removed=True)
    return patched, {"spawners": spawners, "dll": [DLL_FROM.decode(), DLL_TO.decode()],
                     "spawn_kind": [SPAWN_FROM.decode(), SPAWN_TO.decode()],
                     "power_overrides_removed": len(overrides)}


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    parser.add_argument("--output-dir", type=Path, required=True)
    parser.add_argument("--proof-dir", type=Path)
    args = parser.parse_args(argv)
    try:
        source = args.input
        data = source.read_bytes()
        patched, summary = prepare(data)
        output, proof = compat.convert_map(patched, "185")
        destination = args.output_dir / source.name
        if destination.resolve() == source.resolve():
            raise compat.ConversionError("Input overwrite is forbidden.")
        args.output_dir.mkdir(parents=True, exist_ok=True)
        destination.write_bytes(output)
        record = {"format": "vrv-chillzone-map", "format_version": 1,
                  "source_sha256": compat.digest(data), "patched_sha256": compat.digest(patched),
                  "target_sha256": compat.digest(output), **summary,
                  "target_info": proof["target_info"], "compat_changes": len(proof["changes"])}
        proof_dir = args.proof_dir or args.output_dir
        proof_dir.mkdir(parents=True, exist_ok=True)
        (proof_dir / (source.name + ".chillzone.json")).write_text(json.dumps(record, indent=2) + "\n", encoding="ascii")
        print(json.dumps({"file": str(destination), **summary, **proof["target_info"]}))
        return 0
    except (OSError, ValueError, KeyError, struct.error) as error:
        print(f"ERROR: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
