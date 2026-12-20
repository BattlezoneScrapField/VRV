> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe6042`
> Historical page: `AIOBJECT-RESET-HANDLE-STATE-0xe6042.md`
> Historical page SHA-256: `474304f1c7a93117c17576c7ed39b5d562ae9666efaafc40d65f403fa51f2e43`
> Revision ticket: T-610

# AIOBJECT reset handle state at `0xe6042`

13 instructions in a 39-byte body (`FUN_00ec6042`, RVA `0xe6042`, VA `0x00ec6042`). Thiscall: `ecx` = `esi`. 8 inbound sites: `0xabca2`, `0xabcc9`, `0xc11f8`, `0xc46fb`, `0xdcfc6`, `0xeb125`, `0xeb4f5`, `0xeb8d3`. 1 callee site: `0x24cc6e`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `05f3f4b2d4e31f2fb77951e1558646b2956deb1624b66a25b09e8b47d64e4464`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe6042.txt` (13 lines); census `evidence/deep/coverage/scout-T-113-0xe6042.json`.

<!-- procedure-contracts: 0xe6042 -->

## Contract

Calls `0x24cc6e([esi+0x14])`. Then reads handle table pointer `eax = [[esi+0x14]+0x748]` and clears fields: `[eax]=0`, `[eax+0x1c]=0`, `byte[eax+0x24]=0`, `word[eax+0x38]=0`. Returns.

## Acceptance

`python tools/research_batch.py --rva 0xe6042 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 13 instructions with 0 undecoded bytes. 8 inbound sites and 1 callee site match census.

## What remains unknown

- `0x24cc6e` semantics unknown (cleanup/pre-reset).
- Handle table at `+0x748` field layout (`+0x00,+0x1c,+0x24,+0x38`) inferred from zeroing only.
- No GPU candidate contributed to any claim here.
