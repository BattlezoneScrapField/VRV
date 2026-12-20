> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe7bab`
> Historical page: `AIOBJECT-RESET-HANDLE-STATE-B-0xe7bab.md`
> Historical page SHA-256: `7b3d8135bdbfe5128d305e3071ba04e380eb910a53a2de31a93a286cf016b64f`
> Revision ticket: T-610

# AIOBJECT reset handle state B at `0xe7bab`

15 instructions in a 47-byte body (`FUN_00ec7bab`, RVA `0xe7bab`, VA `0x00ec7bab`). Thiscall: `ecx` = `esi`. 17 inbound sites. 2 callee sites: `0x24c8d0`, `0x24cc6e`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `308e6c8ae32c18b1c2807e10d19c5cf3e3da7353fee49af0b7b5dc9a3fd0b947`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe7bab.txt` (15 lines); census `evidence/deep/coverage/scout-T-113-0xe7bab.json`.

<!-- procedure-contracts: 0xe7bab -->

## Contract

Calls `0x24c8d0([esi+0x14])` then `0x24cc6e([esi+0x14])`. Reads handle table `eax = [[esi+0x14]+0x748]` and clears `[eax]=0`, `[eax+0x1c]=0`, `byte[eax+0x24]=0`, `word[eax+0x38]=0`. Returns.

## Acceptance

`python tools/research_batch.py --rva 0xe7bab --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 15 instructions with 0 undecoded bytes. 17 inbound sites and 2 callee sites match census.

## What remains unknown

- Differs from `0xe6042` only by adding `0x24c8d0` call; semantic distinction unknown.
- Handle table at `+0x748` layout inferred from zeroing only.
- No GPU candidate contributed to any claim here.
