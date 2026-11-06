# AIP builder selection at `0x28d012`

130 instructions in a 447-byte body (`FUN_0106d012`, RVA `0x28d012`, VA `0x0106d012`).
Two register arguments: `ecx` the team slot, `edx` the AIP object (`mov edi, edx`). The
`__security_check_cookie` epilogue at `0x106d193` shows a stack-protected frame. The
census records one caller, `FUN_0106d474` (`0x28d4bd`), and seven callees: `0xf62aed`,
`0xf2ceaa`, `0xf10ee4`, `0xf2e76b`, the channel logger `0x28d54a` twice, and the cookie
check.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x28d012.txt` (130
lines); census `evidence/deep/coverage/scout-t110-0x28d012.json`.

<!-- procedure-contracts: 0x28d012 -->

## Contract

**Null guard and team lookup.** `test edi, edi` / `jne 0x106d03e` at `0x106d032` returns
`0xffffffff` when the AIP object is null. `cmp esi, 0xf` / `ja 0x106d04c` bounds the team
slot against the 16-entry table `0x126d940` (`mov ebx, dword ptr [esi*4 + 0x126d940]`);
a null entry jumps straight to the fallback at `0x106d095`.

**Direct team-list walk.** `0x106d052`–`0x106d08d` loops `esi = 1..9`, calling
`0xf62aed(team_object, i)`. A candidate is kept only when `[eax + 0x20]` equals
`0x46414354` or `0x52435943` (`0x106d069`/`0x106d072`) and `0xf2ceaa(candidate, edi)`
returns true (`jne 0x106d19a`), whereupon the loop index is returned in `eax`.

**Prerequisite walk.** `0x106d09c`–`0x106d145` iterates the `[edi+0x177c]` records at
`[edi+0x1780]`, expanding each through `0xf10ee4` into a pointer array, filtering the same
two class tags, and running a nested 10×10 scan of `0xf2e76b(candidate, i, j)` against
`edi` (`cmp eax, edi` / `je 0x106d19e`). A hit at `0x106d19e` formats one of two lines and
returns `[ecx + 0x16d0]`: `0x11c8940` = `Will build %s with factory in team slot %d...`
when the tag is `0x52435943`, `0x11c8970` = `Will build %s with recycler in team slot
%d...` when it is `0x46414354` (chosen by `cmove` at `0x106d1c0`), with the team name from
`[edi+0x28]`.

**Fallback.** When nothing is found, `0x106d176` logs `0x11c89a0` = `No builder found in
team list or prerequisites for %s; defaulting to recycler...` with the team name and
returns 1 (`xor eax, eax` / `inc eax` at `0x106d185`).

## Acceptance

`python tools/research_batch.py --rva 0x28d012 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
130 instructions with 0 undecoded bytes. All four non-hub call sites and both hub sites
carry their sites in the census `calls` list; the inbound site `0x28d4bd` is the census
`callers` entry.

## What remains unknown

- Four distinct return values are produced — `-1`, a 1..9 slot index, the fallback
  constant 1, and the builder field at `[+0x16d0]` — and no caller in this batch shows how
  the caller tells them apart. The return protocol is recorded literally, not interpreted.
- The two class tags are quoted as dwords only; that they read `CYCR`/`TCAT` as text
  depends on the byte-order convention, and no page in this batch resolves them by RTTI.
- `0xf2ceaa` and `0xf2e76b` are identified by call site only; their predicates are outside
  this batch.
- The 10×10 nested limit in the prerequisite walk is read from `cmp eax, 0xa` /
  `cmp edx, 0xa`; whether it is a per-team cap is not established.
- No GPU candidate contributed to any claim here.
