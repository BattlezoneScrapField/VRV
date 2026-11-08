# AIOBJECT reset handle state C at `0xe7be5`

22 instructions in a 70-byte body (`FUN_00ec7be5`, RVA `0xe7be5`, VA `0x00ec7be5`). Thiscall: `ecx` = `esi`. 16 inbound sites. 2 callee sites: `0x25bcf2`, `0x24cc6e` (plus virtual release of `[esi+0x94]`).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe7be5.txt` (22 lines); census `evidence/deep/coverage/scout-T-113-0xe7be5.json`.

<!-- procedure-contracts: 0xe7be5 -->

## Contract

**Release sub-object at `+0x94`.** If `[esi+0x94]` non-null: loads vtable, pushes 1, calls `dword [eax]` (virtual slot 0, typically scalar deleting dtor pattern), clears `[esi+0x94]`.

**Reset handle state.** Calls `0x25bcf2([esi+0x14])` then `0x24cc6e([esi+0x14])`. Clears handle table `[[esi+0x14]+0x748]` fields `[eax]=0`, `[eax+0x1c]=0`, `byte[eax+0x24]=0`, `word[eax+0x38]=0`. Returns.

## Acceptance

`python tools/research_batch.py --rva 0xe7be5 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 22 instructions with 0 undecoded bytes. 16 inbound sites and 2 callee sites match census.

## What remains unknown

- Sub-object at `+0x94` type and virtual slot 0 semantics inferred from `push 1; call [eax]` pattern.
- Third variant in `0xe6042`/`0xe7bab`/`0xe7be5` family; which reset path is chosen by callers not established here.
- No GPU candidate contributed to any claim here.
