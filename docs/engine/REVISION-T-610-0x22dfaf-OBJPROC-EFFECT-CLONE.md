> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x22dfaf`
> Historical page: `OBJPROC-EFFECT-CLONE-0x22dfaf.md`
> Historical page SHA-256: `bf1afa7a072d5b7510bb9120a757b2d86918585e425660c398741def5b8728bd`
> Revision ticket: T-610

# Effect parameter clone at `0x22dfaf`

A 519-byte, 145-instruction body with two stack arguments (`ret 8`). It stores the
new vtable `0x11bf71c` and either copies six float parameters and one byte from a
source object or installs a measured default block. The copy path goes through
named-property helpers, so the values are written by property id rather than by
raw offset.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `afb48ee39dc1eba0f529b7869598beeff7091cb7519d6a1bc2639285c794a8fb`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x22dfaf.txt`
(145 lines), census at `evidence/deep/coverage/scout-t101-0x22dfaf.json`.

<!-- procedure-contracts: 0x22dfaf -->

## Contract

#### RVA `0x22dfaf` (VA `0x100dfaf`) — copy constructor with a default block

**Calling convention.** `thiscall` with two stack arguments (`0x100e1b3` is
`ret 8`). `[ebp+8]` is the source object, `[ebp+0xc]` is passed to the base
initializer at `0x100c67f` together with the source. The body returns `this` in
`eax` (`0x100e1a7`).

**Identity.** `[esi]` receives `0x11bf71c`, so the new object's vtable is fixed
regardless of the source (`0x100dfd6`).

**Default block.** When the source pointer is null the body jumps to
`0x100e150` and stores: `+0x5c0` dword 0, `+0xe8` = 2, `+0x5b4` = 1,
`+0x5b0` = `0x40c90fdb` (2π as float), `+0x5cc` = `0x40c90fdb`,
`+0x5b8` = 1.0f, `+0x5bc` = 1.0f, `+0x5c4` = 15.0f, byte `+0x5c8` = 1
(`0x100e150`–`0x100e19d`).

**Copy path.** `FUN_0110dd81(this+0x60, 0)` runs first, then `FUN_00f4ac31`
receives `0x57a9a9f1`, `0x40`, the returned pointer, `[this+0x1c]` and a local
buffer. Two property lookups through the import slot at `0x1133904` use the
5-character id at `0x11bf710` and the 4-character id at `0x11bf708`; their result
selects `+0x5b4` = 1, 2 or the source's own `+0x5b4` (`0x100dfd1`–`0x100e04b`).

**Copied fields.** Six floats are copied from the source at `+0x5b0`, `+0x5b8`,
`+0x5bc`, `+0x5c0`, `+0x5c4` and `+0x5cc` through the property writer
`FUN_00f4b0a5` with ids `0xce3ae5c`, `0xc07a1044`, `0x5c39c3b4`, `0xfb397f4b`,
`0x2555ad3f` and `0x7efe5b38`; byte `+0x5c8` goes through `FUN_00f4b037` with id
`0x3bfff920` (`0x100e057`–`0x100e14a`).

## What remains unknown

- The property ids are hashed-looking dwords; the names they correspond to are
  not established.
- `FUN_0110dd81` and `FUN_00f4ac31` are unnamed; only their call shape is
  measured.
- The source object's type and lifetime are outside this batch.
- The purpose of `+0xe8` = 2 and of the default 2π pair is not settled.
