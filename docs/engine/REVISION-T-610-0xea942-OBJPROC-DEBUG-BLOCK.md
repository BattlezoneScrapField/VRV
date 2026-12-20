> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xea942`
> Historical page: `OBJPROC-DEBUG-BLOCK-0xea942.md`
> Historical page SHA-256: `84c888fd6a62b8420e1b22d3a30067f8c30f30892bc4af7f3def2f146f4f28ea`
> Revision ticket: T-610

# Debug text block and marker at `0xea942`

A `thiscall` with no arguments and no return value, 621 bytes. It formats seven
lines from fields of the world object and of the virtual record at
`[world] + 0x88`, emits each through `0xf80030`, then draws a marker at a point
derived from the world basis. It is the companion of
[OBJPROC-OVERLAY-DRAW-0xe8d2c.md](OBJPROC-OVERLAY-DRAW-0xe8d2c.md): both use
`0xf9c372(world + 0x30, &point)` as the drawing entry, one for text and one for
geometry.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `ec6e71a3a639095b2150d12dd18199c07476618efb740e0311c7bec42ffaa9f5`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xea942.txt` (155 lines), census at
`evidence/deep/coverage/scout-t98-0xea942.json`.

<!-- procedure-contracts: 0xea942 -->

## Contract

#### RVA `0xea942` (VA `0xeca942`) — seven formatted lines, one marker

**Frame and first line.** `0xeca961` loads `[this + 0x14]` and reads
`[world + 0x2e0] & 0xfffff`; `0xeca97a` formats it with `0x118f79c` and
`0xeca995` emits the buffer with `0xf80030`.

**Virtual record.** `0xeca99f` calls `[world] + 0x88` and keeps the result in
`esi`. The next four lines read its floats:

| site | field | format |
|---|---|---|
| `0xeca9af` | `[esi + 0x17c]` | `0x118ee54` |
| `0xeca9e0` | `[esi + 0x170]` | `0x118ee6c` |
| `0xecaa18` | `[esi + 0x178]` | `0x118ee80` |
| `0xecaa50` | `[esi + 0x174]` | `0x118ee98` |

All four are widened with `cvtps2pd` and passed as doubles.

**World lines.** `0xecaa88` formats `[world + 0x590]` with `0x118eeac`, and
`0xecaab9` formats two fields with `0x118f7cc`: `[world + 0x2e8] & 0xf` and
`([world + 0x46c] >> 0xa) & 0xf`.

**Marker.** `0xecaaf8` computes `[world + 0x488] + 0x11fd588`, multiplies it by
the `+0x70`, `+0x74`, `+0x78` row, adds the world position, and calls
`0xdeabb1` followed by `0xf9c372(eax + 0x30, &point)` at `0xecab94`.

**Cookie.** The stack cookie is stored at `0xeca94e` and checked at
`0xecaba6` through `0xe52e4c` before `ret`.

## What remains unknown

- The seven format strings are not printed here; the page records which field
  feeds which argument, not the rendered text.
- The virtual record at `[world] + 0x88` carries floats at `+0x170`..`+0x17c`;
  what the record is and what the four values measure is not established.
- `[world + 0x2e0]`, `[world + 0x590]`, `[world + 0x2e8]` and
  `[world + 0x46c]` are read with masks that select 20, 4 and 4 bits; the
  enumeration behind each field is unknown.
- `0xf80030` is used as the text emitter and `0xf9c372` as the marker drawer;
  both are outside this batch.
- No gameplay effect is claimed.
