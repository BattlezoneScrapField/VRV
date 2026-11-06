# AIP matching-force table rebuild at `0x28fcd8`

359 instructions in a 1061-byte body (`FUN_0106fcd8`, RVA `0x28fcd8`, VA `0x0106fcd8`).
Two register arguments (`ecx` saved at `[ebp-0x7c]`, `edx` at `[ebp-0x68]`), an SEH frame
(`__EH_prolog3_GS` at `0x106fce2`) and a `__security_check_cookie` exit. The census
records one caller, `FUN_0106d836` (`0x28e046`), and twenty callees, among them
`0xdec1e0`, `0x110dd81`, `0xf4ace9`, `memset` (`0xe5458d`), `0xe26592`, `0xe26af4`,
`0xe2681a`, `0xe26938`, the channel logger `0x28d54a` five times, and `0x10700fd`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x28fcd8.txt` (359
lines); census `evidence/deep/coverage/scout-t110-0x28fcd8.json`.

<!-- procedure-contracts: 0x28fcd8 -->

## Contract

**Table address and record geometry.** `imul eax, ebx, 0xc` at `0x106fcef` followed by
`[eax + 0x65ff1f0]` / `[eax + 0x65ff1f4]` gives each team a 12-byte
`(begin, end, capacity)` descriptor; `mov dword ptr [ebp - 0x5c], 0x50` at `0x106fcf2`
fixes the element stride at 0x50 bytes, and `0x106fd16` divides `end - begin` by that
stride.

**Collapse pass.** `0x106fd1d`–`0x106fd51` walks the vector copying `[elem+0x44]` to
`[elem+0x48]` element by element; `0x106fd5a`–`0x106fd69` then calls the element
destructor `0xe26592` on each `elem+0x44` until `esi` reaches `edi`, and
`mov dword ptr [edi + 0x65ff1f4], esi` at `0x106fd7c` rewinds the vector's end pointer.
The rebuild therefore starts by destroying and truncating the previous table.

**Key read per target index.** `0x106fd94`–`0x106fdc5` loops the index in `[ebp-0x58]`
from 1 to 0x63 (the `cmp eax, 0x63` / `jle` at `0x106ffcc`), formats `targetType%d`
(`0x11c5e90`) with `0xdec1e0`, hashes it with `0x110dd81`, and reads it through
`0xf4ace9` with seed `0xbcb20c53` (`0x106fdc4`).

**Element construction.** For a present key the body takes `[value+0x61c]` as the element
id (`0x106fde0`), searches the live vector for that id (`0x106fe0f`), and appends a new
0x50-byte element when absent: a 0x40-byte `memset` (`0x106fe46`) plus `0xe26af4`
(`0x106fe81`) or `0xe2681a` (`0x106fea2`), then stores the id at `[esi]`, copies the
0x40-byte string from `[value+0x28]` through the indirect `[0x1133958]` (`0x106fee5`),
and prepends a 0x24-byte sub-record via the `rep movsd` path at `0x106ff0f` or `0xe26938`
at `0x106ff2e`.

**Attack slots.** `0x106ff43`–`0x106ffa6` loops eight times building `attackType%d_%d`
(`0x11c8ad4`), hashing and reading each, and storing found pointers at
`[esi + 4*count + 4]` while incrementing `[esi]` (`0x106ff9e`). When that count stays
zero, `0x106ffba` calls `0x10700fd` with `0x11c8aa8` = `Matching force target %d has no
attackers`.

**Dump.** After the index loop `0x106ffdc` logs `0x11c8af4` = `\nMatches for team %d`,
then per element `0x11c8ae4` = `\nTarget %s - `, per response `0x11c8b1c` = `Response%d:
`, and finally `0x11c8b0c` = `\nEnd Matches...`, with the `0xe539d3` frame teardown before
the return.

## Acceptance

`python tools/research_batch.py --rva 0x28fcd8 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
359 instructions with 0 undecoded bytes. All twenty call sites carry their addresses in
the census `calls` list; the inbound site `0x28e046` is the census `callers` entry.

## What remains unknown

- The two entry arguments are recorded positionally (`ecx`, `edx`); that the first is the
  team slot follows from `imul … 0xc` against the same 12-byte descriptor stride
  `0x28d012` uses, not from a type check.
- `[value+0x61c]` is read as the element identity because it is the value compared during
  the duplicate search; no consumer of the field is in this batch.
- The `%s` in `0x11c8ae4` is fed from `elem+4`, a 0x40-byte copied string, so it is the
  target name; the `Response%d` numbering is read from the counter and is not proved to be
  1-based.
- The 0x24-byte sub-record copied before the attack slots is unread here; the stride is
  measured (it appears again at `0x106ff33`), the content is not.
- No GPU candidate contributed to any claim here.
