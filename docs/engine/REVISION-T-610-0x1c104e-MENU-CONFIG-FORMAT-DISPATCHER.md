> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c104e`
> Historical page: `MENU-CONFIG-FORMAT-DISPATCHER-0x1c104e.md`
> Historical page SHA-256: `353f0a2c7227c37d18ec9a6bf7d91166d055ce8e5b88ad3d4c3abb9175da73a7`
> Revision ticket: T-610

# MENU config format dispatcher at `0x1c104e`

57 instructions in a 171-byte body (`FUN_00fa104e`, RVA `0x1c104e`, VA `0x00fa104e`). Four stack arguments: `[ebp+0x18]`, `[ebp+0x1c]`, `[ebp+0x10]`, `[ebp+0xc]` (selector, sub-selector, string1, string2). The body tests the selector against a hash, then calls either `0xfa18b3` or builds a formatted string with two different markers and calls the shared formatter `0xfa0b30`. No inbound sites. Six callee sites (deduped): `0x1133908` (hash), `0xfa18b3`, `0xdf0844`, `0xfa0b30`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `4d9c4def07294d2a5e6a0ac5561bf022d2894a7d2f8ec065d6a3680686e0e6b6`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c104e.txt` (57 lines); census `evidence/deep/coverage/scout-T-112-0x1c104e.json`.

<!-- procedure-contracts: 0x1c104e -->

## Contract

**Hash dispatch.** `0xfa1070`–`0xfa1084` pushes global `0x129a520` and `[ebp+0xc]`, calls `[0x1133908]` (string hash/compare). If non-zero (match), jumps to `0xfa10ea` (skip).

**Match path.** `0xfa1088`–`0xfa108e`: pushes `[ebp+0x10]`, `ecx=0x16097b0`, calls `0xfa18b3` (sub-parser). Sets byte `0x129a11f = 1`.

**Mismatch path — two formats.** `0xfa109a`–`0xfa10de` tests `[ebp+0x1c]` (sub-selector):
- If zero: `0xfa10a4`–`0xfa10bd` pushes `[ebp+0xc]`, `[ebp+0x10]`, global `0xb65d130`, local buffer `[ebp-0x40c]`, calls `0xdf0844`. Sets stack marker `0xff0080ff` at `[esp]`.
- If non-zero: `0xfa10bf`–`0xfa10de` pushes `[ebp-0x410]`, `[ebp+0x1c]`, `[ebp+0x10]`, global `0xb65d134`, local buffer `[ebp-0x40c]`, calls `0xdf0844`. Sets stack marker `0xffff` at `[esp]`.

**Shared formatter.** `0xfa10de`–`0xfa10e9`: loads buffer into `ecx`, calls `0xfa0b30`, pops `ecx`.

**Skip path.** `0xfa10ea`–`0xfa10f7`: standard cookie-checked epilogue.

## Acceptance

`python tools/research_batch.py --rva 0x1c104e --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 57 instructions with 0 undecoded bytes. No inbound sites; all callee sites are the census `calls` list.

## What remains unknown

- The hash function at `[0x1133908]` compares `0x129a520` against `[ebp+0xc]`; the original strings are not recovered.
- The marker values `0xff0080ff` and `0xffff` are written to `[esp]` before `0xfa0b30`; their semantics are not established.
- The globals `0x129a520`, `0x129a11f`, `0x16097b0`, `0xb65d130`, `0xb65d134` are read/written; their full semantics are outside this body.
- `0xfa18b3`, `0xdf0844`, `0xfa0b30` are callees outside this page; their contracts are not reproduced.
- The buffer `[ebp-0x40c]` (0x40c bytes) and `[ebp-0x410]` are large stack frames; exact usage not established.
- No GPU candidate contributed to any claim here.