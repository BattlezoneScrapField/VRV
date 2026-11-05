# LOD pyramid builder: `0x8b9f0`

The [coverage ledger](COVERAGE.md) attributes a procedure to a module when one of its instructions
references that module's `__FILE__` string. This page documents a single gap procedure whose bytes
never name a source file, so module binding does not place it; the contract is recovered directly
from the native body and its callees.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x8b9f0.txt` (580 lines).

## Contract

#### `0x8b9f0` — multi-level pyramid resample builder (1,849 bytes)

Inventory name `FUN_00e6b9f0`; body SHA-256 `969511f78742205f60e1a35f5c063f49913338f2020487196096d5f41f0dcd7a`;
580 decoded instructions over 1,849 bytes; 18 direct call sites (6 distinct targets) and 2 indirect.
One direct caller: `0x8cf37` (inside `FUN_00e6ccf0`, 249 instructions).

The procedure builds a multi-resolution ("pyramid") buffer set from an input level, then returns an
`HRESULT`. It is a whole-function contract with no string literals, so the purpose reading below is a
bounded hypothesis anchored on the measured structure; the exact data semantics are named only where
the instructions pin them.

**Return protocol (pinned).** The function returns `0x80070057` (`E_INVALIDARG`) when an input is
null, `0x8007000e` (`E_OUTOFMEMORY`) when either allocation fails, `0x80004005` (`E_FAIL`) when a
lookup returns null, `0x80004003` (`E_POINTER`) when a nested lookup misses, and `0` on success. These
values are stored in the local slot at `[ebp+8]` before being returned in `EAX`. It installs a
structured-exception frame (`push -1`; `push 0x111c610`; `fs:[0]`) and a `/GS` stack cookie from
`[0x123c034]`.

**Working allocations.** It pushes `0x10` and `N*80` and calls the allocator thunk `[0x113377c]`, where
`N` is the dword at `[arg+0x14]+8`. A second allocator, `FUN_00e5376a` (`0x7376a`, a 9-byte forwarder
to `0xe53e8c`), allocates an input-derived buffer. From the first allocation base it derives five
parallel sub-arrays at byte offsets `0`, `N*16`, `N*32`, `N*48` and `N*64` (`shl 4`, `shl 5`,
`lea [ecx+ecx*2]; shl 4`, `shl 6`), i.e. five 16-byte (float4) planes indexed by the same `N`. The
second allocation's base plus `[arg+0x14]+0xc` is used as a further per-level pointer set.

**Level loop (pinned).** The outer loop runs while the current level index is below `[ebp+0xc]`; each
iteration halves every active dimension with a clamp-to-one (`shr eax,1`; `cmp ecx,1`; `cmovbe eax,ecx`)
and dispatches through the 3-level record lookup `FUN_00e54670`.

**Bilinear/weighted blend (pinned shape).** The inner loops read four to six `float4` samples with
`movups`, broadcast per-level scalar weights with `shufps ...,0`, and combine them with `mulps`/`addps`
(`mulps xmm5,xmm6`; `mulps xmm0,xmm7`; `addps xmm5,xmm0`; ...; `movups [eax],xmm5`) writing a
`float4` to the destination. Two callees, `FUN_00e5d110` (`0x7d110`) and `FUN_00e63e70` (`0x83e70`),
each call `__libm_sse2_powf`, so per-level weights are power-derived.

## Callees

| callee | RVA | bytes | role |
|---|---|---|---|
| `FUN_00e5d110` | `0x7d110` | 373 | sample test / weight step; calls `__libm_sse2_powf` |
| `FUN_00e54670` | `0x74670` | 130 | 3-level record lookup: halves an index through up to 3 levels and returns a 24-byte record (`lea [edx+edx*2]; lea [eax+ecx*8]`) |
| `FUN_00e67bc0` | `0x87bc0` | 238 | per-level setup (no sub-callees) |
| `FUN_00e63e70` | `0x83e70` | 369 | block copy/blend; calls `__libm_sse2_powf` and `FUN_00e5d360` |
| `free` | `0x72ea4` | 5 | release the working buffer |
| `FUN_00e5376a` | `0x7376a` | 9 | forwarder to allocator `0xe53e8c` |

## Limits

The procedure has no string literals and no module `__FILE__` reference, so the *data* semantics
(what the five planes hold, and what the per-level weights mean) are a bounded hypothesis. The
allocator sizes, the five-plane offset arithmetic, the HRESULT return codes, the clamp-to-one level
halving, the 24-byte-record 3-level lookup and the SSE `float4` blend are read directly from the
decoded instructions.

<!-- procedure-contracts: 0x8b9f0 -->
