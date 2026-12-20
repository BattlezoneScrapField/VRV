> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x24032e`
> Historical page: `MINE-CLASS-ODF-CTOR-0x24032e.md`
> Historical page SHA-256: `22287cacec310f40a00a59b5af0923f28d9230a0a9d1492bf4d24036f7bb454d`
> Revision ticket: T-610

# MineClass constructor layer at `0x24032e`

53 instructions in a 201-byte body (`FUN_0102032e`, VA `0x0102032e`). Eight callers — the
mine-family constructors — at `0x23c373`, `0x23ece2` (MagnetMine), `0x2402b6`, `0x243f64`
(ProximityMine), `0x244e9e` (SatchelCharge), `0x2457fa` (Seeker), `0x24a264`, `0x24acd4`;
each passes `ecx` = the new object and two stack arguments (`ret 8`). The body runs a base
layer, installs the MineClass vtable, zeroes the mine block, and reads three ODF keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `fe45f6b794e7e359190335943a5eb10a2ab0685d07b0cfa12a5618f8326e485d`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x24032e.txt`
(53 lines), census at `evidence/deep/coverage/scout-t109-0x24032e.json`.

<!-- procedure-contracts: 0x24032e -->

## Contract

**Identity and base chain.** `call 0xf12814` at `0x1020346` runs a base layer that installs
the BuildingClass vtable `0x119b43c`; `mov dword ptr [ebx], 0x11c1f58` at `0x1020357`
overwrites it with the MineClass vtable, whose RTTI resolves to `.?AVMineClass@@`.

**Zeroing.** `lea ecx,[ebx+0x2750]` / `mov edi,ecx` / `xor eax,eax` / three `stosd` at
`0x102034f`–`0x1020367` clear 0xc bytes at `+0x2750`.

**lifeSpan.** float reader `0xf4b0a5`, key `0xf8f887c3`, section CRC `0x76f3b6d0` in `edx` →
`+0x2750` (`0x102037c`), default from `[defaults+0x2750]` of the `[ebp+8]` source (`esi`).

**xplBlast, two forms.** long reader `0xf4a637`, key `0x2c9fd707` → `+0x275c` (`0x1020399`)
with default `[ebx+0x1bc4]` (this object, not the source); string→hash helper `0xfd3204` with
the same key → `+0x2754` (`0x10203c4`) with default `[defaults+0x2754]`.

**detonateExpire.** bool reader `0xf4b037`, key `0x4212799d` → `+0x2758` (`0x10203e0`),
default byte `[defaults+0x2758]`. `ret 8` at `0x10203f4`.

## What remains unknown

- `detonateExpire` occurs in no corpus ODF (54 files use MineClass keys; `lifeSpan`/`xplBlast`
  led by dabomb.odf), so its in-corpus behaviour is untested.
- Which of the two `xplBlast` forms (`+0x2754` hash vs `+0x275c` long id) the explosion code
  prefers is outside this body.
- The base `0xf12814` (BuildingClass layer) is not documented in this batch.
- The meaning of the forwarded second stack argument is not established by this body.
