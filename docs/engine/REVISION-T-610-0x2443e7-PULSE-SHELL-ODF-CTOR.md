> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x2443e7`
> Historical page: `PULSE-SHELL-ODF-CTOR-0x2443e7.md`
> Historical page SHA-256: `a4a87149cca6db2958a1255966bea3f3528adfa6251d8f780e3ac4fd9efa35a4`
> Revision ticket: T-610

# PulseShellClass constructor at `0x2443e7`

55 instructions in a 208-byte body (`FUN_010243e7`, VA `0x010243e7`). One caller: `0x2443cf`,
a wrapper that adds only the `call 0xe539be` epilog and returns (`ret 4`). The body chains the
OrdnanceClass hub `0x24264c`, installs the PulseShellClass vtable, zeroes three dwords, and
reads three keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `45c96f6398d660c2e08cee9683214d939582932fa4a51c43c691854946996c6d`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x2443e7.txt`
(55 lines), census at `evidence/deep/coverage/scout-t109-0x2443e7.json`.

<!-- procedure-contracts: 0x2443e7 -->

## Contract

**Identity and base chain.** `call 0x102264c` at `0x10243ff` runs the OrdnanceClass hub
(documented at `0x24264c`); `mov dword ptr [ebx], 0x11c2ae4` at `0x1024410` installs the
PulseShellClass vtable, whose RTTI resolves to `.?AVPulseShellClass@@`. Section CRC
`0x65e3dfd0` in `edx`.

**Zeroing.** three `stosd` at `+0x6d0` (`0x1024408`–`0x102441b`).

**Pulse keys.** float reader `0xf4b0a5`: `pulseDelay` `0xad9397bd` → `+0x6d0` (`0x1024437`),
`pulsePeriod` `0xb291f3f2` → `+0x6d8` (`0x102445f`); long reader `0xf4a637`: `xplPulse`
`0xaf6b856b` → `+0x6dc` (`0x102447c`); string→hash helper `0xfd3204`, same key → `+0x6d4`
(`0x10244a5`). Defaults from the same offsets of the `[ebp+8]` source (`esi`). `ret 8` at
`0x10244b4`.

## What remains unknown

- The pulsing behaviour consuming `+0x6d0`–`+0x6dc` is outside this body.
- Corpus: 8 files use PulseShellClass keys (plstab_c.odf, plstab_a.odf among them).
- Whether `xplPulse`'s long-vs-hash pair selects like the hub's xpl block is not decided by
  this body.
