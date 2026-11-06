# RadarPopperClass constructor at `0x244b3e`

32 instructions in a 133-byte body (`FUN_01024b3e`, VA `0x01024b3e`). One caller: `0x244b26`,
a wrapper that adds only the `call 0xe539be` epilog and returns (`ret 4`). The body chains the
shared popper base `0x101cb80`, installs the RadarPopperClass vtable, zeroes two dwords, and
reads two keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x244b3e.txt`
(32 lines), census at `evidence/deep/coverage/scout-t109-0x244b3e.json`.

<!-- procedure-contracts: 0x244b3e -->

## Contract

**Identity and base chain.** `call 0x101cb80` at `0x1024b56` runs the shared popper base
(documented at `0x243950`); `mov dword ptr [edi], 0x11c2e40` at `0x1024b65` installs the
RadarPopperClass vtable, whose RTTI resolves to `.?AVRadarPopperClass@@`. Section CRC
`0x2e993079` in `edx` (`0x1024b5d`, `0x1024bac`).

**Zeroing.** `mov dword ptr [edi+0x6d0], eax` / `mov dword ptr [edi+0x6d4], eax` with
`eax = 0` (`0x1024b6b`–`0x1024b71`).

**Launch keys.** long reader `0xf4a637`: `launchXpl` `0x8822fc0d` → `+0x6d8` (`0x1024b8a`);
reader `0xf4ab0d`: `launchOrd` `0x1659005f` → `+0x6dc` (`0x1024ba7`). Defaults from the same
offsets of the `[ebp+8]` source (`esi`). `ret 8` at `0x1024bc0`.

## What remains unknown

- Unlike `0x243950`, this body reads no string/hash dual forms and no TeamFilter; whether
  RadarPopperClass inherits them from the base is not shown by these bytes.
- Corpus: 6 files use RadarPopperClass keys, led by popshell.odf.
- The `0xf4ab0d` reader's type is not established by this body.
