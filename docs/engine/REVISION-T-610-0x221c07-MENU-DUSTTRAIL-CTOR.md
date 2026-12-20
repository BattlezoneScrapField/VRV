> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x221c07`
> Historical page: `MENU-DUSTTRAIL-CTOR-0x221c07.md`
> Historical page SHA-256: `5716f90f7dc4ace05d3041fe2f0fb7bd0588d6833ccc8831200fa79a16cfb8fd`
> Revision ticket: T-610

# MENU dusttrail effect constructor at `0x221c07`

16 instructions in a 64-byte body (`FUN_01001c07`, RVA `0x221c07`, VA `0x01001c07`). Thiscall constructor: `ecx` = the object (`esi`), `[ebp+8]` and `[ebp+0xc]` are forwarded to the base; `ret 8` at `0x221c44` pops them. Two inbound sites, both in `FUN_00f1d950`: `0x13dbb0` and `0x13dc83`. Four callee sites: the prologue `0xe539f5`, the base constructor `0x1001b68`, the key hash `0x100aa34`, and the epilogue `0xe539be`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `8e403be13601f31d7f3379949d15ec3d8b0beec48bbc73aea585aae052f28535`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x221c07.txt` (16 lines); census `evidence/deep/coverage/scout-t111-0x221c07.json`.

<!-- procedure-contracts: 0x221c07 -->

## Contract

**Base first.** `0x221c13` keeps `ecx` in `esi`, then `0x221c18`–`0x221c1e` pushes `[ebp+0xc]`, pushes `[ebp+8]` and calls `0x1001b68`, so the base constructor runs with the same object and both arguments before the derived fields exist.

**Vtable.** `0x221c27` loads `ecx = 0x11be73c`, reads `dusttrail` there, and `0x221c2c` stores the vtable pointer `0x11be7d0` at `[esi]`. This body installs no float field: unlike its sibling constructor it writes nothing at `[esi+0x168]`, so the object arrives at `[+0x168]` with whatever the base constructor left there.

**Key hash.** `0x221c32` calls `0x100aa34` with `ecx = 0x11be73c` (the `dusttrail` literal) and stores the 32-bit result at `[esi+0x174]`. The field is a name hash, computed by the same FNV-1a-style fold the sibling uses.

**Return.** `0x221c3d` copies `esi` into `eax`, runs the epilogue and returns `this` with `ret 8`.

## Acceptance

`python tools/research_batch.py --rva 0x221c07 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 16 instructions with 0 undecoded bytes. The two inbound sites are the census `callers` list and the four callee sites are the census `calls` list.

## What remains unknown

- `0x1001b68` is not an inventory procedure start; "base constructor" is inferred from argument forwarding plus the vtable store that follows.
- `0x11be7d0` is a vtable pointer but its slots are not walked, so no virtual method of this class is identified.
- The absence of a `[+0x168]` store is a statement about this body only: whether the field is meaningful for this class and left uninitialised is not established, and that would be a defect only if a reader exists.
- `0x11be73c` decodes as `dusttrail`; the effect's runtime behaviour is not claimed.
- The caller `FUN_00f1d950` builds both effects at four sites; the condition that selects this constructor at `0x13dbb0`/`0x13dc83` is outside this body.
- No GPU candidate contributed to any claim here.