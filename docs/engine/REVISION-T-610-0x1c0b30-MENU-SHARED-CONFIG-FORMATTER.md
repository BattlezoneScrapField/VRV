> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c0b30`
> Historical page: `MENU-SHARED-CONFIG-FORMATTER-0x1c0b30.md`
> Historical page SHA-256: `002624bd78df66d8bfde63b9da1b8c66c7b341413f312fc65cf40de5f25c624e`
> Revision ticket: T-610

# MENU shared config formatter at `0x1c0b30`

107 instructions in a 312-byte body (`FUN_00fa0b30`, RVA `0x1c0b30`, VA `0x00fa0b30`). One register argument: `ecx` (object pointer); one stack argument at `[ebp+8]` (format selector). The body conditionally builds a formatted string using `0xdeda9c` or `0x1118053`, then optionally calls `0xed1305` with a marker, and always calls the mission-state singleton `0x129a570` path. Five inbound sites (deduped): `0x1c0677`, `0x1c0962`, `0x1c0972`, `0x1c0a81`, `0x1c0d02`. Six callee sites (deduped): `0xfb6c85`, `0xe5458d`, `0x113398c`, `0x113399c`, `0x11339a0`, `0xdeda9c`, `0x1133868`, `0x10f8707`, `0x1118053`, `0xed1305`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `d76d01cfcc93768958d90e60e75362b629772da7574373801d7a244770dcdfa8`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c0b30.txt` (107 lines); census `evidence/deep/coverage/scout-T-112-0x1c0b30.json`.

<!-- procedure-contracts: 0x1c0b30 -->

## Contract

**Sub-object fetch.** `0xfa0b4d` moves `ecx` to `edi`, clears `bl`, calls `0xfb6c85`; result in `esi`. If `esi` null, jumps to `0xfa0be8` (skip formatting).

**Conditional string format.** `0xfa0b60`–`0xfa0bcf` tests byte `0x129a0e7`; if clear:
- `0xfa0b68`–`0xfa0b99`: clears 0x80-byte buffer at `[esp+0x44]`, calls `[0x113398c]` (string ctor), `[0x113399c]` (string append), then `[0x11339a0]` (formatted write with literal `0x11ada7c`, length 0x80) into `[esp+0x20]`.
- `0xfa0bbb`–`0xfa0bcf`: pushes `edi`, `[esp+0x44]`, literal `0x11ada80`, `esi`, calls `0xdeda9c` (string format). Jumps to `0xfa0be0`.
If `0x129a0e7` set: `0xfa0bd1`–`0xfa0bdd` pushes `edi`, `0x11872a4`, `esi`, calls `0xdeda9c`.

**String length / notify.** `0xfa0be0`–`0xfa0be7` pushes `esi`, calls `[0x1133868]` (strlen). `0xfa0be8` reads `[ebp+8]` into `eax`, compares with `0x125965c` and `0x1259660`; if either matches, sets `bl=1`.

**Mission-state path.** `0xfa0bfd`–`0xfa0c35` reads `0x129a570` into `esi`; if non-null:
- Computes `strlen` of `edi` manually (loop at `0xfa0c10`–`0xfa0c15`).
- Pushes `[ebp+8]`, `0`, length, `edi`, calls `0x10f8707` (path builder).
Jumps to `0xfa0c36`. If `esi` null: pushes `edi`, `0x1190f04`, calls `0x1118053` (notification).

**Optional marker call.** `0xfa0c36`–`0xfa0c52` tests `bl`; if set:
- SSE2 setup: `movss xmm2 [0x11fd824]`, `mov edx 0xc9239432`, pushes `ecx`, `mov ecx 0x11adb88`, calls `0xed1305`, pops `ecx`.

**Exit.** Standard cookie-checked epilogue at `0xfa0c53`–`0xfa0c67`.

## Acceptance

`python tools/research_batch.py --rva 0x1c0b30 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 107 instructions with 0 undecoded bytes. The five inbound sites are the census `callers` list; all callee sites are the census `calls` list.

## What remains unknown

- The global flag `0x129a0e7` controls the format path; its writer is outside this body.
- The literals `0x11ada7c`, `0x11ada80`, `0x11872a4`, `0x1190f04`, `0x11adb88` are read from `.rdata`; their contents are not restated.
- `0xfb6c85`, `0xdeda9c`, `0x10f8707`, `0x1118053`, `0xed1305` are callees outside this page; their contracts are not reproduced.
- The selector values `0x125965c` and `0x1259660` at `[ebp+8]` control the `bl` flag; their meaning is not established.
- The mission-state singleton at `0x129a570` is used for path building; its structure is not in this batch.
- The SSE2 constant `0xc9239432` and address `0x11adb88` passed to `0xed1305` are markers; their semantic meaning is not established.
- The stack buffer at `[esp+0x44]` (0x80 bytes) and `[esp+0x20]` are local; exact layout inferred from offsets only.
- No GPU candidate contributed to any claim here.