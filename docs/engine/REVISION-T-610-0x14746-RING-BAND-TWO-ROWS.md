> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x14746`
> Historical page: `RING-BAND-TWO-ROWS-0x14746.md`
> Historical page SHA-256: `c311dc41b1e5439e0e324c3f765e97ab0818237744f9a546641b01d9ff85dc85`
> Revision ticket: T-610

# Ring band emitted as two rows at `0x14746`

296 instructions in a 1137-byte body (`FUN_00df4746`, VA `0x00df4746`), `ret 0x14`:
five dword arguments and a 152-byte frame. The body sweeps the same twelve-step
thirty-degree ring as `0x14325`, but it emits two rings — one at a fixed offset of
`1.0` and one opposite to it — and hands both to a band slot with a `2π` arc.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `719dd6aff854bd79b9c090528e39bb176bc6d592088d03ab28950c5c9b3a7c09`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x14746.txt`
(296 lines), census at `evidence/deep/coverage/scout-t107-0x14746.json`.

<!-- procedure-contracts: 0x14746 -->

## Contract

**Sweep.** `add esi, 0x1e` / `cmp esi, 0x168` / `jl 0xdf47e2`
(`0xdf48ec`–`0xdf48f5`): twelve steps of 30°, with `mulss` by `0.017453`
(`0x11fd100`) at `0xdf47e9` converting the step to radians. `0x111727f` and
`0x11172a0` are evaluated per step (`0xdf47f7`, `0xdf4817`) and each result is
scaled by the radius at `[ebp+8]` (`0xdf47fc`, `0xdf481c`).

**Two rows.** Two vectors are kept: one with the negative radius written at the
swept component (`xorps` with `0x11ff180` at `0xdf47af`, stored at `0xdf47b6`) and one
with the positive radius (`0xdf47cb`, `0xdf47d4`). The first ring is transformed by
the sixteen-float block at `[ebp+0x14]` and submitted per step with
`call dword ptr [eax+8]` at `0xdf48e9`.

**Component rotation.** `lea eax, [esi + 1]` / `idiv` by 3 and `lea eax, [esi + 2]` /
`idiv` by 3 (`0xdf476e`–`0xdf4787`) rotate the swept component into the plane
selected by `[ebp+0x10]`; the two resulting indices are kept at `[esp+0x10]` and
`[esp+0x18]`.

**Band rows.** After the sweep the body fills the two row vectors with `1.0`
(`0x3f800000` at `0xdf4928` and `0xdf493b`) and a `10.0` constant (`0x41200000` at
`0xdf494c`, `0xdf4a8c`), transforms both, and submits each with
`call dword ptr [eax+0x38]` at `0xdf4a66` and `0xdf4b9e`. The submission block
carries `0x40c90fdb` = `6.2831855` (2π) at `0xdf49b1` and `0xdf4b79`, plus the radius
twice (`0xdf4a49`–`0xdf4a54`, `0xdf4b6d`–`0xdf4b8c`) and a zero (`0xdf497f`,
`0xdf4ac4`).

**Differences.** The block at `0xdf4a2c`–`0xdf4a34` subtracts the two transformed
rows and takes the magnitude mask `0x11fdc60`, so the band slot receives a measured
separation as well as both endpoints.

**Exit.** Cookie check through RVA `0x72e4c`, `ret 0x14`.

## What remains unknown

- What slots `+8` and `+0x38` do with the points is outside this body.
- The trig callees are identified by pattern and by the π/180 constant, not by name.
- Whether `10.0` and `1.0` are a height and a width, or two texture coordinates, is
  not decided here: they are written into the block and passed, never compared.
- The band's `2π` arc is passed as a literal; the body proves the sweep's own twelve
  steps separately, so the two arc descriptions are not required to agree.
