> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1c0533`
> Historical page: `MENU-CONFIG-INIT-PARSER-0x1c0533.md`
> Historical page SHA-256: `bd81647635a386f1595764367347bb5b24601bb2751807045b4085b8e10b155c`
> Revision ticket: T-610

# MENU config init parser at `0x1c0533`

103 instructions in a 345-byte body (`FUN_00fa0533`, RVA `0x1c0533`, VA `0x00fa0533`). No explicit arguments (uses globals). The body initializes several config strings from global pointers, then dispatches to the shared formatter `0xfa0b30` based on mission-state values. One inbound site: `0x1d0ac4`. Ten callee sites (deduped): `0xe3c013`, `0xdf0825`, `0x110db91`, `0x110083c`, `0x10f8e53`, `0xfa175c`, `0x10f8e7e`, `0xfa0b30`, `0x1257024` (literal), and cookie check `0x72e4c`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `e67a5bc16fa16d2482f7e6259879e38e8307b30e8e5b78b1cc73607d564ade5b`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x1c0533.txt` (103 lines); census `evidence/deep/coverage/scout-T-112-0x1c0533.json`.

<!-- procedure-contracts: 0x1c0533 -->

## Contract

**Global config pointer.** `0xfa0546` reads `0x129a56c`; if non-null, calls `0xe3c013` with `edx=0`. Result ignored.

**First string block.** `0xfa055c`–`0xfa05a9` tests byte `0x129a11f`; if clear, sets it to 0, then if `0x129a568` non-zero, builds a string at `[ebp-0x88]` via `0xdf0825` with `0x123d940` and `0xb65cf94`, calls `0x110db91` (push 1), then calls `0x110083c` with the result and `0x129a568`.

**Second string block.** `0xfa05a9`–`0xfa05e2` tests `0x129a560`; if non-zero, builds a string at `[ebp-0x88]` choosing between `0xb65cf98` (if `0x129a520` clear) or `0xb65cf9c`, calls `0x110db91` (push 1), then `0x110083c` with the result and `0x129a560`.

**Mission-state loop.** `0xfa05fc`–`0xfa063f` reads `0x129a564`; if non-null, calls `0x10f8e53`, then reads `0x16097b4 - 0x16097b0`, divides by `0x18` (24) into `edi`. If `edi > 0`, loops `esi` from 0 to `edi-1`: each iteration pushes 0/`esi`/0, calls `0xfa175c`, then calls `0x10f8e7e` with the result and `0x129a564`, increments `esi`.

**Mission-state singleton check.** `0xfa0641`–`0xfa067c` reads `0x129a17c`; if non-zero, reads mission-state singleton `0x12a8e18`, compares `0x129a17c` with `[eax+0x78]`. If below, pushes `ecx`, sets `0x129a17c=0`, builds a format string with marker `0xff00a0ff` at `[esp]`, conditionally uses literal `0x1257024` (SSO threshold check), calls shared formatter `0xfa0b30`.

**Exit.** Standard cookie-checked epilogue at `0xfa067d`–`0xfa068b`.

## Acceptance

`python tools/research_batch.py --rva 0x1c0533 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 103 instructions with 0 undecoded bytes. The one inbound site is the census `callers` list; all callee sites are the census `calls` list.

## What remains unknown

- The global pointers `0x129a56c`, `0x129a568`, `0x129a560`, `0x129a564`, `0x129a17c`, `0x129a520`, `0x129a11f`, `0x12a8e18`, `0x16097b4`, `0x16097b0`, `0xb65cf94`, `0xb65cf98`, `0xb65cf9c` are read as immediates; their writers and full semantics are outside this body.
- `0xe3c013`, `0xdf0825`, `0x110db91`, `0x110083c`, `0x10f8e53`, `0xfa175c`, `0x10f8e7e`, `0xfa0b30` are callees outside this page; their contracts are not reproduced.
- The division by `0x18` (24) and the loop structure suggest a 24-byte record array at `0x16097b0`/`0x16097b4`; the record layout is not established.
- The marker `0xff00a0ff` and literal `0x1257024` (SSO capacity 0x10) are used in the format path; the format string at `0x1257024` is not restated.
- The mission-state singleton at `0x12a8e18` with field `+0x78` is shared with other pages; its full structure is not in this batch.
- No GPU candidate contributed to any claim here.