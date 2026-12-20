> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe5a37`
> Historical page: `OBJPROC-AIM-NORMALISE-0xe5a37.md`
> Historical page SHA-256: `054b5ccaa8076374d5e7df5544303bdd3166c0d446a06b560d4446520f392276`
> Revision ticket: T-610

# Normalised direction to the owner and a follow-up gate at `0xe5a37`

A `thiscall` with no arguments. It reads the object's own position and the
position of the object at `[this + 0xb4]`, normalises the difference with the
classic fast inverse square root, scales it, and hands the result to the same
four-call test sequence used by the rest of this family. A second branch, taken
when `[this + 0x128]` is non-zero, skips the geometry entirely and copies two
fields out of `[world + 0x738]`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `2882a88b6c0b5219d0da1135c6a3c0d80f21ea211a6a3bd1938315b0a7be1701`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe5a37.txt` (129 lines), census at
`evidence/deep/coverage/scout-t98-0xe5a37.json`.

<!-- procedure-contracts: 0xe5a37 -->

## Contract

#### RVA `0xe5a37` (VA `0xec5a37`) — direction normalise, test, follow-up

**Branch on `[this + 0x128]`.** `0xec5a40` compares the dword with zero and
jumps to `0xec5be9` when it is set. That path calls `0x103bd23(world)` at
`0xec5bec`, then copies `[[world + 0x738] + 0x20]` into `[this + 0x1c]` and
`[[world + 0x738] + 0x24]` into `[this + 0x24]` at `0xec5bf1`..`0xec5c09`.
Nothing else is done in that path.

**Delta.** `0xec5a4d` loads `[this + 0xb4]` and `0xec5a55` calls `0xdeabb1` to
get its `+0x30` triple. `0xec5a60` fetches the world position the same way.
`0xec5a7a`..`0xec5a8d` computes `target - source` into `xmm3`, `xmm4`, `xmm5`.

**Fast inverse square root.** `0xec5a92`..`0xec5aab` forms the squared length
and clamps it with `maxss [0x11fd0a0]`. `0xec5a88` loads the magic constant
`0x5f375a86`; `0xec5abc` multiplies by `[0x11fd1d4]`, `0xec5ac7` shifts the
integer form right by one and `0xec5ac9` subtracts it — the first approximation
of the reciprocal square root. Two Newton steps follow (`0xec5ad4`..`0xec5af2`)
using `[0x11fd330]` as the 1.5 constant. The result is multiplied by
`[0x11fd5f8]` at `0xec5af6`..`0xec5b2b`.

**Scaled vector.** The three components are stored at `[ebp - 0x30]`,
`[ebp - 0x2c]`, `[ebp - 0x28]` and again at `[ebp - 0x18]`, `[ebp - 0x14]`,
`[ebp - 0x10]`. `0xec5b4d` re-fetches the world position and multiplies each
`+0x30`..`+0x38` component by the corresponding unit vector component into
`[ebp - 0x24]`..`[ebp - 0x1c]`.

**Tests.** `0xec5b85` calls `0xec5476(this, &[ebp - 0x18])`; `0xec5b9f` calls
`0xe8344a(world, [this + 0xb8], &[ebp - 0x24], &[ebp - 0x18], 0)`;
`0xec5bb0` calls `0xe82a06(world, &[ebp - 0x24], &[ebp - 0x18])`; `0xec5bce`
calls `0xec5634(this, …)` with the three vectors and the accumulated flag.

**Follow-up.** `0xec5bd5` calls `0xec3777(this)`; when it returns non-zero,
`0xec5be2` calls `0xec59c0(this)`.

## What remains unknown

- `0xec3777` and `0xec59c0` are outside this batch; the branch they gate is
  measured but not named.
- The meaning of `[this + 0x128]` is not established, so the two paths cannot be
  labelled as *precomputed* and *live* or anything equivalent.
- `0xdeabb1` returns a pointer whose `+0x30` triple is used as a position here;
  the same accessor appears across the family, but its declaration is not part
  of the batch.
- The magic-constant sequence proves a reciprocal square root; it does not prove
  what the unit vector is *for*.
- No gameplay effect is claimed.
