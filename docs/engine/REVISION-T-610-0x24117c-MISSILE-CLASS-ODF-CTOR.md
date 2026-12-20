> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x24117c`
> Historical page: `MISSILE-CLASS-ODF-CTOR-0x24117c.md`
> Historical page SHA-256: `89e73de4e26c480f1f0b8d44459145c52eaeeffd5a11a3edd99ed15db53d9eed`
> Revision ticket: T-610

# MissileClass constructor layer at `0x24117c`

131 instructions in a 505-byte body (`FUN_0102117c`, VA `0x0102117c`). Eight callers — the
missile-variant factories — at `0x23cd08`, `0x23cd38`, `0x23d196`, `0x23d1c6`, `0x2410d9`,
`0x244669`, `0x244699`, `0x248876`; each stores its own vtable right after the call (observed:
`0x11c123c`, `0x11c13f0`, `0x11c2c98`, `0x11c3c74`). The body chains the OrdnanceClass hub
`0x24264c`, installs the MissileClass vtable, zeroes the flight block, and reads ten ODF keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `cc7ef3fc7fad58df9b41d24369244b25f40cc8ae778ed19cefbf313380934b10`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x24117c.txt`
(131 lines), census at `evidence/deep/coverage/scout-t109-0x24117c.json`.

<!-- procedure-contracts: 0x24117c -->

## Contract

**Identity and base chain.** `call 0x102264c` at `0x102118f` runs the OrdnanceClass hub;
`mov dword ptr [esi], 0x11c212c` at `0x102119c` installs the MissileClass vtable, whose RTTI
resolves to `.?AVMissileClass@@`. Section CRC `0x580f63aa` in `edx` from `0x10211b1`.

**Zeroing.** `lea edx,[esi+0x6d0]` / `mov edi,edx` / `rep stosd` with `ecx = 0xa` at
`0x1021194`–`0x10211a7` clears 0x28 bytes at `+0x6d0`.

**velocForward with owner fallback.** float reader `0xf4b0a5`, key `0x883bec3c` → `+0x6d0`
(`0x10211c3`), default from `[defaults+0x6d0]`. When the reader returns not-found
(`test al,al`/`jne` at `0x10211d2`) and the source equals its own `+0x18c` reference
(`cmp ebx, dword ptr [ebx + 0x18c]` at `0x10211d6`), the body copies this object's `+0x620` — the
OrdnanceClass `shotSpeed` slot — into `+0x6d0` (`0x10211de`–`0x10211e4`).

**Derived speed ceiling.** `0x10211ea`–`0x10211211`: `velocForward × 1.5` (constant at
`0x11fd330`, `mulss` at `0x10211f8`) is maxed into `+0x624` (`maxss [esi+0x624]` at
`0x1021209`, store `0x1021211`).

**Flight keys (float reader `0xf4b0a5`).** `accelThrust` `0x1e595d78` → `+0x6d4`
(`0x1021227`), `delayTime` `0x3f37af44` → `+0x6d8` (`0x102124f`), `rampTime` `0xdbb190af` →
`+0x6dc` (`0x1021277`), `omegaTurn` `0x412cd4b1` → `+0x6e0` (`0x102129f`), `omegaWaver`
`0xeb65ddae` → `+0x6e4` (`0x10212c7`), `rateWaver` `0xfb8f3682` → `+0x6e8` (`0x10212ef`),
`avoidRange` `0x3e5da30d` → `+0x6f0` (`0x1021337`), `avoidStrength` `0xec2ac32d` → `+0x6f4`
(`0x102135f`). All defaults from the same offsets of the `[ebp+8]` source.

**TeamFilter.** int reader `0xf4aad6`, key `0x34cb08bf` → `+0x6ec` (`0x102130c`); no clamp in
this body. `ret 8` at `0x1021372`.

## What remains unknown

- The `+0x18c` self-reference test is read only as an owner-relationship guard; the field's
  full semantics live outside this body.
- Which factory corresponds to which missile vtable beyond the four cited is not enumerated
  by this batch.
- Corpus: 34 files use MissileClass keys; `omegaTurn` appears in 31, led by the `fafmsl*.odf`
  family.
- The runtime consumers of `+0x6d0`–`+0x6f4` are outside this body.
