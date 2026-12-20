> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c14fc`
> Historical page: `MENU-CONFIG-SIMPLE-WRAPPER-0x1c14fc.md`
> Historical page SHA-256: `479bf7e6b779354c11b255fde862c048386ac4ad8dd76b0485cd92ec9e926a7e`
> Revision ticket: T-610

# MENU config simple wrapper at `0x1c14fc`

25 instructions in a 77-byte body (`FUN_00fa14fc`, RVA `0x1c14fc`, VA `0x00fa14fc`). Two stack arguments: `[ebp+0xc]`, `[ebp+0x10]`. The body calls `0xdee692` (a string helper) with two globals, clears a marker, and calls the shared formatter `0xfa0b30`. No inbound sites. Three callee sites: `0xdee692`, `0xfa0b30`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `393dcb62ce2464457a03d54323075ca2543cdaf30cc05903d0b298efcf6b4316`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c14fc.txt` (25 lines); census `evidence/deep/coverage/scout-T-112-0x1c14fc.json`.

<!-- procedure-contracts: 0x1c14fc -->

## Contract

**String helper.** `0xfa150f`–`0xfa1524` pushes `[ebp+0xc]`, `[ebp+0x10]`, global `0xb65d11c`, local buffer `[ebp-0x104]`, calls `0xdee692`. Adds `0xc`.

**Clear marker.** `0xfa152c`–`0xfa1537`: sets `eax = esp`, `and dword ptr [eax], 0` (clears stack marker to 0).

**Shared formatter.** `0xfa1537`–`0xfa153c`: loads buffer into `ecx`, calls `0xfa0b30`, pops `ecx`.

**Exit.** Standard cookie-checked epilogue at `0xfa153d`–`0xfa1548`.

## Acceptance

`python tools/research_batch.py --rva 0x1c14fc --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 25 instructions with 0 undecoded bytes. No inbound sites; all callee sites are the census `calls` list.

## What remains unknown

- The globals `0xb65d11c` and the helper `0xdee692` are outside this page; their semantics are not reproduced.
- The marker cleared to 0 before `0xfa0b30` contrasts with other wrappers that set specific non-zero markers; the significance is not established.
- `0xdee692`, `0xfa0b30` are callees outside this page; their contracts are not reproduced.
- The buffer `[ebp-0x104]` (0x104 bytes) is smaller than other wrappers in this family; whether it is sufficient is not established.
- No GPU candidate contributed to any claim here.