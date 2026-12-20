> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a4fc8`
> Historical page: `OBJPROC-SCREEN-MARKER-0x1a4fc8.md`
> Historical page SHA-256: `339f0765e060935042faf56fd62d875933697b3f0eaad2b98fa4b371fbf1159a`
> Revision ticket: T-610

# Selected-object screen marker at `0x1a4fc8`

A 632-byte geometry body (139 instructions, nine conditional jumps) with no
caller in the census. It projects a selected object's position through the
camera/view record at `0x128779c`, scales the result by the view's screen-space
fields, rejects points outside the view's bounds, and hands the survivor to
`0xf854ff`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `aa31efb74387a727bf81b731f230ef4820613bd233df78cb2bc6910f2243108e`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a4fc8.txt` (139 lines), census at
`evidence/deep/coverage/scout-t100-0x1a4fc8.json`.

<!-- procedure-contracts: 0x1a4fc8 -->

## Contract

#### RVA `0x1a4fc8` (VA `0xf84fc8`) — project, bound-check, publish

**Guards.** `[0x128779c]` (the view), the per-player byte at
`0x128776c + [0x123d730]`, and the slot id at `0x1289da0 + player*4` must all be
non-zero; the id is then resolved through `f36c88` and a null object returns
(`0xf84feb`–`0xf85015`).

**Projection inputs.** From the view the body reads dwords `+0x144`, `+0x148`,
`+0x14c` and `+0x150`, converts them to float, forms half-extents with the
constants at `0x11fd520` and `0x11fd1d4`, and calls `0xf31553` with the object.
The returned value plus `0x30` and the view block at `+0x1a0` feed `0x1115d60`,
which fills a float vector on the stack (`0xf850ef`–`0xf85109`).

**Screen scaling.** `0x109c9f0(view, y)` returns the scale. The two horizontal
components are multiplied by the view's `+0x3e4`/`+0x3e8` and offset by
`+0x3f0`/`+0x3f4`; the vertical component by `+0x3ec` and `+0x3f8`
(`0xf8511b`–`0xf85188`).

**Bounds.** The body requires `y > [0x11fd04c]` (zero), then checks the
projected x against `[view+0x3a0]` and `[view+0x3a8]`, and z against
`[view+0x3a4]` and `[view+0x3ac]`. Only a point inside all four passes
(`0xf851c1`–`0xf85213`).

**Publish.** The surviving point is passed to
`0xf854ff(&x, &y, &screen, [0x124a498])` (`0xf85215`–`0xf85228`).

## What remains unknown

- The view record's fields are offsets only; no unit or axis name is attached.
- `0xf31553`, `0x1115d60`, `0x109c9f0` and `0xf854ff` are outside the batch.
- Whether the published marker is a HUD icon, a selection bracket or a
  world-space label is not established by this body.
- The body has no caller in the census, so the trigger is unknown.
