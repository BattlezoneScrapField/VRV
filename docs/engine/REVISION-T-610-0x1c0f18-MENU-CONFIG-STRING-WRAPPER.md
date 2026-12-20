> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c0f18`
> Historical page: `MENU-CONFIG-STRING-WRAPPER-0x1c0f18.md`
> Historical page SHA-256: `1217b35374c1096f4674237241446d21ae00286b1c56361127a112b9252ef25b`
> Revision ticket: T-610

# MENU config string wrapper at `0x1c0f18`

22 instructions in a 71-byte body (`FUN_00fa0f18`, RVA `0x1c0f18`, VA `0x00fa0f18`). Three stack arguments: `[ebp+0x10]`, `[ebp+0xc]`, `[ebp+0x8]` (passed as three pushes). The body formats them into a local buffer via `0xdf0844`, then calls `0xfa0508` on the result. No inbound sites. Three callee sites: `0xdf0844`, `0xfa0508`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `6f9f44814e099086557ef23edac53d03328cea0d2090654e367d01a0c94447f4`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c0f18.txt` (22 lines); census `evidence/deep/coverage/scout-T-112-0x1c0f18.json`.

<!-- procedure-contracts: 0x1c0f18 -->

## Contract

**Format three args.** `0xfa0f2b`–`0xfa0f40` pushes `[ebp+0x10]`, `[ebp+0xc]`, global `0xb65d13c`, and a 0x404-byte stack buffer at `[ebp-0x404]`, calls `0xdf0844` (string format). Adds `0x10` to stack.

**Sub-parser.** `0xfa0f48`–`0xfa0f4e` loads the formatted buffer into `ecx`, calls `0xfa0508` (a parser in the same family).

**Exit.** Standard cookie-checked epilogue at `0xfa0f53`–`0xfa0f5e`.

## Acceptance

`python tools/research_batch.py --rva 0x1c0f18 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 22 instructions with 0 undecoded bytes. No inbound sites; the census `calls` list includes `0xdf0844`, `0xfa0508`, `0x72e4c`.

## What remains unknown

- The three arguments at `[ebp+0x8/0xc/0x10]` are not typed; their semantics depend on the caller.
- The global `0xb65d13c` is used as a format string; its content is not restated.
- `0xdf0844`, `0xfa0508` are callees outside this page; their contracts are not reproduced.
- The 0x404-byte stack buffer at `[ebp-0x404]` is large; whether it is fully used is not established.
- An earlier draft noted the shared formatter as a callee but the retained disassembly and census confirm only three calls; the reference is removed here.
- No GPU candidate contributed to any claim here.