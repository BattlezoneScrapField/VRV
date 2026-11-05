# Dynamic vertex-buffer grid batch (type `0x121`): `0x2602c0`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal, no printable string operand and only one direct caller in the linear call sweep. It is a
direct sibling of the documented [grid-record builder](FUN3D-TESSELLATION-MESH-BUILDER.md)
(`0x25fb70`): same grid traversal over two 16-bit dimensions on `this`, same 28-byte record
stride, same dynamic-buffer acquisition family, same `0x140`-byte render-object construction.
The two differ in the record type id they request, the object fields they stamp, and one
calibration constant. This page documents the measured structure of `0x2602c0` itself, the exact
counts, and what the bytes do not settle.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x2602c0.txt` (466 lines),
census record at `evidence/deep/coverage/scout-t59-0x2602c0.json`.
Regenerate both with `python evidence/deep/coverage/scout-t59-capture.py`.

## Contract

#### `0x2602c0` — dynamic VB grid batch, type `0x121` (1,832 bytes)

Inventory name `FUN_010402c0`; body SHA-256 `c18a30d7f379ff82f6521ceac0f453254ca36f4a2420bae09987b2ee8b96d04c`;
466 decoded instructions over 1,832 bytes, 0 undecoded; 6 direct call sites (6 distinct targets),
2 indirect call sites, 23 conditional jumps, 10 direct jumps, 0 string references, 10 data
references. `this` arrives in `ECX` (saved to `[ebp-0x14]`); the frame reads one pointer argument
at `[ebp+8]`, a three-float vector added into the render object. One direct caller: `0x263308`
(inside `FUN_010432c0`).

**Buffer acquisition (pinned calls).** `FUN_010a6c50` (`0x2c6c50`) is called with `ECX = 0x121`,
`EDX = 0x1c` and the stack pair `(7, &[local])`; it fails returning zero or fills `[local]` and
returns a container, which `FUN_010a6730` (`0x2c6730`) takes with `([local], 0x121, 0)` to return
the locked record cursor `EBX`. Either zero aborts the whole body at `0x10409db` — the function
returns whatever `EAX` holds, so failure surfaces as a null return. The sibling page resolves
`FUN_010a6c50`'s only string literal as `VBGetDynamic`: this body requests the dynamic vertex
buffer of type id `0x121` with a 28-byte stride and id `7`.

**Grid traversal (pinned, matches the sibling family).** The two signed 16-bit dimensions come
from `this + 0xb5c` (columns, iterated as the inner `ECX` loop) and `this + 0xb5e` (rows, the outer
`EDI` loop); each runs 16 cells past the dimension (`add eax, 0x10`, `jle`). Per cell, each axis is
offset by `+0x800` and bounded by a `cmp … 0xfff; ja` fallback to the constant at `[0x12faf60]`;
in-range, the axis passes through the `[0x123d730]` sign gate (`test` + `cmovns`, a negative master
value selects itself as the leading table byte), is decomposed `sar 4` (coarse tile) and `and 0xf`
(4-bit sub-cell), and three bytes combine by successive `shl 8`/`add` into `[edx*4 + 0x12fb0b0]`,
which yields the tile base; the value read is `[tile + (col & 0xf)*4 + (row & 0xf)*4 + 0x58]` —
the packed `shl 4`-sub-cell pair folded into one scaled index. Every branch reads the same `0x58`
field value; the branches differ only in what is written around it.

**Mode dispatch (pinned).** The mode byte at `[0x12fae50]` selects the branch: `1` → `0x104078a`,
`2` → `0x1040603`, `3` → `0x1040463`, anything else → `0x1040360` (the fallthrough of the third
`sub eax, 1; je` after the second). This is the same `[0x12fae50]` mode byte the sibling documents,
with the same four-branch shape.

**Per-record writes (stride `0x1c`, cursor pair `EBX` / `ESI = EBX+0x14`, both advance `0x1c`).**
The first three dwords are floats: `[ebx]` = inner axis converted (`cvtdq2ps`) and scaled by
`[0x12facd4]`; `[esi-0x10]` = the sampled field value; `[esi-0xc]` = the outer axis converted and
scaled by `[0x12facd4]`. The four tail dwords (`[esi-8]`, `[esi-4]`, `[esi]`, `[esi+4]`) are
mode-selected:

- default branch: `1.0` (`0x3f800000`) to all four (`0x10403e6`…`0x1040422`).
- mode `1` (`0x104078a` branch): `0.5` (`0x3f000000`) to `[esi-8]`, `[esi-4]` and `[esi]`,
  `1.0` to `[esi+4]` (`0x1040851`…`0x1040865`).
- mode `2` (`0x1040603` branch): the field value is multiplied by `[0x12fae5c]` and `.rdata`
  `0x11fd0cc`, converted to a double (`cvtps2pd`) and passed as the single argument of the import
  slot `[0x11337d4]` (a double call, result consumed back on the x87 stack with `fsubr d [ebp-0x10]`,
  `fstp`); the fsubr-combined float is written to `[esi-4]`, `1.0` to `[esi-8]` and `[esi+4]`, and
  the literal `0.0` (`[ebp-0x28]`) to `[esi]` (`0x1040808`…`0x1040747` inside the interleaved
  block).
- mode `3` (`0x1040463` branch): three bytes are read at `[cell + tile + 0x458]`, `[+0x459]` and
  `[+0x45a]` (`0x1040560`…`0x1040571`), each zero-extended and used as a dword index into the table
  operand `[0xb6b9fd8]`, and the three looked-up dwords are written to `[esi-8]`, `[esi-4]` and
  `[esi]` with `1.0` at `[esi+4]` (`0x1040587`…`0x10405bb`) — a per-channel byte-to-dword lookup.

**Flush guard (pinned, not in the sibling page).** After the grid loops, `EBX` is reloaded and
`byte [ebx + 0x1e]` is tested (`0x10408a7`). Nonzero triggers the indirect call
`[[0x13dc040]] + 0x3c` with the call-cleaned stack pair `([[0x13dc040]], [ebx + 0x14], 0)` and
clears the flag to zero; zero skips the call. This is the sibling family's dirty-buffer release:
the flag marks the acquired buffer as touched and the virtual call releases it by record id.

**Render object (pinned).** `FUN_0110df68` (`0x32df68`) allocates `0x140` (320) bytes,
`FUN_010a8a30` (`0x2c8a30`) initialises it in `ECX`, the vtable `0x11ccd70` is installed as the
first dword and `byte [edi + 0x23]` is set to `1`. A zero allocation result becomes `EDI = 0` and
skips straight to the return. Then, on the object:

- `[edi + 0xac]` = `[0x13dc09c]`, `[edi + 0x24]` = `0`,
  `[edi + 0x110]` = `([0x13dc304] | 0x650210) & [0x12461c4]`.
- The three floats at the `[ebp + 8]` argument are *added* into `[edi + 0x100..0x108]` — an
  accumulate, not a copy: the object starts at `FUN_010a8a30`'s zeroed fields and gains the
  incoming translation each time this body runs.
- The squared distance between `this + 0xb64..0xb6c` and `[0x13dc2a0] + 0xc0..0xc8` (subtract the
  three global floats, square, add all three) is stored at `[edi + 0x130]`.
- `[edi + 0xb4]` = `[0x12f8e08]`; `[edi + 0xb0]` = the buffer record; `word [edi + 0x10]` = the
  low word of the acquisition id `[ebp - 0x3c]`; `[edi + 0x12]` = `0x1210000`; `[edi + 0x18]` = `0`;
  `[edi + 0x1c]` = `0x200`.
- The body ends with the `this = EDI` call `FUN_010a9500` (`0x2c9500`), which falls through to the
  shared return at `0x10409db`; the object (or the null of the aborted paths) is the return value.

## Differences against the sibling `0x25fb70`

- Type id: this body stamps `0x121` (acquisition word and the `[edi + 0x12]` marker
  `0x1210000`); the sibling documents grid dims `0x190000` and tag `0x20` at the same fields —
  each family member carries its own type and tag words.
- Tag: this body writes `0x200` at `[edi + 0x1c]` where the sibling's tag is `0x20`.
- State word: this body reads `[0x12f8e08]` into `[edi + 0xb4]`; the sibling names `0x12f8e04`.
- Mode `2` calibration: this body multiplies the field value by both `[0x12fae5c]` and
  `.rdata 0x11fd0cc` before the `[0x11337d4]` import call.

## Limits

- The backing globals `0x12fb0b0` (tile table), `0x12fae50` (mode), `0x12fae5c`, `0x12facd4`,
  `0x12faf60`, `0x12f8e08` and the `0x13dc***` state words sit outside mapped file bytes
  (uninitialised `.data`), so their contents are not in this capture and their roles beyond the
  packed-address consumption are not decoded here.
- The mode-`3` palette lookup targets a single absolute operand outside the module image
  (`disp32 `0x0b6b9fd8``, bytes `8b 04 85 d8 9f 6b 0b`); the table is not inside the capture, so
  the per-channel dword values and the palette's identity cannot be read from these bytes. The
  three byte offsets `0x458..0x45a` inside the tile record are measured; what the bytes name is a
  bounded reading of the sibling's per-channel description.
- The import slot `[0x11337d4]` is shared with the sibling page; its import name is not resolved
  here, so mode `2` is stated as "scaled field value through one double import, then a float
  subtraction of the result from the previously stored scaled value".
- `FUN_010a9500`, `FUN_010a6730`, `FUN_010a8a30` and `FUN_0110df68` are constructors/registrars
  named by inventory label only; their bodies are not decoded on this page, and the record/object
  layouts are named field-by-field from stores, with the position/weight reading a bounded
  hypothesis exactly as on the sibling page.
- No instruction was executed and the call order between the flush guard and the allocation is the
  only ordering this page claims.

Regenerate the ledger with `python tools/coverage_ledger.py`; verify with
`python tools/verify_coverage.py`, `python tools/verify_gap_top.py`,
`python tools/verify_procedure_descriptions.py` and `python tools/verify_engine_docs.py`.

<!-- procedure-contracts: 0x2602c0 -->
