"""A small binary map shaped like Chillzone (T-493) for the package tests:
version 1200, one craft, the game's spawners, a powered building and a
Scion spire (both with scriptPowerOverride) and the Empty.dll record, so
tools/chillzone_bzn.py takes it as it takes the owner's map. Python 3.10+,
standard library only. Usage: chillzone_fixture.py <output.bzn>"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

NO_OVERRIDE = struct.pack("<i", -1)


def record(kind: int, payload: bytes) -> bytes:
    return struct.pack("<BH", kind, len(payload)) + payload


def string(value: bytes) -> bytes:
    return record(2, bytes([len(value)])) + record(2, value)


def floating(value: float) -> bytes:
    return record(5, struct.pack("<f", value))


def header(kind: bytes, label: bytes | None, sequence: int) -> bytes:
    obj = string(kind) + record(4, struct.pack("<I", sequence | (0 if label else 0x800000))) + record(2, b"\x11")
    if label:
        obj += string(label)
    return obj + record(1, b"\x00") + record(8, struct.pack("<I", 1)) + record(12, bytes(range(64)))


def physics(display: bytes) -> bytes:
    """illumination, the six euler scalars, three vectors, the name."""
    obj = floating(1) + b"".join(floating(value) for value in (200, 0.005, 0, 1e30, 80, 0.0125))
    obj += b"".join(record(9, bytes([value]) * 12) for value in (1, 2, 3))
    return obj + string(display)


def craft_body() -> bytes:
    """abandoned, ammo, the pilot and 2.0.200's ejectRatio."""
    obj = record(4, struct.pack("<i", 0)) + floating(22) + floating(100) + floating(1)
    return obj + string(b"testpilot") + floating(0.3) + physics(b"Test craft")


def craft(kind: bytes, label: bytes | None, sequence: int) -> bytes:
    return header(kind, label, sequence) + craft_body()


def depot(kind: bytes = b"ibsbay", sequence: int = 40) -> bytes:
    """A powered building: the override, then an empty saveClass."""
    return header(kind, None, sequence) + record(4, NO_OVERRIDE) + string(b"") + physics(b"Service Bay")


def spire(sequence: int = 41) -> bytes:
    """A Scion spire: powerHandle, saveClass, the override, then a craft."""
    return (header(b"fbspir", None, sequence) + record(4, struct.pack("<I", 0x462CFA96)) + string(b"")
            + record(4, NO_OVERRIDE) + craft_body())


def fixture_map(dll: bytes = b"Empty.dll", spawners: int = 1, extra: tuple[bytes, ...] | None = None) -> bytes:
    prefix = b"version [1] =\r\n1200\r\nsaveType [1] =\r\n0\r\nbinarySave [1] =\r\ntrue\r\n"
    objects = [craft(b"ivscout_vsr_n", None, 17)]
    objects += [craft(b"spawn", b"ivscout_vsr_n_%d" % n, 18 + n) for n in range(spawners)]
    objects += list((depot(), spire()) if extra is None else extra)
    return (prefix + string(b"Chillzone_1.bzn") + record(4, struct.pack("<i", 1))
            + record(4, struct.pack("<i", 0)) + record(2, b"chillzone\0".ljust(100, b"\0"))
            + record(4, struct.pack("<i", len(objects))) + b"".join(objects) + string(dll)
            + record(0, b"opaque-tail"))


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit("usage: chillzone_fixture.py <output.bzn>")
    target = Path(sys.argv[1])
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(fixture_map())
