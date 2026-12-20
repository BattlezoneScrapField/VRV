> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x2658d0`
> Historical page: `ENVCMD-BOOTSTRAP-0x2658d0.md`
> Historical page SHA-256: `3942c32f5958be9de9597632697990020dea9137f3c610ee06acd71c628fd37a`
> Revision ticket: T-610

# Environment command subsystem bootstrap at `0x2658d0`

The initialiser for the console/environment command subsystem, and the body that
finally closes the batch's data loop: it zeroes the state blocks, writes a table
of default parameters, seeds the command buffer `0x63551f4` with a literal string,
runs `0x264a10`, and then **allocates and constructs the receiver** held at
`0x12fa7b8` — the same pointer `0x265670`/`0x265780` commit into and `0x2664c0`
frees. The size it allocates, `0x3788`, is exactly the size `0x2664c0` passes to
its release routine, so the allocation and the free are matched across the batch.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `f43539079c5f65e69bc551712ddebc4573ff74cfb20da19bd4f7fd39bd902583`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x2658d0.txt` (81 lines), census at
`evidence/deep/coverage/scout-t97-0x2658d0.json`.

<!-- procedure-contracts: 0x2658d0 -->

## Contract

#### RVA `0x2658d0` (VA `0x10458d0`) — subsystem initialiser

**Prologue.** `0x10458d0` pushes `8`, `8` and loads the string VA `0x1129ea3`
before `call 0x1118da6`; `0x10458de` then calls `0x1044ea0`, the RVA adjacent to
`0x264e50`. Neither callee is documented in this batch.

**Zeroed state.** Three `0xe5458d` fills, each with a `(dest, 0, size)` shape and
each followed by `add esp, 0xc`:

| site | destination | size |
|---|---|---|
| `0x10458ea` | `0x63552b0` | `0x14004` (81,924) |
| `0x10458fb` | `0x63551d8` | `0x74` (116) |
| `0x104590f` | `0x12fa700` | `0xb4` (180) |

Zeroing `0x12fa700` for 180 bytes covers `0x12fa700`..`0x12fa7b3`, which is the
whole parameter block `0x265670`/`0x265780` exchange, so the defaults below are
written on a known-zero base.

**Copied tables.** Four 16-byte `movaps` moves from the read-only block
`0x12592b0` to `0x1257390`, `0x12573a0`, `0x12573b0` and `0x12573c0`; one more from
`0x11fdee0` into `0x6355238` as an unaligned `movups`.

**Default parameters.** Every store is unconditional except as noted:

| site | destination | value |
|---|---|---|
| `0x104594f`..`0x1045964` | `0x635521c`, `0x6355220`, `0x6355218`, `0x6355224` | cleared |
| `0x104598c` | `0x6355230` | `0x40a00000` = 5.0f |
| `0x1045996` | `0x6355234` | `0x3e800000` = 0.25f |
| `0x10459a0` | `0x6355248` (byte) | 0 |
| `0x10459a7` | `0x63551d8` | `0x42480000` = 50.0f |
| `0x10459b1` | `0x6355214` (byte) | 1 |
| `0x10459b8` | `0x63551dc` | `0x10` = 16 |
| `0x10459c2` | `0x63551e0` | 6 — the same dword `0x265670`/`0x265780` round-trip |
| `0x10459cc` | `0x63551e4` | `0x3e4ccccd` = 0.2f |
| `0x10459d6` | `0x63551e8` | `0x41000000` = 8.0f |
| `0x10459e0` | `0x63551f0` | `0x3f0f0f0f` ≈ 0.559f |
| `0x10459ea` | `0x63551ec` | `0x41c80000` = 25.0f |
| `0x10459f4` | `0x6355228` | `0x40000000` = 2.0f |
| `0x10459fe` | `0x635522c` | `0x42480000` = 50.0f |

The page records the constants only; none of them is named, because this body does
not use any of them.

**Command buffer seed.** `0x104593f`..`0x1045a08` push `-1`, the literal string
`0x11c4a28`, `0x20` and the buffer `0x63551f4`, then call the import at
`0x1133958` — the same import and the same buffer `0x264e50` uses, with a 32-byte
limit here and 91 there. `0x1045a0e` releases four dwords, so the import is
`stdcall` with four arguments.

**Receiver construction.**

| site | instruction | effect |
|---|---|---|
| `0x1045a11` | `call 0x1044a10` | runs the batch member `0x264a10` |
| `0x1045a16` | `mov eax, [0x12fa7b8]` | any previous receiver |
| `0x1045a20`..`0x1045a3a` | free path | if non-null: clear `0x12fa7c0` and `0x12fa7bc`, then `0xe52e8d` with size `0x3788` |
| `0x1045a3b` | `push 0x3788; call 0xe52e5d` | allocator for 14,216 bytes |
| `0x1045a4f` | `call 0xe5458d` with `(esi, 0, 0x3788)` | the whole allocation is zeroed |
| `0x1045a57` | `mov ecx, esi; call 0x1049163` | constructor, RVA `0x269163`, receives `this` in `ecx` |
| `0x1045a5e` | `mov [0x12fa7b8], eax` | the constructed object becomes the receiver |

That the allocator is `0xe52e5d` and the releaser `0xe52e8d`, both handed `0x3788`,
and that `0x2664c0` repeats the release with the same size, is the strongest
cross-member evidence in the batch: allocation, construction, use and release of
`0x12fa7b8` are now all attributed.

**Epilogue.** `0x1045a63` calls `0x1118d21` before `ret`. The census records no
callers in the inventory and its VA does not occur in any data section, so in this
build it is reached from a startup path the inventory does not classify.

## What remains unknown

- `0x1118da6`, `0x1044ea0`, `0x1118d21`, `0xe52e5d`, `0xe5458d` and `0x1133958` are
  not resolved to names; only `0xe5458d`'s `(dest, value, size)` shape and the
  allocator/releaser pairing are measured.
- `0x1049163` is a constructor outside the batch; the object's layout past what
  `0x263b70` writes is not established here.
- The meaning of the default table, of the literal at `0x11c4a28`, and of the
  copied blocks is not established. No gameplay effect is claimed.
