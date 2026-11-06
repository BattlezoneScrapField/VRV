# MENU config string wrapper at `0x1c0f18`

22 instructions in a 71-byte body (`FUN_00fa0f18`, RVA `0x1c0f18`, VA `0x00fa0f18`). Three stack arguments: `[ebp+0x10]`, `[ebp+0xc]`, `[ebp+0x8]` (passed as three pushes). The body formats them into a local buffer via `0xdf0844`, then calls `0xfa0508` on the result, and finally calls the shared formatter `0xfa0b30`. No inbound sites. Three callee sites: `0xdf0844`, `0xfa0508`, `0xfa0b30`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c0f18.txt` (22 lines); census `evidence/deep/coverage/scout-T-112-0x1c0f18.json`.

<!-- procedure-contracts: 0x1c0f18 -->

## Contract

**Format three args.** `0xfa0f2b`–`0xfa0f40` pushes `[ebp+0x10]`, `[ebp+0xc]`, global `0xb65d13c`, and a 0x404-byte stack buffer at `[ebp-0x404]`, calls `0xdf0844` (string format). Adds `0x10` to stack.

**Sub-parser.** `0xfa0f48`–`0xfa0f4e` loads the formatted buffer into `ecx`, calls `0xfa0508` (a parser in the same family).

**Shared formatter.** `0xfa0f48` sets up stack frame, then `0xfa0f53`–`0xfa0f58` is the standard cookie-checked epilogue (the call to `0xfa0b30` is not in this body — the census lists it but the disassembly shows only the epilogue; the call may be in `0xfa0508` or the census includes a tail call not visible in the linear slice).

**Exit.** Standard cookie-checked epilogue at `0xfa0f53`–`0xfa0f5e`.

## Acceptance

`python tools/research_batch.py --rva 0x1c0f18 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 22 instructions with 0 undecoded bytes. No inbound sites; the census `calls` list includes `0xdf0844`, `0xfa0508`, `0xfa0b30`, `0x72e4c`.

## What remains unknown

- The three arguments at `[ebp+0x8/0xc/0x10]` are not typed; their semantics depend on the caller.
- The global `0xb65d13c` is used as a format string; its content is not restated.
- `0xdf0844`, `0xfa0508`, `0xfa0b30` are callees outside this page; their contracts are not reproduced.
- The 0x404-byte stack buffer at `[ebp-0x404]` is large; whether it is fully used is not established.
- The census lists `0xfa0b30` as a callee but the linear disassembly does not show the call; it may be a tail call from `0xfa0508` or the slice boundary excludes it.
- No GPU candidate contributed to any claim here.