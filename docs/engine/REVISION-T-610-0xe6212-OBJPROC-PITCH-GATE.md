> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe6212`
> Historical page: `OBJPROC-PITCH-GATE-0xe6212.md`
> Historical page SHA-256: `3cb15f6d2aa0436434b13198936433cf0065ebdb14bdaffac20127f727a187f9`
> Revision ticket: T-610

# Direction gate and pitch write at `0xe6212`

A `thiscall` that returns nothing and takes one stack argument (`ret 4`). It is
the only procedure in this batch with an exception frame around the body and the
only one that compares a world field against a four-character constant. After
the gates it either writes a clamped angle to `[world + 0x718]` or falls back to
the composed-basis test path documented at
[OBJPROC-MATRIX-TEST-0xe3ab0.md](OBJPROC-MATRIX-TEST-0xe3ab0.md).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `19fabd44d4783b6ea879fcadfa6a84a02c72160e7b94f00e641e942dff5ca991`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe6212.txt` (196 lines), census at
`evidence/deep/coverage/scout-t98-0xe6212.json`.

<!-- procedure-contracts: 0xe6212 -->

## Contract

#### RVA `0xe6212` (VA `0xec6212`) — flags, tag, angle

**Frame.** `0xec6212`..`0xec6227` builds a frame record (`ebx` = caller `esp`,
saved `ebp` at `[ebx + 4]`) and reserves `0x30` bytes. The body ends at
`0xec650b`..`0xec6511` with `mov esp, ebx; pop ebx; ret 4`, so exactly one
stack dword is consumed.

**First gate.** `0xec6236` calls `0xea8c33(world)`; when it returns true and
`[world + 0x590] == 0`, `0xec6248` calls `0xf21cfc()` and the body jumps to the
common clear at `0xec64f4`.

**Flag gate.** `0xec6252` loads `[world + 0x2e8]`, shifts right by `0x1a` and
tests bit 0 — bit 26 of the dword. A clear bit ends the procedure.

**Mode gate.** `0xec6263` loads `[world + 0x2ec]` and branches to the composed
path at `0xec63b8` for the values `1` and `5`; every other value takes the tag
path.

**Tag path.** `0xec627b` reads `[[world + 0x478] + 0x20]`, clears
`[world + 0x71c]` and compares the dword with `0x57414c4b` at `0xec628e`.
On inequality the body clears `[world + 0x718]` at `0xec64fb` and exits.

**Angle.** On equality, `0xec6299`..`0xec62d1` forms
`[obj + 0x430] - [world + 0x80]`, that is the offset from the world point to
the `[this + 0xb4]` object, and projects it onto two rows of the world basis:
`xmm5` uses `+0x50`/`+0x54`/`+0x58` and `xmm6` uses `+0x70`/`+0x74`/`+0x78`.
`0xec632d` takes the square root of `xmm5` through the import slot
`[0x11337dc]`; if that root is above `0x11fd1d4`, `0xec6364` calls
`0x11172c1(xmm0, xmm1)`. The returned angle is combined with
`[[[this + 0x14] + 0x478] + 0x2e00] * [world + 0x330]` at `0xec636c`..
`0xec638a`, sign-flipped twice through `[0x11ff180]`, scaled by
`[esi + 0x2dfc]`, clamped against `[0x11fd824]` and `[0x11fd27c]`, and stored
to `[world + 0x718]` at `0xec63ab`.

**Composed path.** `0xec63b8`..`0xec6459` repeats the world × local product and
the `0xec5476`/`0xe8344a`/`0xe82a06`/`0xec5634` sequence, then computes the
radius of `[this + 0x4c]`..`+0x54` and clears both dwords when it is under
`0x11fd520`. `0xec6504` calls `0xec3c32(this)`.

## What remains unknown

- `0x57414c4b` is compared as a dword; whether it is a four-character tag and
  which bytes it denotes in memory order is not established here.
- `0x11172c1` is called with two floats and returns in `xmm0`; the arithmetic
  around it is consistent with an angle function, but the function itself is
  not identified.
- `[world + 0x2ec]` values `1` and `5` are measured; the enumeration behind them
  is not.
- `0xea8c33`, `0xf21cfc` and `0xec3c32` are outside the batch.
- No gameplay effect is claimed.
