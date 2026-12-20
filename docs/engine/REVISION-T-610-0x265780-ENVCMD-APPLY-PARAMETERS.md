> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x265780`
> Historical page: `ENVCMD-APPLY-PARAMETERS-0x265780.md`
> Historical page SHA-256: `78a1a15146d9cb69b1529b40e922f0fa67be80600821b4e6982c4a4c41556dee`
> Revision ticket: T-610

# Environment command parameter commit at `0x265780`

This body commits the environment command subsystem's pending numeric parameters:
eighteen measured `float` globals are copied into three fixed destination blocks,
one dword and one float reach separate receivers, and the pending state is cleared.
It is one of the four T-97 procedures the console/environment command dispatcher
`FUN_00e4c6a2` calls directly (`ENVIRONMENT-COMMANDS.md`), at `0x6f6a9`,
`0x6fd2d` and `0x6fd39`; the other callers are `0x26565d` inside `FUN_01044ff0`
and `0x265b05` inside `FUN_01045a70`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `91173b31e67401776f30d563da2be54b447f879d701577e3ccf68b2eb666775f`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x265780.txt` (45 lines), census at
`evidence/deep/coverage/scout-t97-0x265780.json`. Regenerate both with
`python evidence/deep/coverage/scout-capture.py --ticket T-97 --rva 0x265780`.

<!-- procedure-contracts: 0x265780 -->

## Contract

#### RVA `0x265780` (VA `0x1045780`) — environment command parameter commit

**Identity.** The little-endian VA `0x1045780` does not occur in any data
section of the capture, so the body is reached only through direct calls; it is
not a virtual method and not a table entry.

**Guard.** The copy block is entered only when all three conditions hold; any
failure jumps straight to the tail at `0x10458af`:

| site | condition |
|---|---|
| `0x1045780` | `ecx = [0x12fa7b8]` must be non-null — it is the receiver used again at `0x10458aa` |
| `0x104578e` | byte `[0x12fa70c]` must be non-zero |
| `0x104579b` | dword `[0x12fa708]` must be non-zero |

**Copies.** Eighteen `movss` pairs move a `float` global to a fixed destination,
in three groups of six:

| group | sources | destinations |
|---|---|---|
| 1 | `0x12fa780`, `0x12fa784`, `0x12fa788`, `0x12fa710`, `0x12fa714`, `0x12fa718` | `0x629f5c4`, `0x629f5c8`, `0x629f5cc`, `0x629f5ec`, `0x629f5f0`, `0x629f5f4` |
| 2 | `0x12fa720`, `0x12fa724`, `0x12fa728`, `0x12fa730`, `0x12fa734`, `0x12fa738` | `0x629f730`, `0x629f734`, `0x629f738`, `0x629f728`, `0x629f874`, `0x629f878`, `0x629f87c` |
| 3 | `0x12fa750`, `0x12fa754`, `0x12fa758`, `0x12fa7b0` | `0x629f5e4`, `0x629f86c`, and the receiver slot `[ecx + 0x18]` |

The stated destinations are the operands the decoder printed; group 2 and group 3
share the `0x629f7xx` and `0x629f8xx` blocks with group 1, so the layout is three
interleaved six-float records rather than three separate arrays. The exact
correspondence between a source global and its meaning is **not** established.

**Scalars.** `0x1045820` reads dword `[0x12fa7ac]` into `[0x63551e0]` at
`0x10458a5`, and `0x104589d` reads `float [0x12fa7b0]` into `[ecx + 0x18]` at
`0x10458aa`, that is into the guarded receiver from `0x12fa7b8`.

**Tail (runs on both paths).**

| site | instruction | effect |
|---|---|---|
| `0x10458af` | `and dword ptr [0x12fa708], 0` | pending dword cleared |
| `0x10458b6` | `mov byte ptr [0x12fa70c], 0` | pending byte cleared |
| `0x10458bd` | `mov dword ptr [0x12fa6fc], 0x3f800000` | `0x12fa6fc` reset to the float `1.0` |

Because the tail runs even when the guard rejects, a call with no pending
parameters still clears the two flags and rewrites `0x12fa6fc` to `1.0`; it is
not a pure no-op. The body makes no calls, so it has no callee evidence beyond
the imports it does not use.

## What remains unknown

- The three destination blocks are fixed globals, not a heap object, so the
  commit is process-wide rather than per-instance.
- The meaning of the eighteen floats, of `0x63551e0`, and of the receiver field
  at `+0x18` is not established by this body; naming them would require the
  producer that fills `0x12fa7xx`.
- No gameplay effect is claimed.
