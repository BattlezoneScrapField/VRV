> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x243950`
> Historical page: `POPPER-CLASS-ODF-CTOR-0x243950.md`
> Historical page SHA-256: `7c79f094540e0736b7fcccc62962cfa52cf320af5836171a62baa2d62730789c`
> Revision ticket: T-610

# PopperClass constructor at `0x243950`

102 instructions in a 429-byte body (`FUN_01023950`, VA `0x01023950`). One caller: `0x243938`,
a wrapper that stores the OrdnanceClass vtable `0x11c2520` after the call. The body chains the
shared popper base `0x101cb80`, installs the PopperClass vtable, zeroes `+0x6d0`–`+0x6ef`,
and reads nine keys.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `8914b5f881727a9f96b80b0cf29709744d6d06ab7a25f528c3e35ef79d4433e7`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x243950.txt`
(102 lines), census at `evidence/deep/coverage/scout-t109-0x243950.json`.

<!-- procedure-contracts: 0x243950 -->

## Contract

**Identity and base chain.** `call 0x101cb80` at `0x1023968` runs the shared popper base (also
used by `0x244b3e`; that base calls the OrdnanceClass hub `0x102264c` and installs the
GrenadeClass vtable `0x11c1088`); `mov dword ptr [esi], 0x11c26c0` at `0x1023973` installs the
PopperClass vtable, whose RTTI resolves to `.?AVPopperClass@@`.

**Zeroing.** `rep stosd` of 8 dwords at `+0x6d0` (`0x102397e`–`0x1023989`).

**Targeting keys (float reader `0xf4b0a5`, section CRC `0xf95753e9`).** `scanRange`
`0x525f262a` → `+0x6d4` (`0x10239a9`), `targetAngle` `0x4bd90eae` → `+0x6d8` (`0x10239d4`),
`aimAngle` `0x498693db` → `+0x6dc` (`0x10239ff`); defaults from the same offsets of the
`[ebp+8]` source (`ebx`).

**Target flags (int reader `0xf4aad6`).** `TargetHidden` `0xb026a83a` → `+0x6e0`
(`0x1023a1c`), `TargetInteractable` `0x911e1e6b` → `+0x6e4` (`0x1023a3e`).

**launchXpl, dual form.** long reader `0xf4a637`, key `0x8822fc0d` → `+0x6f0` (`0x1023a60`);
string→hash helper `0xfd3204`, same key → `+0x6d0` (`0x1023a81`).

**launchOrd, dual form.** reader `0xf4ab0d`, key `0x1659005f` → `+0x6f4` (`0x1023a9e`);
string→hash `0xfd3204` → `+0x6ec` (`0x1023acc`).

**TeamFilter.** int reader `0xf4aad6`, key `0x34cb08bf` → `+0x6e8` (`0x1023ae4`); no clamp in
this body. `ret 8` at `0x1023afa`.

## What remains unknown

- `targetAngle` and `aimAngle` key names come from the CRC table; neither occurs in the corpus
  (PopperClass keys occur in 1 file, hailshot.odf).
- What type `0xf4ab0d` reads (it is distinct from the float/int/long/bool readers) is not
  established by this body.
- The shared base `0x101cb80` clamps a speed by dividing by the 12.5 constant at `0x1245ce8`;
  its full contract is not documented in this batch.
