> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe791d`
> Historical page: `AIOBJECT-HANDLE-ROTATE-0xe791d.md`
> Historical page SHA-256: `a07f43d5a339bacdd803ac167b2c0ea9729869aa058b5523fa72695bc8027de4`
> Revision ticket: T-610

# AIOBJECT in-place handle refresh at `0xe791d`

60 instructions in a 247-byte body (`FUN_00ec791d`, RVA `0xe791d`, VA `0x00ec791d`). Thiscall: `ecx` = `esi`. Takes 1 stack arg (`ret 4`). 5 inbound sites: `0xa7ac0`, `0xb1ea8`, `0xb2e61`, `0xc0def`, `0xc6d1d`. 12 callee sites (6 unique, mostly `0x219bd7`): `0x219bd7` x7, `0x134818`, `0xe3e85`, `0x156c88`, `0xaa685`, `0xaa713`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `d3140daed0f603494c381f85be5ce66de47cd2de97386ef77e45f21f93d9cb7a`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe791d.txt` (60 lines); census `evidence/deep/coverage/scout-T-113-0xe791d.json`.

<!-- procedure-contracts: 0xe791d -->

## Contract

**Refresh handle slots via `0x219bd7`.** Transforms each slot in place, in this order: `+0x124`, `+0x134`, `+0x118`, `+0x120`, `+0x18`, `+0x148`. Each call's `eax` result is written back to the same slot whose value was passed in `ecx`; no value is shifted into a different slot.

**Conditional lookup.** `edi=[esi+0x14]`. If `[edi+0x4b8]` non-null and `[esi+0x144]>=0`: calls `0x134818(ecx=[edi+0x4b8], [esi+0x144])`, stores result in `[esi+0xc0]`.

**Acquire or clear `0xc4`.** If `[esi+0xc4]==0`: `eax=0xe3e85(edi)` stored to `[esi+0xc4]`; calls virtual `[esi]+0x4c`. Else clears `[esi+0xc4]`.

**Refresh handle at `+0x154`/`+0x98`.** `[esi+0x154]=0x219bd7([esi+0x154])`; the returned handle is passed to `0x156c88` and stored in `[esi+0xb8]`. If `[esi+0x98]` is non-null: `0xaa685` receives it in `ecx`, returns a transformed handle that is stored back to `[esi+0x98]` and passed to `0xaa713` in `ecx` with stack arguments `[esi+0x14]` and `esi`; `[esi+0xb4]` is then cleared. Returns `ret 4`.

## Acceptance

`python tools/research_batch.py --rva 0xe791d --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 60 instructions with 0 undecoded bytes. 5 inbound sites and 12 callee sites match census.

## What remains unknown

- `0x219bd7` is a handle transform used 7 times; direction (retain/release/validate) not proven.
- Each of the six initial calls refreshes its source slot in place; no cross-slot rotation is present.
- Virtual slot `+0x4c` on `esi` not identified.
- `ret 4` indicates one stack parameter; its use (if any) not visible in body.
- No GPU candidate contributed to any claim here.
