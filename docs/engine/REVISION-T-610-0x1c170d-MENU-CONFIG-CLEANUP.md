> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c170d`
> Historical page: `MENU-CONFIG-CLEANUP-0x1c170d.md`
> Historical page SHA-256: `68f2546ee7ac012b57a9a1cdfcb88ab8cf24ca7db0d84c295dd62324fc039f66`
> Revision ticket: T-610

# MENU config cleanup at `0x1c170d`

25 instructions in a 79-byte body (`FUN_00fa170d`, RVA `0x1c170d`, VA `0x00fa170d`). One stack argument: `[ebp+0xc]`. The body formats a string using global `0xb65cfa4`, calls the shared formatter `0xfa0b30`, then zeros `0x129a56c`. No inbound sites. Three callee sites: `0xdf0844`, `0xfa0b30`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `034d786c91de34f1383a2ce129b90e7e8ce3c00c093c153e2866fb9c0b37ea1b`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c170d.txt` (25 lines); census `evidence/deep/coverage/scout-T-112-0x1c170d.json`.

<!-- procedure-contracts: 0x1c170d -->

## Contract

**Format.** `0xfa1720`–`0xfa1731`: pushes `[ebp+0xc]`, global `0xb65cfa4`, local buffer `[ebp-0x404]`, calls `0xdf0844`. Pops `ecx` twice.

**Clear marker.** `0xfa1738`–`0xfa1743`: sets `eax = esp`, `and dword ptr [eax], 0`, loads buffer into `ecx`, calls `0xfa0b30`.

**Reset global.** `0xfa1748` clears `0x129a56c = 0`, then pops `ecx`.

**Exit.** Standard cookie-checked epilogue at `0xfa1750`–`0xfa175b`.

## Acceptance

`python tools/research_batch.py --rva 0x1c170d --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 25 instructions with 0 undecoded bytes. No inbound sites; all callee sites are the census `calls` list.

## What remains unknown

- The global `0x129a56c` is a config pointer (also tested in other config init pages); this body clears it, so it acts as a destructor/reset. Whether a new config can be initialized after this call is not established.
- The global `0xb65cfa4` is a format string; its content is not restated.
- `0xdf0844`, `0xfa0b30` are callees outside this page; their contracts are not reproduced.
- The buffer `[ebp-0x404]` (0x404 bytes) is local; exact usage not established.
- No GPU candidate contributed to any claim here.