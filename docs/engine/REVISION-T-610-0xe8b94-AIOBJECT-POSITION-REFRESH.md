> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe8b94`
> Historical page: `AIOBJECT-POSITION-REFRESH-0xe8b94.md`
> Historical page SHA-256: `2f5272f35d761352545c2bbb6b550f454f5f683bd3fa470720dca978dc65e97a`
> Revision ticket: T-610

# AIOBJECT position refresh at `0xe8b94`

31 instructions in a 100-byte body (`FUN_00ec8b94`, RVA `0xe8b94`, VA `0x00ec8b94`). Thiscall: `ecx` = `esi`. 1 inbound site: `0xe6ca6` (`FUN_00ec6bc0`). 2 callee sites: `0xa3023`, `0xe3e85`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `4be1861943bcf8dc904dc4e150ccb82a31bb649226c89e6bc528e5b7b886d2de`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe8b94.txt` (31 lines); census `evidence/deep/coverage/scout-T-113-0xe8b94.json`.

<!-- procedure-contracts: 0xe8b94 -->

## Contract

Clears `[esi+0xc4]`. If `[esi+0x14]` is null: loads `xmm0 = float32[0x11fd588]` and clears `[esi+0xc0]`. Else: calls `0xa3023([esi+0x14], edx=&[ebp-4], push &esi[0xc0])`, loads `[ebp-4]` into `xmm0`, sets `[esi+0xc4] = 0xe3e85([esi+0x14])`.

Calls virtual `[esi]+0x4c`. Squares `xmm0` and stores to `[esi+0x104]`.

## Acceptance

`python tools/research_batch.py --rva 0xe8b94 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 31 instructions with 0 undecoded bytes. 1 inbound site and 2 callee sites match census.

## What remains unknown

- `0xa3023` output semantics (writes distance/position to `[ebp-4]` and `[esi+0xc0]`) inferred from stores.
- `0xe3e85` returns handle/pointer stored to `[esi+0xc4]`; identity unknown.
- Virtual `+0x4c` on `esi` not identified.
- `[esi+0x104]` stores squared distance; unit/meaning inferred.
- No GPU candidate contributed to any claim here.
