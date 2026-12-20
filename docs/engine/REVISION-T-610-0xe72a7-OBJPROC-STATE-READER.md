> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe72a7`
> Historical page: `OBJPROC-STATE-READER-0xe72a7.md`
> Historical page SHA-256: `a86771288e25fe1d65a4dd854eb4c9711b635f122bb534ef165a83a0db286f00`
> Revision ticket: T-610

# Versioned state reader at `0xe72a7`

The largest member of this batch: 1,654 bytes and 562 instructions that read a
stream object through nine virtual slots and write 40-odd fields of `this`. Five
immediate version numbers decide which fields are present, which makes the body
a state-format reader rather than an update tick. This page records the field
order, the version gates and the two loops; it does not claim to recover the
format.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `d7f8504eb2205b62e7d9769040852cfd1eaff68b4baa436affdd587fee7a9597`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe72a7.txt` (562 lines), census at
`evidence/deep/coverage/scout-t98-0xe72a7.json`.

<!-- procedure-contracts: 0xe72a7 -->

## Contract

#### RVA `0xe72a7` (VA `0xec72a7`) — read `this` from a stream

**Frame.** `ecx` is `this`, `[ebp + 8]` is the stream. `ret 4` at `0xec791a`
consumes exactly that dword. `edi` holds `this`; `esi` holds the stream; every
read passes `0x1185e00` as a third argument. The stack cookie is checked at
`0xec72ad` and released at `0xec7914`.

**Virtual slots.** The body calls `[stream]` at fixed offsets, each with the
destination pointer:

| slot | size pushed | use |
|---|---|---|
| `+0x94` | 4 | integer field |
| `+0x90` | 4 | integer, or a raw float form in older versions |
| `+0x88` | 4 | single float |
| `+0x7c` | 0xc | three-float vector |
| `+0xc4` | — | vector through a different entry point |
| `+0xa4` | 1 | byte field |
| `+0x8c` | 4 | object handle |
| `+0xb8` | — | variable-length vector |
| `+0x60` | 4 | handle-like integer |

**Version gates.** Compare `[stream + 4]` with the immediates at these sites:

| immediate | decimal | site | effect |
|---|---|---|---|
| `0x489` | 1161 | `0xec73aa` | adds `+0x4c` and `+0x40` vec3s |
| `0x473` | 1139 | `0xec742d` | adds `+0x100` float |
| `0x45c` | 1116 | `0xec7638` | lower bound of the conditional float pair |
| `0x4a5` | 1189 | `0xec7673` | switches the `+0x148` form |
| `0x4a6` | 1190 | `0xec767c` | reads `+0x148` as an integer |

**Field order (measured).** `+0x11c`, `+0x12c`, `+0x14`, `+0x124`, `+0x152`,
`+0x138`, `+0x134`, `+0x14e`, `+0x140`, `+0x1c`, `+0x94`, `+0x130`; then,
above version 1161, `+0x4c`, `+0x40`; then `+0xdc`, `+0x108`, `+0x10c`,
`+0x118`, `+0x34`; above 1139, `+0x100`; then `+0xfc`, `+0xbc`, `+0xd8`,
`+0xe8`, `+0xec`, `+0xe4`, `+0x110`; then `+0xc8`, which is read as an integer
at or above 1161 and as a float scaled by `[[0x12a8e18] + 0xc8]` below it; then
`+0x98`; then `+0xd0` and `+0xcc` with the same integer-or-scaled-float split;
then `+0xf8`, `+0x150`, `+0x13c`, `+0x14f`, `+0xe0`, `+0xf4`.

**Conditional block.** `0xec762f` loads `[stream + 8]`; when it is non-zero and
the version lies in `[0x45c, 0x4a5)`, two floats are consumed into
`[ebp - 0x1c]` and `[ebp - 8]`. When the version is at least 1189 the body
either reads `+0x148` as an integer or consumes a `+0xc8` value and clears
`+0x148` (`0xec7692`..`0xec76ab`), then reads `+0x88` as a vector. When the
condition fails, `0xec76c6` clears `+0x148`, `+0x88`, `+0x8c` and `+0x90`.

**Tail fields and loops.** After `+0x18`, `+0x9c` and `+0xd4` (again
integer-or-scaled-float), the body reads `+0x14d`, `+0x120`, `+0xf0`, then a
count into `[ebp - 0xc]` and runs `count` iterations at `0xec77a8`..`0xec77d1`:
each iteration reads a vec3 into a local and calls `0xdf1319(&[this + 0xa0],
&local)`, appending to the container at `+0xa0`. It then reads `+0x28`,
`+0x104`, `+0x144`, `+0xc4`, calls `0xea02b0(&[this + 0x9c])` when that dword is
non-zero, and — when `[stream + 8]` is `2` or `3` — reads `+0x58`, `+0x64`,
`+0x70`, `+0x7c`, `+0xc4`, `+0x114`, `+0x128`, `+0x14c`, `+0x151`, `+0x154`.

## What remains unknown

- The stream's virtual interface is not documented in this batch; the slot
  numbers are measured, the method names are not.
- `0x1185e00` is passed to every read; whether it is a context, a tag or a
  version record is not established.
- The meaning of versions 1116, 1139, 1161, 1189 and 1190 is not known; the
  page records only what each gate adds.
- The container at `+0xa0` and the object at `+0x9c` are appended to and
  finalised here, but their element type and lifetime are outside this body.
- No claim is made that the field names are recoverable from these offsets.
