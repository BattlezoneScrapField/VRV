> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe6af8`
> Historical page: `AIOBJECT-DTOR-CLEANUP-0xe6af8.md`
> Historical page SHA-256: `ce3cd0cc3ea3816a10ea542511661486be03a9463fcfbda42db0aecc436008a0`
> Revision ticket: T-610

# AIOBJECT destructor cleanup at `0xe6af8`

64 instructions in a 200-byte body (`FUN_00ec6af8`, RVA `0xe6af8`, VA `0x00ec6af8`). Thiscall: `ecx` = `edi` (object). 48 inbound sites. 9 callee sites: `0x25bcf2`, `0x24c8d0`, `0x24cc6e`, `0x1568dc`, `0xc0559`, `0xaa5bc`, `0x1143d`, `0xb26e`, `0xa18e9`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `1d662fe5904e51cfe3326068142bfae20a3986d6130d9f9cca9a03a8c46aa5a6`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe6af8.txt` (64 lines); census `evidence/deep/coverage/scout-T-113-0xe6af8.json`.

<!-- procedure-contracts: 0xe6af8 -->

## Contract

**SEH prologue and vtable reset.** Installs SEH frame (`0x111f340`, cookie `0x123c034`). Sets vtable `[edi] = 0x118f6e0`. Calls cleanup chain on `[edi+0x14]`: `0x25bcf2`, `0x24c8d0`, `0x24cc6e`. Clears handle table `[[edi+0x14]+0x748]` fields (`+0x1c,+0x00,byte+0x24,word+0x38`).

**Release references.** Calls `0x1568dc([edi+0x14], 0)`. If `[edi+0x9c]` non-null: `0xc0559([edi+0x9c], [edi+0x14])`, clear. If `[edi+0x98]` non-null: `0xaa5bc([edi+0x98], [edi+0x14])`, clear.

**Sub-object and tail cleanup.** `esi = edi+0xa0`; `0x1143d(esi)`; `0xb26e([esi], 8)` is called unconditionally with the slot value, and the slot is then cleared. Calls `0xa18e9(edi)`. Unwinds SEH and returns.

## Acceptance

`python tools/research_batch.py --rva 0xe6af8 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 64 instructions with 0 undecoded bytes. 48 inbound sites and 9 callee sites match census.

## What remains unknown

- Destructor vs scalar/vector deleting destructor distinction not proven (no `arg_0` flag check visible).
- Vtable `0x118f6e0` class identity inferred from destructor pattern only.
- Individual cleanup callee semantics (`0x25bcf2`, `0x24c8d0`, `0x24cc6e`, `0x1568dc`, `0xc0559`, `0xaa5bc`, `0x1143d`, `0xb26e`, `0xa18e9`) not examined.
- No GPU candidate contributed to any claim here.
