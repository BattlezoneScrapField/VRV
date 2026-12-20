> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x24257b`
> Historical page: `ORDNANCE-MINIMAL-CTOR-0x24257b.md`
> Historical page SHA-256: `7b7a0f4e84bbac48da9af399d4c430fc787572aeadf165d1df060e0d37797771`
> Revision ticket: T-610

# OrdnanceClass minimal constructor at `0x24257b`

49 instructions in a 198-byte body (`FUN_0102257b`, VA `0x0102257b`). Three callers: the raw
thunk at `0x6a1e`, `FUN_0101b62c` (whose site stores the BulletClass vtable `0x11c0994` after
the call), and `FUN_01026d66` (vtable `0x11c34b0`). Unlike the hub at `0x24264c`, this
constructor reads no ODF keys: it chains a base, installs the OrdnanceClass vtable, and fills
the ordnance block with constants. Takes three stack arguments (`ret 0xc`).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `a155c233676fe355689b95e216f6912dc0dda4e9362c5c7498fb6d8f247eda87`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x24257b.txt`
(49 lines), census at `evidence/deep/coverage/scout-t109-0x24257b.json`.

<!-- procedure-contracts: 0x24257b -->

## Contract

**Identity and base chain.** `call 0xfd1cc4` at `0x102258f` runs a base layer whose own
vtable `0x11b6f94` is installed by that base; `mov dword ptr [ebx], 0x11c2520` at `0x102259f`
overwrites it with the OrdnanceClass vtable, whose RTTI resolves to `.?AVOrdnanceClass@@`.

**Zeroing.** the memset helper `0xe5458d` clears 0xa8 bytes at `[ebx+0x610]`
(`0x1022594`–`0x10225a8`); `and dword ptr [esi], 0` at `0x10225ad` re-zeroes `+0x610`.

**Constants.** `+0x618 = 0x3e4ccccd` (0.2f) at `0x10225b9`; `+0x61c = 0x7149f2ca` (1e30) at
`0x10225c5`; `+0x630 = 0x42700000` (60.0) at `0x102262b`. Zeroed slots: `+0x614`, `+0x620`,
`+0x624`, `+0x628`, `+0x62c` (`0x10225cf`–`0x10222622`) and the xpl long slots
`+0x6bc`–`+0x6cc` (`0x10225ec`–`0x10222604`). Defaults: word `+0x6b0 = 1` and byte
`+0x6b2 = 1` (`0x102260a`–`0x1022613`, the RestoreFx pair), byte `+0x6b4 = 0` at
`0x102261a`, byte `+0x654 = 0` at `0x1022636`. `rep stosd` of 8 dwords at `+0x634` (the
damageValue array) with `edi` preset by `lea edi,[ebx+0x634]` at `0x10225b0`, executed at
`0x10222620`.

**No ODF reads.** The body calls only `0xfd1cc4` and `0xe5458d` besides its epilog; every
ordnance field receives a compile-time constant or zero, so ordnance built through this
constructor is configured in code, not per-ODF.

## What remains unknown

- Why two OrdnanceClass constructors coexist — this constant-only one for code-built ordnance
  (BulletClass and one more factory) versus the ODF hub's thirteen factory callers — is not
  decided by these bytes.
- The three stack arguments' meanings are not established (`ret 0xc`).
- The base `0xfd1cc4` internals are not documented in this batch.
