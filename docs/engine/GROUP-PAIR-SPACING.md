# Group pair-spacing pass: `0x23f175`

The [coverage ledger](COVERAGE.md) attributes a procedure to a module when one of its instructions
references that module's `__FILE__` string. This page documents a single gap procedure whose bytes
never name a source file, so module binding does not place it; the contract is recovered directly
from the native body and its callees. The procedure has zero direct callers, so it is reached only
by indirect dispatch, and nothing here names the dispatching site.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x23f175.txt` (430 lines).

## Contract

#### `0x23f175` — two-pass neighbor float3 pair-spacing (1,849 bytes)

Inventory name `FUN_0101f175`; body SHA-256 `182e184927a934c860457074a6b02c1542747343e9bc9466bd7659342e88e43f`;
430 decoded instructions over 1,849 bytes; 11 direct call sites (7 distinct targets); 32 conditional
jumps, 6 direct jumps, 1 exit; no strings. Direct callers: none (reached only by indirect dispatch).

The body installs a `/GS` stack cookie from `[0x123c034]` and returns via `ret 4`, so it takes one
stack argument (`[ebp+8]`) in addition to `this` in `ECX`. Everything below is read from the decoded
instructions; the *purpose* reading ("pair spacing among objects held in shared result tables") is a
bounded hypothesis, named only where the arithmetic pins it.

**Setup phase (pinned).** The procedure calls `0x10beb70` with a stack buffer and reads a scalar
result at `[esp+0x5c]`, adds it to an accumulator at `[this+0x410]`, passes the sum to `0x10beb30`,
then zeroes `[this+0x410]`. It then snapshots `[this+0x2e0]`, calls `FUN_0101aadb` (`0x23aadb`) once
with the buffer pointer, and re-reads `[this+0x2e0]`; if the snapshot changed during the call it
exits skipping both collection passes (`jne 0x101f897`). the record pointer `EBX` is `[this+0x41c]`.

**Two-pass collection (pinned).** Both passes collect candidate rows through twice-called
`FUN_00ff9706` (`0x219706`) with capacity `0x200` into a stack row buffer, reading table
`0x12595f0` in pass 1 and `0x1259608` in pass 2; the row count is `min(returned, 0x200)` (`cmp
eax, esi`; `cmovl edx, eax`). Pass 1 drives its relation mode from the `low nibble` of
`[ebx+0x708]` (modes 0–4); pass 2 from the `high nibble` (modes 0x00, 0x10, 0x20, 0x30, 0x40),
where mode 0 skips the relation filter. The relation tests are, per mode: a set comparison of
`[this+0x2e8]` against the candidate's `[esi+0x2e8]` low-nibble (`xor eax,ecx; test al,0xf`), a
group bitmask `(1 << (w & 0xf))` tested against `[[0x126d940] + 0x14]`, and the same set comparison
by the candidate's own `ebx` vs `this` record field `[ebx+0x1c]` compared to the candidate
record's `[record+0x1c]`; a leftover self-row (`esi == edi`) is skipped in both passes.

**Per-candidate adjustment (pinned).** For each surviving row the delta is built as the
post-`FUN_00deabb1` (`0xabb1`) record fields at `[ret+0x30..0x38]` minus a second operand read from
the local slot `[esp+0x1c]` (`mov ecx,[esp+0x1c]`; `subss xmm5,[ecx]`). Both passes make the
`0xabb1` record call per row with the candidate in `ECX` (`mov ecx,esi` before the calls at
`0x101f39c` and `0x101f6be`); the once-per-frame call with `this` in `ECX` (`0x101f201`) supplies
the collector's anchor argument via `lea edx,[eax+0x30]`, pushed at `0x101f255`, and is not the row
subtrahend. The slot `[esp+0x1c]` is read at `0x101f3b1` and `0x101f6d3`, and no instruction in the
retained span writes it, so its provenance is not pinned by this read. The candidate's `float3` at
`[esi+0x320 / 0x324 / 0x328]` (pass 1) or `[esi+0x324 / 0x328]` (pass 2) and the squared length
(`mulss/addss` pairs over three components) are compared to a squared threshold from `[ebx+0x6d4]`
(`comiss`; `jbe` skips the row).
The body then computes the reciprocal square root with the Quake-style `0x5f375a86` integer-magic
constant plus two Newton iterations (`mulss`/`subss` with constants at `[0x11fd330]`,
`[0x11fd1d4]`, `[0x11fd27c]`), clamps an interaction rate obtained from `[ebx+0x70c]` — if
positive, divided by `[esi+0x35c]`, clamped to `max` min `[ebx+0x710]`/`[ebx+0x714]` — and scales
it by the frame scalar `[esp+0x5c]`.

**Pair strengths and writeback (pinned).** Four weight fields on the record are selected by a
`cmove` cascade keyed on the candidate's `[esi+0x2ec] == 0x10`: `0x6d8/0x6dc`, `0x6e8/0x6ec`,
`0x6f0/0x6f4` and `0x700/0x704`. The blended pair weights (`xmm2`/`xmm3`) scale the radial and
per-component deltas, and the result is written back into the *candidate's* `float3` at
`[esi+0x320..0x328]` — pass 1 forms `basis*strength − delta` terms, pass 2 forms
`delta − strength` terms (`subss xmm4,xmm7`) — followed by a `FUN_00ed8bd6` (`0xf8bd6`) call per
mutated row.

## Callees

| callee | RVA | sites | role |
|---|---|---|---|
| `FUN_00ff9706` | `0x219706` | 2 | candidate-row collector: fills a stack row buffer up to cap `0x200` from tables `0x12595f0` / `0x1259608` |
| `FUN_00deabb1` | `0xabb1` | 3 | record-field provider: returns fields at `[ret+0x30..0x38]`; per-row calls carry the candidate in `ECX`, the pre-loop call carries `this` |
| `FUN_0101aadb` | `0x23aadb` | 1 | called once on `this` between the `[this+0x2e0]` snapshot and its re-read |
| `FUN_010beb70` | `0x2deb70` | 1 | buffer producer feeding the scalar read at `[esp+0x5c]` |
| `FUN_010beb30` | `0x2deb30` | 1 | consumes the accumulated `[this+0x410]` scalar |
| `FUN_00ed8bd6` | `0xf8bd6` | 2 | per-mutation sync after each row's `float3` writeback |
| `__security_check_cookie` | `0x72e4c` | 1 | `/GS` exit |

## Limits

The body holds no string literal and no module `__FILE__` reference, so the *data* semantics — what
the two result tables hold, what the modes 0–4 / 0x00–0x40 select, and what the four pair-weight
fields mean — are a bounded hypothesis. The row capacities, the relation mode dispatch, the squared
threshold comparison, the `0x5f375a86` reciprocal sqrt with two Newton refinements, the rate clamp,
the `cmove` weight cascade, the candidate-side `float3` writeback and the per-row sync call are read
directly from the decoded instructions. The unwritten `[esp+0x1c]` local is the clearest residue:
the body reads it twice as a pointer, and the retained span holds no instruction that stores it.

<!-- procedure-contracts: 0x23f175 -->
