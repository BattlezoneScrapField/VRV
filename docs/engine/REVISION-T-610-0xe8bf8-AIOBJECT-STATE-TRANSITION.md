> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe8bf8`
> Historical page: `AIOBJECT-STATE-TRANSITION-0xe8bf8.md`
> Historical page SHA-256: `34b26a656854590393d608400d08448c62b5bad6a7002b8e9df759c93ecaff0b`
> Revision ticket: T-610

# AIOBJECT state transition at `0xe8bf8`

80 instructions in a 308-byte body (`FUN_00ec8bf8`, RVA `0xe8bf8`, VA `0x00ec8bf8`). Thiscall: `ecx` = `esi`. No inbound sites in census. 6 callee sites (6 unique): `0x156c88`, `0xe3e85`, `0xa3023`, `0x25bcf2`, `0x24c8d0`, `0x24cc6e`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `70c3f3ee4f322c07247686dea5d124e055c0da4220cc09eb0539ee1bc1e2a89a`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0xe8bf8.txt` (80 lines); census `evidence/deep/coverage/scout-T-113-0xe8bf8.json`.

<!-- procedure-contracts: 0xe8bf8 -->

## Contract

**Early exit.** If `[esi+0x11c] == 0x13` jumps to epilogue.

**Refresh target and position.** Sets `[esi+0xb4] = 0x156c88([esi+0x124])`. If `0xe3e85([esi+0x14]) != [esi+0xc4]`, calls `0xa3023` with `ecx=[esi+0x14]`, `edx=&[ebp-4]`, and the pushed address `&[esi+0xc0]`, updates `[esi+0xc4]`, and calls virtual `[esi]+0x4c`. This changed-value branch returns early when `[esi+0x12c]==0x13`; otherwise it squares the scalar float at `[ebp-4]` into `[esi+0x104]`. The unchanged-value branch skips both the early-return guard and that store.

**Clamp stored scalar by config.** Reads `[esi+0xf8]` and `[ecx+0x55c]` with `ecx=[esi+0x14]`, setting `[esi+0x150]` from the ordered greater-than result. When set, stores `min([esi+0xf8]-[config+0x3208], [ecx+0x55c]-[config+0x3208])`, where `config=[ecx+0x478]`. The code does not establish that this scalar is a distance.

**State commit path.** If `[esi+0x12c] != -1`, calls virtual `+0x68`, then `0x25bcf2`/`0x24c8d0`/`0x24cc6e` on `[esi+0x14]`. The structure at `[[esi+0x14]+0x748]` has its dwords `+0` and `+0x1c`, word `+0x38`, and byte `+0x24` cleared. The current pending state is copied into `[esi+0x11c]`, `[esi+0x12c]` is set to `-1`, and virtual `+0x64` runs. After that call, virtual `+0x6c` runs only if the pending state remains `-1` and the current state is not `0x13`. If the pending state was already `-1` at `0xec8cb3`, the body jumps straight to virtual `+0x6c` without that final current-state test. Returns.

## Acceptance

`python tools/research_batch.py --rva 0xe8bf8 --allow-described --full`: the start is an inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to 80 instructions with 0 undecoded bytes. 0 inbound sites and 6 callee sites match census.

## What remains unknown

- State values `0x13` and `-1` semantics inferred from transition guards only.
- Virtual slots `+0x4c`, `+0x64`, `+0x68`, `+0x6c` on `esi` not identified.
- Config fields `[ecx+0x55c]`, `[eax+0x3208]` (from `+0x478` config) unknown.
- No inbound callers in census.
- No GPU candidate contributed to any claim here.
