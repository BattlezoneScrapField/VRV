> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe5f77`
> Historical page: `AIOBJECT-TARGET-REFRESH-0xe5f77.md`
> Historical page SHA-256: `28886afb12d8b28be104d64ec9fa1eeb1015022c5939ad1630513878a20eeb0e`
> Revision ticket: T-610

# AIOBJECT target refresh at `0xe5f77`

50 instructions in a 203-byte body (`FUN_00ec5f77`, RVA `0xe5f77`, VA `0x00ec5f77`). Thiscall: `ecx` = `ebx`. 5 inbound sites: `0xabe08`, `0xc1201`, `0xdd021`, `0xdf628`, `0xec88c`. 3 callee sites: `0xb37d`, `0xa1bb7`, `0x1568dc`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `09f7d0b7d4e5fab516fc184dd9c40aa639b399986672d8454c92cb1f306a88d5`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe5f77.txt` (50 lines); census `evidence/deep/coverage/scout-T-113-0xe5f77.json`.

<!-- procedure-contracts: 0xe5f77 -->

## Contract

**Resolve and store target.** Sets `esi=&[ebx+0x124]` and `edi=&[ebx+0xb4]`, the field addresses. Calls `0xb37d` with the stored handle `[esi]` in `ecx` and stores its result in `[edi]`. Calls `0xa1bb7` with `ecx=[ebx+0x14]`, `edx=edi`, and pushed address `esi`. If `[edi]` is nonzero, pushes that value to `0x1568dc` with `ecx=[ebx+0x14]`.

**Reset timing/state fields.** Calls virtual `[ecx]+0x174` with arg 0 on `[ebx+0x14]`. Copies `[[0x12a8e18]+0x60]` to `[ebx+0xc8]` and `[ebx+0xcc]`. Clears `[eax+0x710]` of `[ebx+0x14]`, clears `[ebx+0xb8]` and `[ebx+0xf4]`.

**Compute table-derived factor.** Adds `[[ebx+0x14]+0x2e0]` to `[[0x12a8e18]+0x60]`, masks the sum with `0xfff`, and loads `float32[0x12a4e10 + index*4]`. Computes `(table_val + float32[0x11fd27c]) * float32[0x11fd1d4]` and stores it at `[ebx+0xe0]`. When the result is ordered above `float32[0x11fd27c]`, overwrites that field with float 1.0 (`0x3f800000`). Restores registers and tail-jumps to `0xec3e12`.

## Acceptance

`python tools/research_batch.py --rva 0xe5f77 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 50 instructions with 0 undecoded bytes. 5 inbound sites and 3 callee sites match census.

## What remains unknown

- `0xb37d`/`0xa1bb7`/`0x1568dc` semantics (resolve/bind/notify) inferred from call pattern.
- Virtual slot `+0x174` on `[ebx+0x14]` not identified.
- `0x12a4e10` is a 4096-entry float table indexed by masked sum; purpose (jitter/phase) inferred.
- `0xec3e12` tail-call target semantics unknown.
- No GPU candidate contributed to any claim here.
