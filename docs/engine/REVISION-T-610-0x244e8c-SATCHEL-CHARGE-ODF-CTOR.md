> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x244e8c`
> Historical page: `SATCHEL-CHARGE-ODF-CTOR-0x244e8c.md`
> Historical page SHA-256: `921752cc485bb579ceeffc74282d11186ad0329790c0c8bacfc3ce09b94716c5`
> Revision ticket: T-610

# SatchelChargeClass constructor at `0x244e8c`

28 instructions in an 83-byte body (`FUN_01024e8c`, VA `0x01024e8c`). One caller: `0x244e38`,
a wrapper that adds only the `call 0xe539be` epilog and returns (`ret 4`). The body chains the
MineClass layer `0x24032e`, installs the SatchelChargeClass vtable, zeroes two dwords, and
reads one key.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `d9fd9164d6425f3010799b070f1e1601f6fcb05f7aed4436dc4b889b3e062a68`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x244e8c.txt`
(28 lines), census at `evidence/deep/coverage/scout-t109-0x244e8c.json`.

<!-- procedure-contracts: 0x244e8c -->

## Contract

**Identity and base chain.** `call 0x102032e` at `0x1024e9e` runs the MineClass layer
(documented at `0x24032e`); `mov dword ptr [edi], 0x11c30a8` at `0x1024ea9` installs the
SatchelChargeClass vtable, whose RTTI resolves to `.?AVSatchelChargeClass@@`. Section CRC
`0xbce5f055` in `edx` (`0x1024eca`).

**Zeroing.** `and dword ptr [edx], 0` / `and dword ptr [edx+4], 0` with `edx = edi+0x2760`
(`0x1024ea3`–`0x1024eb2`) clear `+0x2760`/`+0x2764`.

**UseCockpitTimer.** bool reader `0xf4b037`, key `0x250aa806` → `+0x2760` (`0x1024ec5`),
default byte `[defaults+0x2760]` of the `[ebp+8]` source (`esi`). `ret 8` at `0x1024edc`.

## What remains unknown

- `UseCockpitTimer` occurs in no corpus ODF (SatchelChargeClass keys: 0 files) — the key name
  comes from the CRC table, and the cockpit-timer behaviour itself is outside this body.
- Whether the timer reads `+0x2760` at runtime is not established by this batch.
