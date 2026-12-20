> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x24264c`
> Historical page: `ORDNANCE-CLASS-ODF-CTOR-0x24264c.md`
> Historical page SHA-256: `d40ce6dcc0c7675529363dac736a2f65d8e52a913a8af41d790dbb3c02b47641`
> Revision ticket: T-610

# OrdnanceClass constructor (ODF hub) at `0x24264c`

383 instructions in a 1632-byte body (`FUN_0102264c`, VA `0x0102264c`). Thirteen callers —
the derived ordnance factories — at `0x239d94`, `0x239dc4`, `0x23b617`, `0x23b688`,
`0x23cb90`, `0x23dde8`, `0x23e293`, `0x23fa42` (MagnetShell), `0x24118f` (Missile),
`0x24256e`, `0x2443ff` (PulseShell), `0x246ad3`, `0x247195`; each stores its own vtable after
the call. The body is the family's ODF hub: 22 keys, the shot-geometry loader, and the xpl
dual-form block.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `3eb39f6416889e715b550c0ea478b2fcee804a50ad9f0437b7e67dec90107a6a`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x24264c.txt`
(383 lines), census at `evidence/deep/coverage/scout-t109-0x24264c.json`.

<!-- procedure-contracts: 0x24264c -->

## Contract

**Identity and base chain.** `call 0xfd1fec` at `0x1022664` runs the base layer; `mov dword
ptr [ebx], 0x11c2520` at `0x102267b` installs the OrdnanceClass vtable, whose RTTI resolves to
`.?AVOrdnanceClass@@`. The memset helper `0xe5458d` clears 0xa8 bytes at `+0x610`
(`0x102266d`–`0x1022681`). Section CRC `0x5da6cb99` in `edx`.

**shotGeometry and shotScale.** `0x102268d`–`0x10226a6` calls the shot-geometry loader
`0xfd1887` with keys `0xff5a2eb3` (`shotGeometry`) and `0xe1114302` (`shotScale`); the
returned handle is stored at `+0x19c` (`0x10226ab`), and when nonzero its `+0x30c` float
presets `+0x610` (`0x10226b5`), else `+0x610` stays zero (`0x10226c3`).

**shotRadius / LifespanBeforeCollidesWithOwner.** `shotRadius` `0xb36ad3e3` → `+0x610`
(`0x10226db`), default = the geometry preset just written; `LifespanBeforeCollidesWithOwner`
`0x71b63fd0` → `+0x618` (`0x1022705`).

**xpl dual-form block.** Each explosion key is read twice: a long id through `0xf4a637` into
`+0x6bc`–`+0x6cc` and a string hashed through `0xfd3204` into `+0x69c`–`+0x6ac` — `xplGround`
`0x3ccef605` (`0x1022722`/`0x102272d`), `xplVehicle` `0x703c8288` (`0x1022763`/`0x102279a`),
`xplPerson` `0xe440a441` (`0x10227c4`/`0x10227e2`), `xplBuilding` `0x6e8568a1`
(`0x1022805`/`0x1022823`), `xplExpire` `0x4c09520` (`0x1022846`/`0x1022869`).

**lifeSpan / shotSpeed / ammoCost.** `lifeSpan` `0xf8f887c3` → `+0x61c` (`0x102288d`);
`shotSpeed` `0x2d80f1ea` → `+0x620` (`0x10228b9`), then `+0x624 = shotSpeed × 1.5`
(`mulss xmm0, dword ptr [0x11fd330]` at `0x10228cd`, store `0x10228d8`); `ammoCost` `0x31ac2fcb` → `+0x614`
(`0x10228ee`).

**Booleans.** bool reader `0xf4b037`: `IsArcing` `0x81de8ea5` → `+0x6b4` (`0x102291c`),
`RestoreFxSavegame` `0x4355834d` → `+0x6b0` (`0x102293d`), `RestoreFxLockstep` `0x1b2d197a` →
`+0x6b1` (`0x102295e`), `RestoreFxVisual` `0xb73b7f31` → `+0x6b2` (`0x102297f`).

**damageValue family.** `damageValue(N)` `0xad9a37c1` → `+0x634` (`0x10229ab`), then
`+0x638 = 1.0` (`0x10229b8`). `damageValue(L)` `0x0d68a9ce` → `+0x63c` (`0x10229e1`),
`damageValue(H)` `0x484c8867` → `+0x640` (`0x1022a3c`), `damageValue(S)` `0xa0be0ff5` →
`+0x648` (`0x1022aa1`), `damageValue(D)` `0x8720ea9c` → `+0x64c` (`0x1022afc`),
`damageValue(A)` `0x101d0ae9` → `+0x650` (`0x1022b57`). Each of L/H/S/D/A, when the reader
reports found, is divided by the N value held at `[esi] = +0x634` and stored back
(`divss xmm0, xmm1` at `0x1022a0b`, `0x1022a66`, `0x1022acb`, `0x1022b26`, `0x1022b81`),
behind a `ucomiss` against the 0.0 constant at `0x11fd04c` (`0x10229f6` and repeats). The
slot at `+0x644` is preset to 1.0 (`0x1022a78`) with no key read in this body.

**shotSound.** string reader `0xf4ac31`, key `0xdad56ed9`, 0x40 bytes → `+0x654`
(`0x1022bad`); hashed by `0x110dd81` and cached at `+0x694` (`0x1022bba`–`0x1022bcb`).

**Lead positions and renderName.** `leadPositionMinTime` `0x232663c9` → `+0x62c`
(`0x1022bea`), clamped ≥ 0 (`maxss xmm0, dword ptr [0x11fd04c]` at `0x1022c2d`); `leadPositionMaxTime`
`0xcb5a4a9c` → `+0x630` (`0x1022c19`), raised to min+ε (`0x1022c49`–`0x1022c55`).
`renderName` `0x1fcdaa3c` is read through `0xf4af4f` into `+0x6b8` (`0x1022c64`) and hashed
through `0xfd3204` into `+0x698` (`0x1022c82`).

**Derived range.** `+0x628 = shotSpeed × lifeSpan` (`0x1022c87`–`0x1022c9c`). `ret 8` at
`0x1022ca9`.

## What remains unknown

- Which of the two xpl forms (long id `+0x6bc`–`+0x6cc` vs hash `+0x69c`–`+0x6ac`) the
  explosion code prefers is outside this body.
- The `ucomiss`/`lahf`/`test ah,0x44`/`jnp` guard around each damageValue divide compiles to a
  zero-test of N; whether the `xorps` arm is reachable is not decided by these bytes.
- `shotScale` is consumed by the geometry loader; whether it also has an independent slot is
  not shown here.
- Corpus: 268 files use OrdnanceClass keys, dominated by artill.odf.
