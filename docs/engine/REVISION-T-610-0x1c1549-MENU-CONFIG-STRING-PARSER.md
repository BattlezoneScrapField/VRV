> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c1549`
> Historical page: `MENU-CONFIG-STRING-PARSER-0x1c1549.md`
> Historical page SHA-256: `9ce78afeb3c6415fc61a95a906f2b9c4c398564715a37f199220dc0cb85a08c6`
> Revision ticket: T-610

# MENU config string parser at `0x1c1549`

148 instructions in a 452-byte body (`FUN_00fa1549`, RVA `0x1c1549`, VA `0x00fa1549`). Three stack arguments: `[ebp+0xc]`, `[ebp+0x10]`, `[ebp+0x14]` (string, string, mode). The body runs `strtok`-style parsing on `*`, upper-cases the result, compares against three literals, then dispatches based on a mode argument. No inbound sites. Six callee sites (deduped): `0x1133958` (strlen), `0x113393c`, `0x1133928`, `0x11335ec` (strcmp), `0x110dd81` (hash), `0xdf0844`, `0xe3c73b`, `0x113397c`, `0xfa0b30`, and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `b7d1aed34d1ad6cfeb0bfe06349a7d424352284276d8cb760f6c1cd432be23bc`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c1549.txt` (148 lines); census `evidence/deep/coverage/scout-T-112-0x1c1549.json`.

<!-- procedure-contracts: 0x1c1549 -->

## Contract

**Copy first arg.** `0xfa155c`–`0xfa1574` copies `[ebp+0xc]` into a 0x30-byte stack buffer at `[ebp-0x30]` with length `0x2a` (42) via `[0x1133958]`.

**Upper-case loop.** `0xfa157a`–`0xfa15c0`: computes `strlen`, then for each byte calls `[0x113393c]` (isalpha?) and if true `[0x1133928]` (toupper), writing back. The result is an upper-cased token.

**Token comparison.** `0xfa15c8`–`0xfa1607`: calls `[0x11335ec]` (strcmp) against three literals `0x11adeb8`, `0x11adec0`, `0x11adec8`. Each comparison that returns non-zero jumps to `0xfa16fe` (exit).

**Mode dispatch.** `0xfa160d`–`0xfa16fd` tests `[ebp+0x14]`:
- If 0: `0xfa1614`–`0xfa166c` checks `edi[0] == 1`; if so calls `0x110dd81` on `edi+1`, compares hash `0x1accf75f`; on match formats `[ebp+0x10]`, global `0xb65cfb4`, local buffer `[ebp-0x830]`, calls `0xdf0844`, then calls `0xe3c73b` with `0x1192c0c` and `0x129a56c`, jumps to `0xfa16fd`.
- If 1: `0xfa1676`–`0xfa16ac` formats `[ebp+0x10]`, `[ebp+0xc]`, literal `0x11adc18`, local buffer `[ebp-0x430]`, calls `0xdf0844`. Pushes `0xb65d158`, length `0x400`, buffer, calls `[0x113397c]` (sprintf). Sets marker `0xffc040c0`, jumps to `0xfa16f2`.
- If 2: `0xfa16b3`–`0xfa16d2` formats `[ebp+0x10]`, `[ebp+0xc]`, global `0xb65d15c`, local buffer `[ebp-0x430]`, calls `0xdf0844`. Sets marker `0xffff40ff`, jumps to `0xfa16f2`.
- Otherwise: `0xfa16d4`–`0xfa16f2` formats with literal `0x11adc18` and sets marker `0xffff00ff`.

**Shared formatter.** `0xfa16f2`–`0xfa16fd`: loads buffer into `ecx`, calls `0xfa0b30`, pops `ecx`.

**Exit.** Standard cookie-checked epilogue at `0xfa16fe`–`0xfa170c`.

## Acceptance

`python tools/research_batch.py --rva 0x1c1549 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 148 instructions with 0 undecoded bytes. No inbound sites; all callee sites are the census `calls` list.

## What remains unknown

- The literal tokens `0x11adeb8`, `0x11adec0`, `0x11adec8` are compared after upper-casing; their contents are not restated.
- The mode values 0, 1, 2 and the default (`>2`) each produce different formatting with different markers; the caller contract is not established.
- The hash `0x1accf75f` is computed from `edi+1` (the byte after a mode byte 1); the original key string is not recovered.
- The globals `0x129a56c`, `0xb65cfb4`, `0xb65d158`, `0xb65d15c`, `0x1192c0c`, `0x11adc18` are used; their writers and full semantics are outside this body.
- `0xdf0844`, `0xe3c73b`, `0xfa0b30`, `0x110dd81` are callees outside this page; their contracts are not reproduced.
- The buffers `[ebp-0x30]` (0x30 bytes), `[ebp-0x830]` (0x830 bytes), `[ebp-0x430]` (0x430 bytes) are local; exact usage not established.
- The `sprintf` at `[0x113397c]` with length `0x400` into a 0x430-byte buffer leaves 0x30 bytes of headroom; whether that is sufficient for all format inputs is not established.
- No GPU candidate contributed to any claim here.