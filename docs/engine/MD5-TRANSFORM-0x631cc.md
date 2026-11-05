# MD5 block compression: `0x631cc`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no module-binding string, so attribution does not place it and its evidence is numeric.
It is the **MD5 block compression function**: over one 64-byte message block it loads sixteen
little-endian words, runs all 64 MD5 rounds unrolled --- the four boolean functions `F`/`G`/`H`/`I`
selected by the round index, the full rotate schedule, and every entry of the 64-constant `T` table
--- adds the result back into the four-word state in place, wipes the local word buffer with
`memset`, and checks the stack cookie. It is called only by `FUN_00e43128`, which the bytes identify
as `MD5_Update`: that function keeps a 64-byte buffer and a 64-bit message length in the same
context, `memcpy`s whole blocks into the buffer, and calls this body once per block, while its own
caller `FUN_00e4390d` seeds the state with `0x67452301`/`0xefcdab89`/`0x98badcfe`/`0x10325476`
and formats a 16-byte digest as hex. The wrapper is reached from `FUN_00e3c22d` at `0x5c281`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x631cc.txt` (695 lines),
census record at `evidence/deep/coverage/scout-t69-0x631cc.json`.
Regenerate both with `python evidence/deep/coverage/scout-t69-capture.py`.

<!-- procedure-contracts: 0x631cc -->

## Contract

#### `0x631cc` --- MD5 block compression (1,801 bytes)

Inventory name `FUN_00e431cc`; body SHA-256
`0a31be9cf7dd10f25c1cb61f6c72598d4b6c8ef7aefc91dd01648a47e9ae6dcb`; 695 decoded instructions over
1,801 bytes (every byte decodes --- no undecoded remainder); one direct `call` (to
`__security_check_cookie`) and one indirect call (the `memset` import); 1 conditional jump, no
direct or indirect jump, and a single bare `ret`. Zero string operands and three `.text`/`.rdata`
immediates: nothing in the body is human-readable, which is why attribution never placed it.

**Calling convention (pinned).** Fastcall, no stack arguments: `ECX` is the four-word state
(`0x631dd` saves it; `A`/`B`/`C`/`D` are loaded at `0x631e7`--`0x631ef` from `[ctx]`, `[ctx+4]`,
`[ctx+8]`, `[ctx+0xc]`), and `EDX` is the 64-byte message block (`add edx, 2` at `0x631df` adjusts
the pointer, and the gather loop addresses `[edx]`, `[edx+1]`, `[edx-5]`, `[edx-6]` around a
`lea edx, [edx+4]`). The frame is `sub esp, 0x5c` with a cookie from `[0x123c034]` (`0x631d2`).

**Block load (pinned).** `push 0x10` (`0x631f2`) and `lea esi, [ebp-0x44]` (`0x631f7`) set up a
16-word local buffer; the loop at `0x63201`--`0x6322a` gathers four bytes with `movzx`/`shl 8`/`or`
into one dword (first byte lowest --- little-endian) and walks the block by 4, counting down `edi`
with `sub edi, 1; jne` (`0x63227`--`0x6322a`). The state pointer is reloaded to `EDI` at `0x6322c`.

**Rounds (pinned).** `0x6322f`--`0x6388e` is the unrolled 64-round cascade: at each round the body
recomputes the round function from the four working words, adds a message word from the local buffer
(`[ebp-0x44]`, `[ebp-0x40]`, ... descending), adds one `T` constant, rotates, and adds the previous
working word back. `F = (b & c) | (~b & d)` is the `not`/`and`/`or` shape (`not` 46, `and` 64,
`or` 51); the first `xor` appears at `0x635d0`, exactly where round 17 switches to
`G = (b & d) | (c & ~d)`; `xor` totals 47 and `not` recurs in the `H`/`I` groups. The rotate
schedule is split between `rol` and `ror` by the compiler --- `rol` amounts
`4,5,6,7,9,10,11,12,14,15,16` plus `ror` amounts `9,10,11,12,15` together cover exactly the MD5
schedule `{7,12,17,22, 5,9,14,20, 4,11,16,23, 6,10,15,21}`.

**T table (pinned).** All **64** constants `T[i] = floor(2^32 · |sin(i+1)|)` are present as
operands, in round order (`i = 0..63`, with only local scheduling reorderings at 16/17, 43/44 and
58--63). Fifty-six appear as `xor`/`add` immediates (`add edx, 0xd76aa478` at `0x6323d`); the last
eight are compiled as negative `lea` displacements (`lea eax, [ebx - 0x14792c6f]` at `0x63896`,
which is `+ 0xeb86d391`). Both forms are read by `scout-t69-capture.py`, which reports
`t_constants_present: 64` and `rotate_schedule_matches_md5: true`.

**State update and wiper (pinned).** `0x63891`--`0x638b4` adds the four working words back into the
state in place (`mov [edi], eax`; `add [edi+8], ecx`; `add eax, [edi+4]`; `add [edi+0xc], edx`;
`mov [edi+4], eax`). Then `push 0x40` / `push 0` / `push lea [ebp-0x44]` / `call dword ptr
[0x11335dc]` at `0x638b2`--`0x638bd` is `memset(word_buffer, 0, 64)` --- the standard mitigation that
zeroes the block copy after use. The cookie is re-checked (`xor ecx, ebp` at `0x638c9`,
`call 0xe52e4c` = `__security_check_cookie` at `0x638ce`) and the body returns with a bare `ret`
(two register arguments, no stack cleanup).

**What the bytes do not settle.** The owning class or module is not named by any literal in this
body; the call chain `FUN_00e3c22d` -> `FUN_00e4390d` -> `FUN_00e43128` -> here is read from the
call graph and from the constants each level touches, not from a symbol. Whether `FUN_00e4390d`
hashes a file, a network payload or an object is not decided by this body. `0x11335dc` is named
`memset` from the `(ptr, 0, 0x40)` argument shape and the neighbouring documented IAT slots
(`0x11335ec`, `0x11335f0` are the memory primitives used by the mesh readers), not from an import
directory dump. The wrapper's callers are established for `0x6390d` only up to `FUN_00e3c22d`.

## Bound addresses

| VA | role |
|---|---|
| `0x631cc` | entry (`ECX` = state, `EDX` = 64-byte block) |
| `0x631d2` | cookie load `[0x123c034]`, checked at `0x638ce` |
| `0x631dd`--`0x631ef` | state pointer saved; `A`/`B`/`C`/`D` loaded from `[ctx]`+0,4,8,0xc |
| `0x631f2` / `0x631f7` | 16-word buffer (`[ebp-0x44]`) |
| `0x63201`--`0x6322a` | little-endian 4-byte gather loop, 16 iterations |
| `0x6322f`--`0x6388e` | unrolled 64-round cascade (message word + `T` + rotate) |
| `0x635d0` | first `xor`: round 17 switches `F` -> `G` |
| `0x63891`--`0x638b4` | state add-back into `[edi]`, `[edi+4]`, `[edi+8]`, `[edi+0xc]` |
| `0x638bd` | `memset(word_buffer, 0, 0x40)` via `[0x11335dc]` |
| `0x638ce` | `__security_check_cookie` (`0xe52e4c`) |
| `0x638d4` | `ret` (two register arguments) |

## Direct call edges

| site | target | role |
|---|---|---|
| `0x638bd` | `[0x11335dc]` | `memset(word_buffer, 0, 64)` (import thunk) |
| `0x638ce` | `0xe52e4c` | `__security_check_cookie` |

Callers: `0x63180` and `0x63194`, both inside `FUN_00e43128` (`MD5_Update`), which keeps the
message length bit-count in `[ctx+0x10]`/`[ctx+0x14]`, the 64-byte buffer at `[ctx+0x18]`,
`memcpy`s into it through `[0x11335f8]`, and calls this body once per full block.

## Constants

| value | role |
|---|---|
| `T[0..63]` | MD5 sine table, all 64 present in round order |
| `0xd76aa478`, `0xe8c7b756`, `0x242070db`, `0xc1bdceee` | `T[0..3]`, first round |
| `0xeb86d391` | `T[63]`, last round (`lea eax, [ebx - 0x14792c6f]` at `0x63896`) |
| rotate schedule | `{7,12,17,22}`, `{5,9,14,20}`, `{4,11,16,23}`, `{6,10,15,21}` via `rol`/`ror` |
| `0x123c034` | stack cookie (`.data+0x34`) |
| `0x11335dc` | `memset` IAT slot |

## Regenerate

```
python evidence/deep/coverage/scout-t69-capture.py
python tools/coverage_ledger.py
```
