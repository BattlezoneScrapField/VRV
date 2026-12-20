> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1bc78b`
> Historical page: `MENU-CONFIG-STRING-RESOLVE-0x1bc78b.md`
> Historical page SHA-256: `d327a14a2b3f49a8f4ee710f65142aa51a166abd18ced3459ab2bec4fe629399`
> Revision ticket: T-610

# MENU config string resolve at `0x1bc78b`

182 instructions in a 671-byte body (`FUN_00f9c78b`, RVA `0x1bc78b`, VA `0x00f9c78b`). Two register arguments: `ecx` and `edx` (both string pointers); the body parses, normalizes, and dispatches a config path. Three inbound sites: `0x1c76ef`, `0x1c77b7`, `0x1c7c03` (all unnamed in the inventory). Twenty-two callee sites (deduped): `0xed1305`, `0xffdb72`, `0xf9f1e2`, `0xe53b10`, `0xf9cac7`, `0xdf0844`, `0xf9cb6d`, `0x111344a`, `0x11141a8`, `0xfcb6d3`, `0xe52e4c`, and the cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `e73daaee5ff3297abe506021045291c7189a34e66e66dffa602519d615af5649`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1bc78b.txt` (182 lines); census `evidence/deep/coverage/scout-T-112-0x1bc78b.json`.

<!-- procedure-contracts: 0x1bc78b -->

## Contract

**Argument validation.** `0xf9c7ac` tests `ecx` and jumps to `0xf9ca15` on null. `0xf9c7b4`–`0xf9c7bc` loads global `0x123da00`, tests it and jumps to the same exit on negative. The exit path (`0xf9ca15`–`0xf9ca29`) is a standard cookie-checked epilogue returning no meaningful value.

**String normalization.** `0xf9c7c2`–`0xf9c7fc` measures the `edx` string via the `strlen` import at `[0x1133958]`, then walks it replacing any byte `< 0x20` with space (`0x20`). `0xf9c7fe`–`0xf9c80c` checks the first character; if it is `/` (`0x2f`) or `-` (`0x2d`) the body jumps to `0xf9c9f0` for an alternate parse.

**Global state read.** `0xf9c812`–`0xf9c81a` reads the mission-state singleton at `0x12a8e18`, dereferences `+0x78`, and compares it with `0xb65d1fc`. If greater, the body takes a floating-point path using SSE2 `movss`/`cvtdq2pd`/`cvtpd2ps`/`mulss`/`addss` against constants at `0x11fd824`, `0x11fd448`, `0x11fd664`, calling `0xe53b10` to clamp the result.

**First dispatch.** `0xf9c837`–`0xf9c85d` pushes a format string `0x11adb88` / `0x11adb94`, sets a marker `0xffffbb32`, calls `0xffdb72`, then calls `0xf9f1e2` (the localization/formatting routine) with the result. The marker `0xff505050` is set before the second call.

**Branch on sub-result.** `0xf9c8be` calls `0xf9cac7` with `[esp+0x14]`; the returned `bl` is tested against `0xfd` (jump to exit), `0xff`, and `0xfe`. Each case builds a different argument block:
- `0xff`: `0xf9c8e1`–`0xf9c914` computes an index from `0x123da00 * 0xf70 + 0x14`, adds `0x129aa54`, pushes it with `0xb65ceb8` and literal `0x11add44`, calls `0xdf0844` (string format), then jumps to `0xf9c948`.
- `0xfe`: similar with `0xb65ceb4` and `0x11adbb4`.
- default: `0xf9c929`–`0xf9c939` uses `edi * 0xf70`, adds to the base from `0x129aa54`, pushes with `0x129aa60`, calls `0xdf0844`.

**Second numeric path.** `0xf9c948`–`0xf9c972` repeats the SSE2 computation with the same constants and another `0xe53b10` clamp. `0xf9c97f`–`0xf9c992` compares against `0xfa`, clamps, adds the earlier saved value from `[esp+0x10]`, stores to `0xb65d1fc`, and calls `0xed1305` with `0x11add50`.

**Final dispatch.** `0xf9c9a3`–`0xf9c9ad` sets marker `0xff00ff00`, calls `0xf9f1e2` again. `0xf9c9b3`–`0xf9c9ee` tests `esi`, reads byte `0x12a229a`, re-reads `0x123da00`, tests `0x123d9fc`, computes an index `eax * 0xf70 + 0x11`, reads a byte from `0x129aa54 + index`, and calls `0xf9cc5f`.

**Alternate parse.** `0xf9c9f0`–`0xf9c9f4` calls `0xf9cb6d` (another parser). Both paths converge at `0xf9c9f9` which pushes magic `0xf4aecafc`, calls `0x111344a`, then `0x11141a8` with `0x1185e00`, then `0xfcb6d3`.

## Acceptance

`python tools/research_batch.py --rva 0x1bc78b --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 182 instructions with 0 undecoded bytes. The three inbound sites are the census `callers` list; all callee sites are the census `calls` list.

## What remains unknown

- The magic constants `0xffffbb32`, `0xff505050`, `0xff00ff00`, `0xf4aecafc` are written as stack markers before calls; their semantic meaning is not established.
- `0x123da00`, `0xb65d1fc`, `0x12a8e18`, `0x129aa54`, `0x123d9fc`, `0x12a229a` are global addresses that appear as immediates; their writers and full semantics are outside this body.
- The format strings at `0x11adb88`, `0x11adb94`, `0x11add44`, `0x11adbb4`, `0x11add50`, `0x1185e00` are read from `.rdata`; their contents are not restated here.
- `0xf9cac7`, `0xf9cb6d`, `0x111344a`, `0x11141a8`, `0xfcb6d3`, `0xffdb72`, `0xf9f1e2`, `0xdf0844`, `0xed1305`, `0xe53b10` are callees outside this page; their contracts are not reproduced.
- The index computation `0x123da00 * 0xf70 + 0x11` and the byte read from `0x129aa54 + index` suggest a table lookup; the table's structure and bounds are not established.
- No GPU candidate contributed to any claim here.