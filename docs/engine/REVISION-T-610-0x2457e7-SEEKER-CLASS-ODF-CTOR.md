> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x2457e7`
> Historical page: `SEEKER-CLASS-ODF-CTOR-0x2457e7.md`
> Historical page SHA-256: `5604fa4d433c738541ee58072f2dc3914120e8c15e19c6140f5e3a50fb6e8184`
> Revision ticket: T-610

# SeekerClass constructor at `0x2457e7`

55 instructions in a 173-byte body (`FUN_010257e7`, VA `0x010257e7`). One caller: `0x2457cf`.
The body chains the MineClass layer `0x24032e`, installs the SeekerClass vtable, zeroes three
dwords, and reads three keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `15996b280ab163ca993dd4bd3990584aff034e635687ec0b72f25c71549cf456`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x2457e7.txt`
(55 lines), census at `evidence/deep/coverage/scout-t109-0x2457e7.json`.

<!-- procedure-contracts: 0x2457e7 -->

## Contract

**Identity and base chain.** `call 0x102032e` at `0x10257fa` runs the MineClass layer
(documented at `0x24032e`); `mov dword ptr [ebx], 0x11c3310` at `0x1025805` installs the
SeekerClass vtable, whose RTTI resolves to `.?AVSeekerClass@@`. Section CRC `0x5fb0cfa0` in
`edx` (`0x102581b`).

**Zeroing.** three `stosd` at `+0x2760` (`0x10257ff`–`0x1025812`).

**Seeker keys.** float reader `0xf4b0a5`: `searchRange` `0xdde618e4` → `+0x2760`
(`0x102582c`), `floatVeloc` `0xcc2c9ccb` → `+0x2764` (`0x1025856`), `setAltitude`
`0x6485224` → `+0x2768` (`0x102587e`); defaults from the same offsets of the `[ebp+8]` source
(`esi`). `ret 8` at `0x1025891`.

## What remains unknown

- The seeking behaviour consuming these floats is outside this body; it establishes only the
  loads.
- Corpus: 3 files use SeekerClass keys, led by seeker_f.odf.
- `setAltitude`'s unit (height versus speed) is not decided by these bytes.
