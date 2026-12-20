> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c11b0`
> Historical page: `MENU-CONFIG-FORMAT-DISPATCHER-V2-0x1c11b0.md`
> Historical page SHA-256: `b3e7c9725a71ffea8cc456ffd57a01f07c7945d0a9ecd9e64655b1ff0ba2a18a`
> Revision ticket: T-610

# MENU config format dispatcher v2 at `0x1c11b0`

43 instructions in a 136-byte body (`FUN_00fa11b0`, RVA `0x1c11b0`, VA `0x00fa11b0`). Three stack arguments: `[ebp+0x14]`, `[ebp+0xc]`, `[ebp+0x10]` (string, string, selector). The body conditionally formats based on whether the first string is null/empty, then calls the shared formatter `0xfa0b30` with a marker. No inbound sites. Four callee sites: `0xdf0844`, `0xfa0b30`, `0xe52e4c`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `0de296ab4920b63f6b4a01e8fbde00f2e13b56cdc37fdaf5a5574df95f1374d1`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c11b0.txt` (43 lines); census `evidence/deep/coverage/scout-T-112-0x1c11b0.json`.

<!-- procedure-contracts: 0x1c11b0 -->

## Contract

**Null/empty check on first string.** `0xfa11c3`–`0xfa11d3` tests `[ebp+0x14]`; if null or first byte zero, jumps to `0xfa11f4`.

**Format with string.** `0xfa11d5`–`0xfa11ef`: pushes `[ebp+0x14]`, `[ebp+0x10]`, `[ebp+0xc]`, global `0x123d940`, global `0xb65cfc4`, local buffer `[ebp-0x40c]`, calls `0xdf0844`. Adds `0x18`. Jumps to `0xfa1210`.

**Format without string.** `0xfa11f4`–`0xfa120d`: pushes `[ebp+0x10]`, `[ebp+0xc]`, global `0x123d940`, global `0xb65cfc8`, local buffer `[ebp-0x40c]`, calls `0xdf0844`. Adds `0x14`.

**Shared formatter with marker.** `0xfa1210`–`0xfa121f`: pushes `[ebp+0xc]`, sets stack marker `0xffff0000` at `[esp]`, loads buffer into `ecx`, calls `0xfa0b30`, pops `ecx`.

**Cleanup and exit.** `0xfa1225` clears `0x129a520 = 0`, then standard cookie-checked epilogue at `0xfa1228`–`0xfa1237`.

## Acceptance

`python tools/research_batch.py --rva 0x1c11b0 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 43 instructions with 0 undecoded bytes. No inbound sites; all callee sites are the census `calls` list.

## What remains unknown

- The globals `0x123d940`, `0xb65cfc4`, `0xb65cfc8`, `0x129a520` are used as format string and state; their writers and full semantics are outside this body.
- The marker `0xffff0000` passed to `0xfa0b30` via stack is not explained by this body.
- `0xdf0844`, `0xfa0b30` are callees outside this page; their contracts are not reproduced.
- The buffer `[ebp-0x40c]` (0x40c bytes) is a large stack frame; exact usage not established.
- The condition on `[ebp+0x14]` (null or empty string) selects between two format globals `0xb65cfc4` vs `0xb65cfc8`; their difference is not established.
- No GPU candidate contributed to any claim here.