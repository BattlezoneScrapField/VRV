> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a5a0d`
> Historical page: `OBJPROC-GROUP-MARKER-INTERP-0x1a5a0d.md`
> Historical page SHA-256: `a4c6ecfcd46e40724fdb58c8fe44232a9ddd9897182f0a2758624a1d4bc07a9b`
> Revision ticket: T-610

# Group marker interpolation at `0x1a5a0d`

A 309-byte body (72 instructions) with no caller in the census. It walks
`[0x1289dac]` entries, converts each entry id into view-relative coordinates,
applies the view's scale and offset fields, and — only for positive w — blends
two per-entry endpoints through `0xe0043e` before drawing with `0x10606ef`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `bc7c69d0f15b5f64e4f15ba5c568894b751db61b81ca9e2cb1096245787d5306`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a5a0d.txt` (72 lines), census at
`evidence/deep/coverage/scout-t100-0x1a5a0d.json`.

<!-- procedure-contracts: 0x1a5a0d -->

## Contract

#### RVA `0x1a5a0d` (VA `0xf85a0d`) — per-entry marker blend

**Loop bound.** `[0x1289dac]` is the entry count; zero or less exits
(`0xf85a20`). The view is `[0x126d88c]`.

**Entry transform.** For each index, `[0x1289eb0 + index*4]` and the view block
at `+0x1a0` feed `0x1115d60`, filling three floats at `[ebp-0x10]`. The body
keeps the w component and calls `0x109c9f0(view, w)` for the scale, then
multiplies x, y, z by view `+0x3e4`, `+0x3e8`, `+0x3ec` and adds `+0x3f0`,
`+0x3f4`, `+0x3f8` (`0xf85a2d`–`0xf85ac5`).

**Blend gate.** Only when `w > [0x11fd04c]` (zero) does the body call
`0xe0043e(&out, [0x1608000+index*8], [0x1608004+index*8], [0x126c8dc])`, then
blends `0x1289db0+index*8` toward `0x1289db4+index*8` by the `0x126c8dc` factor
and passes the result to `0x10606ef(out, 0x20, ...)` (`0xf85aca`–`0xf85b20`).

## What remains unknown

- `0x1289eb0`, `0x1608000` and `0x1289db0` are parallel per-entry arrays by
  index and stride; the entry count at `0x1289dac` bounds all three.
- `0xe0043e` and `0x10606ef` are outside the batch; the first three arguments
  are copied, the last is a constant factor.
- Whether this draws a group marker, a path node or a selection outline is not
  established.
- No caller appears in the census.
