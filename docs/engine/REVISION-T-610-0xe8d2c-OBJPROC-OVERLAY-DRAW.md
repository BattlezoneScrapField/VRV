> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe8d2c`
> Historical page: `OBJPROC-OVERLAY-DRAW-0xe8d2c.md`
> Historical page SHA-256: `65fa56fa7bd59d05db203149fe3d6ff654c3fba79e4805303f2715182defc087`
> Revision ticket: T-610

# World-space overlay drawing at `0xe8d2c`

A `thiscall` with no arguments and no return value, 1,141 bytes. The body
formats two header strings, projects a world point through `0xdf1749`, draws
three anchor points with `0xf9c372`, and then dispatches on `[this + 0x11c]`
through four branches that draw a segment list, a point list, or nothing. This
is the drawing half of the family whose text half is
[OBJPROC-DEBUG-BLOCK-0xea942.md](OBJPROC-DEBUG-BLOCK-0xea942.md).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `0ef99ff71471875ad788a285ed84f1128b52442ad8cafd2f07a39de14c29b16d`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe8d2c.txt` (277 lines), census at
`evidence/deep/coverage/scout-t98-0xe8d2c.json`.

<!-- procedure-contracts: 0xe8d2c -->

## Contract

#### RVA `0xe8d2c` (VA `0xec8d2c`) — project, draw anchors, dispatch

**Header formatting.** `0xec8d51` and `0xec8d5d` turn the bytes at
`[this + 0x151]` and `[this + 0x14c]` into two integers and `0xec8d71` calls
`0xdede77` with format `0x118f350`; `0xec8d89` passes the buffer to `0xf80030`
with the two globals `0x124a494` and `0x124a498`. A second formatting pass at
`0xec8d8e` reads `[this + 0x11c]`, indexes the dword table at `0x11793f8`, uses
format `0x118f390`, and emits the result the same way.

**Projection.** `0xec8dc3` loads `0x129a174` into `esi`, fetches the world
position and computes two screen-space deltas: `([pos + 0x30] − [esi + 8]) *
[esi + 4] + int_to_float([esi + 0x10])` into `[esp + 0x14]`, and the `+0x38`
counterpart into `[esp + 0x10]`. `0xec8e21` and `0xec8e2d` call `0xdf1749`;
when the first returns non-zero the second result's `+0x10` is folded in and
`0xec8e74` calls `0x10606ef` with `0x30` as the size and `0x124a490` as the
context.

**Anchor points.** Three points are built and drawn in order:

| site | point |
|---|---|
| `0xec8e80`..`0xec8ecf` | world position plus `[this + 0x4c]`, `+0x50`, `+0x54` |
| `0xec8ed8`..`0xec8f70` | world position plus the `+0x70`..`+0x78` row scaled by `[world + 0x488] + 0x11fd588` |
| `0xec8f75`..`0xec8ff9` | world position plus `[this + 0x40]`, `+0x44`, `+0x48` scaled by the same scalar |

Each point is handed to `0xf9c372(world + 0x30, &point)`.

**Dispatch on `[this + 0x11c]`.** `0xec8ffe`..`0xec9019` compares the field
against `2`, `4` and `5`:

- `2` → `0xec9093`: walks the array at `[this + 0x94]`, whose data pointer is
  `[… + 0xc]` and whose entries are two floats (stride 8), starting at index
  `[this + 0x130]`; draws each segment between consecutive entries with
  `0xf9c372`, then calls `0xe8344a` with a `1` flag.
- `4` → `0xec9027`: loops `[this + 0xb0]` times over the container at
  `[this + 0xa0]`, calling `0xdef549` per element and drawing through
  `0xdef113`.
- `5` → `0xec901f`: calls `0x102c8f1(world)` first, then falls into the `4`
  path.
- anything else ends the procedure.

**Tail.** The `4`/`5` path and the `2` path converge on `0xec917f`, which calls
`0x102ccfb` and then `0xea8c97(world)`. The stack cookie is checked at
`0xec8d38` and released at `0xec9198`.

## What remains unknown

- The formats at `0x118f350` and `0x118f390` are not printed here; only their
  arguments are measured.
- `0xdf1749` and `0x10606ef` are used as projection and context setup, but the
  pair is not documented in this batch.
- The meaning of `[this + 0x11c]` values `2`, `4` and `5` is not established, so
  the branches are described by what they draw, not by a mode name.
- The two element types (`[this + 0x94]` float pairs and `[this + 0xa0]`
  container) are measured by stride and call shape only.
- The procedure does not read a render target or a camera itself; the receiver
  is inside the called helpers.
- No gameplay effect is claimed.
