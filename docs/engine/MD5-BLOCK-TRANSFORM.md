# Rolled MD5 block transform: `0x29e52a`

The [coverage ledger](COVERAGE.md) attributes a procedure to a module when one of its instructions
references that module's `__FILE__` string. This page documents a single gap procedure whose bytes
never name a source file, so module binding does not place it; the contract is recovered directly
from the native body. The procedure makes no direct call and references no string: its identity is
entirely arithmetic, and that arithmetic is a named public algorithm.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2b9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x29e52a.txt` (692 lines).

## Contract

#### `0x29e52a` — MD5 compression function, eight-block loop (1,841 bytes)

Inventory name `FUN_0107e52a`; body SHA-256 `6d8e86912fa73da51747a33b5182fe541d3368b9b83831def9f593c2d5f064a7`;
692 decoded instructions over 1,841 bytes; no direct call sites, no printable string operands,
2 conditional jumps (the mid-loop entry `jne` at `0x107ec3c` and the null-count exit `je` at
`0x107e553`), 1 exit (`ret 0xc` at `0x107ec58`); no SSE. Direct callers: eight, inside three
uncontracted bodies — `0x2a273a`/`0x2a276e` in `FUN_010826d4`, `0x2a280c`/`0x2a2830` in
`FUN_010827ad`, and `0x2a2881`/`0x2a28c6`/`0x2a2903`/`0x2a2947` in `FUN_01082859`.

**The named comparison.** The body is the [MD5](https://www.rfc-editor.org/rfc/rfc1321) compression
function, and every load-bearing constant is verifiable byte-for-byte: it rounds with the four
additive-constant quartets `0xd76aa478/0xe8c7b756/0x242070db/0xc1bdceee`, ...,
`0xfffa3942/...`/`0xa4beea44`, ..., `0xf4292244/...`/`0xeb86d391` (64 values; several appear under
their two's-complement `lea` encodings, e.g. `lea edx,[edi-0x28955b88]` is the first, and
`lea edx,[esi-0x561c16fb]` at `0x107e8c0` is a Round-3 constant), each round rotates by 7, 12, 17,
22, then 5, 9, 14, 20, then 4, 11, 16, 23, then 6, 10, 15, 21, and each round's boolean mix is
`F=(b&c)|(~b&d)`, `G=(d&b)|(~d&c)`, `H=b^c^d`, `I=c^(b|~d)` — four exactly-not/and/or
instructions per round in the body's shape. The rotation amounts (`rol edx,7`, `rol esi,0xc`,
`rol edi,0x11`, `rol ebx,0x16`, then `5/9/0xe/0x14`, then `4/0xb/0x10/0x17`, then `6/0xa/0xf/0x15`)
match the standard, and the 64-step block walks the input words in the standard RFC order
(`[base-0x38]` up through `[base+4]` with per-round index-shuffles at `0x107e575`–`0x107ebe?`).

**Loop structure (pinned).** `this` in `ECX` carries four round words `a`,`b`,`c`,`d` from
`[ecx+0x30]` (`edi`), `[ecx+0x34]` (`ebx`), `[ecx+0x38]` (`ebp`), `[ecx+0x3c]` (`esi`). Two stack
slots hold `[esp+0x10..0x1c]` (saved `edi`/`ebx`/`ebp`/`esi` per block) and `[esp+0x30..0x3c]`
(block pointer, block-count, output pointer), and the input-count comes from `[esp+0x34]`.
`[esp+0x30]` advances by `0x40` bytes per block (`add edx,0x40` at `0x107ec27`), tracking the
block index; the state slot is saved/reloaded through `[esp+0x10..0x1c]`; the few-out-of-range
exit at `[esp+0x10..0x1c]` stores the four new hash words when `[esp+0x34]` (block count) reaches
zero, at `0x107ec27`–`0x107ec36`. The count-zero case jumps straight to `0x107ec42` and returns
the unchanged words. Both loops carry the initial `a/b/c/d` inputs as `[esp+0x10..0x1c]` and
write them back there after each pass (`0x107ebf9`–`0x107ec36`).

**Round lattice (pinned).** The body is not a library call and not data; it is the
fully-unrolled 64-round transform: round 1 at `0x107e575`–`0x107e74d`, round 2
`0x107e753`–`0x107e930`, round 3 `0x107e931`–`0x107ea80`, round 4 `0x107ea89`–`0x107ec21`.
Round-1 input words are cycled by the `[base-0x38]`…`[base+0x38]` walk at `[esp+0x30]`, rounds 2/3/4
by the offset grid pinned above (the `[ebp-0x38]` walk at `0x107e7bf`, the `[ebp]`…`[ebp+4]` walk
at `0x107e977`–`0x107eac0`). The `[ebp-0x38]` re-cycling at `0x107e7bf`–`0x107ea92` and the
`[ebp]` re-cycling at `0x107e977`–`0x107eac0` are the exact Round-4 index pattern from the RFC.

**Exit (pinned).** On loop exit the body writes four words and returns: `out[0] = edi`
(`0x107ec46`), `out[0xc] = esi` (`0x107ec49`), `out[8] = ebp` (`0x107ec4d`), `out[4] = ebx`
(`0x107ec51`), where `out` is the pointer in `[esp+0x38]`. Output pointer and input count arrive
on the caller's stack; the body reads no globals and makes no indirect dispatch.

## Limits

The pseudo-instruction at the top label — "the body is the uncompressed MD5 inlined block
function" — comes from the constants, rotations and boolean mixes matching RFC 1321 exactly, not
from a symbol; the algorithm is therefore named by shape, not by provenance. What the callers
`FUN_010826d4`, `FUN_010827ad` and `FUN_01082859` hash-gather this transform for is not in the
bytes read here; all three remain uncontracted, so their input wiring is not pinned. The body
reads no strings and calls no procedure, so module binding never lands it; the citation is
authored on this page — the ledger's topic signal for `0x29e52a`. The
`0xd76aa478…0xeb86d391` constant set is a 32-round grid expected at run time, and MD5
cryptographically predates the contract; the ledger therefore treats this as an observed
algorithm, not a recovered implementation identity.

Regenerate with `python tools/coverage_ledger.py`; verify with `python tools/verify_coverage.py`.
