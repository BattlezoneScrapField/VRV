> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1bf1e2`
> Historical page: `MENU-LOCALIZATION-FORMAT-DISPATCH-0x1bf1e2.md`
> Historical page SHA-256: `b0380493a6a4dcfc0ed7ccbec7d761caab12238c80f9a55577fe52ee08904721`
> Revision ticket: T-610

# MENU localization format dispatch at `0x1bf1e2`

111 instructions in a 342-byte body (`FUN_00f9f1e2`, RVA `0x1bf1e2`, VA `0x00f9f1e2`). One register argument: `ecx` (object pointer); one stack argument at `[ebp+8]`. The body caches a global version check, then either calls a subordinate parser `0xf9f0c9` or performs a full localization string format using multiple string helpers. Five inbound sites: `0xea364`, `0xea926`, `0x12b3c8`, `0x14ce2e`, `0x1bbffd`. Seven callee sites (deduped): `0xf9f0c9`, `0xe03dfb`, `0x10f8707`, `0xfcba04`, `0x1118053`, `0xfb6d91`, `0xdeda9c`, and the cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `dcc927bf0a6135fa1aa8622e80946e827b310efc03610d3356b893c4d3f6bd95`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1bf1e2.txt` (111 lines); census `evidence/deep/coverage/scout-T-112-0x1bf1e2.json`.

<!-- procedure-contracts: 0x1bf1e2 -->

## Contract

**Version fast path.** `0xf9f1ff`–`0xf9f21a` calls `[0x113318c]` (a global getter), compares the result with `0x129aa2c`; on match it pushes `[ebp+8]`, calls `0xf9f0c9`, and jumps to exit. This is a cache-hit bypass.

**String buffer setup.** `0xf9f227`–`0xf9f272` zeroes a local stack buffer at `[esp+0x40]` (0x24 bytes), tests byte `0x129a0e7`, conditionally reads `0x129b085`, and on non-zero builds a formatted string: calls `[0x113398c]` (string ctor), `[0x113399c]` (string append), then `[0x11339a0]` (formatted write with literal `0x11ada7c` and length `0x80`) into `[esp+0x20]`.

**Conditional localization.** `0xf9f280`–`0xf9f2a8` tests the byte from `0x129b085`; if set, it copies `esi` to `edi`, then `0xf9f28d`–`0xf9f2a5` pushes `esi`, a local buffer `[esp+0x44]`, literal `0x11912e4`, and another buffer `[esp+0xc8]`, calling `0xe03dfb` (a localization lookup). The result goes into `edi` at `[esp+0xc0]`.

**String length / path build.** `0xf9f2af`–`0xf9f2c5` computes `strlen` of `0x129aa00` manually (loop at `0xf9f2b9`–`0xf9f2c3`), then pushes `[ebp+8]`, `0`, the length, and the string, calling `0x10f8707` (path builder). If `0x129aa00` was zero, it calls `0xfcba04` instead.

**Logging / notification.** `0xf9f2e0`–`0xf9f2eb` pushes `edi` and literal `0x1190f04`, calls `0x1118053` (notification), then calls `0xfb6d91`.

**Result formatting.** `0xf9f2f2`–`0xf9f320` tests `eax` from `0xfb6d91`; on zero jumps to exit. Tests byte `0x129a0e7`; if non-zero, pushes `esi`, `[esp+0x44]`, literal `0x11ada80`, and the result from `0xfb6d91`, calling `0xdeda9c` (string format). Otherwise pushes literal `0x11872a4` and the result, calling `0xdeda9c`.

**Exit.** Standard cookie-checked epilogue at `0xf9f323`–`0xf9f337`.

## Acceptance

`python tools/research_batch.py --rva 0x1bf1e2 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 111 instructions with 0 undecoded bytes. The five inbound sites are the census `callers` list; all callee sites are the census `calls` list.

## What remains unknown

- The global version check at `[0x113318c]` vs `0x129aa2c` is a cache; what invalidates `0x129aa2c` is outside this body.
- The literal strings at `0x11ada7c`, `0x11912e4`, `0x11ada80`, `0x11872a4`, `0x1190f04` are read from `.rdata`; their contents are not restated here.
- `0xf9f0c9`, `0xe03dfb`, `0x10f8707`, `0xfcba04`, `0x1118053`, `0xfb6d91`, `0xdeda9c` are callees outside this page; their contracts are not reproduced.
- The buffer at `[esp+0x44]` and `[esp+0xc8]` are local stack buffers; their exact sizes and layout are inferred from offsets only.
- The byte at `0x129a0e7` and `0x129b085` act as feature flags; their writers are outside this body.
- The string at `0x129aa00` is a global config path; its initialization is not in this procedure.
- No GPU candidate contributed to any claim here.