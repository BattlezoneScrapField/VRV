# AIP matching-force assignment at `0x2901c2`

290 instructions in an 812-byte body (`FUN_010701c2`, RVA `0x2901c2`, VA `0x010701c2`).
Register arguments `ecx` (the team slot, `mov ebx, ecx` at `0x10701d1`) and `edx` (an
out-structure, `mov edi, edx`), plus stack arguments `[ebp+8]` and `[ebp+0x10]` (a byte
flag stored at `[ebp-0x70]`). SEH frame (`__EH_prolog3_GS` at `0x10701c9`) and a cookie
exit. The census records one caller, `FUN_01066349` (`0x286393`), and fifteen callees,
among them `0xdeae9c`, `0x106ccf0` twice, `0x106fcb9` twice, `0xdeadf8` twice,
`0x106bb9a` twice, `0xdeb26e`, the channel logger `0x28d54a` three times and `0xe539d3`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x2901c2.txt` (290
lines); census `evidence/deep/coverage/scout-t110-0x2901c2.json`.

<!-- procedure-contracts: 0x2901c2 -->

## Contract

**Out-structure clear and empty check.** `0x10701e3`–`0x10701e6` zeros eight dwords of
the caller's structure (`push 8` / `rep stosd`), so the caller can rely on a defined
all-zero result. The team's 12-byte descriptor (`imul esi, ebx, 0xc`, then
`[esi + 0x65ff1f0]` / `[esi + 0x65ff1f4]`) is compared at `0x10701f4`; equal begin and end
return 0 immediately.

**Local state.** `0x1070203`–`0x107021e` zeroes three dwords at `[ebp-0x1c]` and calls
`0xdeae9c` on that block with size 8, then loads the object's class record
(`mov edi, [ebp-0x6c]`; `mov edi, dword ptr [edi+0x478]` into `[ebp-0x60]`) and its
current element id `[edi+0x61c]` into `[ebp-0x50]`.

**Record search.** `0x1070258`–`0x107026e` scans the vector for an element whose first
dword equals that id; otherwise the diagnostic path at `0x1070270` logs `0x11c8b5c` =
`\n!!!!!!!!!!!!!!!! WARNING: Missing matching-force list for %s`.

**Per-element unit selection.** Two mirrored arms (`0x1070298`, `0x1070326`) walk the
elements; each copies nine dwords (`push 9` / `rep movsd`) from `elem+0x44` into a stack
record, iterates its entries, and calls `0x106ccf0(team, entry, &[ebp-0x1c], flag)`
(`0x1070301`, `0x1070383`). A non-zero result is appended to the out-structure
(`mov dword ptr [edi], eax` through `0x10703a1`, then `0xdeadf8` and `0x106bb9a` with
`0x1c`), while a zero result calls `0x106fcb9` to release the collected handles and sets
the "done" byte at `[ebp-0x41]`.

**Termination and diagnostics.** Exhausting an element's entries without a selection logs
`0x11c8b2c` = `Not enough units for matching-force for %s...\n` (`0x1070411`) or
`0x11c8bd0` = `No matching-force for %s...` (`0x10704a3`); the fallback arm logs
`0x11c8b9c` = `No matching-force for %s, using one for %s instead` (`0x10704de`). A vector
allocated at `[ebp-0x1c]` is freed through `0xdeb26e` (`0x10704c4`) before the SEH teardown
`0xe539d3` at `0x10704cd`.

## Acceptance

`python tools/research_batch.py --rva 0x2901c2 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
290 instructions with 0 undecoded bytes. All fifteen call sites carry their addresses in
the census `calls` list; the inbound site `0x286393` is the census `callers` entry.

## What remains unknown

- The return contract is genuinely ambiguous in these bytes: `esi` is 1 only on one loop
  path (`0x107039a`–`0x10703d2`) and 0 elsewhere, and the "done" byte is separate state.
  The page records the literal values and does **not** claim "success" for either.
- `[ebp+8]` is zeroed then forwarded unchanged to `0x106ccf0`; its meaning (preview versus
  commit, or an allow-substitute switch) is not decided here.
- The nine-dword copy from `elem+0x44` is measured (the 0x24 stride follows it); the
  record's fields are not named.
- `0x106bb9a`'s `0x1c` argument is passed as a size or type tag; this page keeps the
  literal.
- No GPU candidate contributed to any claim here.
