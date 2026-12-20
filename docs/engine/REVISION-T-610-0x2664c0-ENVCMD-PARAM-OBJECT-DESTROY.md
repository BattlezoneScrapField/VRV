> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x2664c0`
> Historical page: `ENVCMD-PARAM-OBJECT-DESTROY-0x2664c0.md`
> Historical page SHA-256: `12ebf288b16142f7e7f8fa292b3a312f31db5917c6a754e3a2ffed4c6838890e`
> Revision ticket: T-610

# Environment command parameter object destroy at `0x2664c0`

This body releases the object that `0x265780` commits into: it calls a teardown on
the global owner at `0x12fa6ac`, clears the two counters at `0x12fa7bc` and
`0x12fa7c0`, frees the receiver held at `0x12fa7b8`, and always nulls that
pointer. The binding to the environment command subsystem is **data**, not a call
edge: `0x12fa7b8` is the same receiver `0x265780` dereferences at `+0x18` and the
same pointer whose two guard flags `0x265780` tests. No dispatcher call site into
this body exists.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `257074b093f974c8890f948bc58ef6a299e0f35f6d764869d146db3084894ee4`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x2664c0.txt` (14 lines), census at
`evidence/deep/coverage/scout-t97-0x2664c0.json`.

<!-- procedure-contracts: 0x2664c0 -->

## Contract

#### RVA `0x2664c0` (VA `0x10464c0`) — parameter object release

| site | instruction | effect |
|---|---|---|
| `0x10464c0` | `mov ecx, 0x12fa6ac` | the global owner is the `this` pointer for the next call |
| `0x10464c5` | `call 0x10ad170` | owner teardown; the callee is outside this batch |
| `0x10464ca` | `mov eax, [0x12fa7b8]` | the receiver pointer |
| `0x10464cf` | `test eax, eax` / `je 0x10464ee` | with no receiver, both counters are left untouched |
| `0x10464d3` | `and dword ptr [0x12fa7c0], 0` | counter cleared |
| `0x10464da` | `and dword ptr [0x12fa7bc], 0` | counter cleared |
| `0x10464e1` | `push 0x3788; push eax; call 0xe52e8d` | `0xe52e8d` is the release routine the batch's `0x2658d0` also calls; `0x3788` is 14,216 |
| `0x10464ec` | `pop ecx; pop ecx` | two argument dwords released |
| `0x10464ee` | `and dword ptr [0x12fa7b8], 0` | the receiver is nulled on **both** paths |

The unconditional null at `0x10464ee` is what makes the body safe to call twice:
after the first call the pointer is zero and the second call skips the free. The
counters are only be cleared when a receiver existed, so a repeated call leaves
them at their previous value rather than re-zeroing them.

## What remains unknown

- `0x10ad170` is not documented and its argument is only `ecx`; the teardown is
  inferred from the receiver global it is handed.
- The meaning of `0x12fa7bc` and `0x12fa7c0`, and why `0x3788` is the size passed
  to `0xe52e8d`, are not established by this body.
- No gameplay effect is claimed.
