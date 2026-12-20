# FUN_00fb0ea0 (0x1d0ea0)

- Ticket: T-647
- RVA: `0x1d0ea0` / VA: `0xfb0ea0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 15 instructions
- Body SHA256: `5565482786e3bcb6e0c984b82d46ff748446edfef3f668e8fac9d66ff31f04ac`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-647-0x1d0ea0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d0ea0.txt`

<!-- procedure-contracts: 0x1d0ea0 -->

## Observed static contract
- Direct callees observed: 0x1d7e42 (FUN_00fb7e42)
- Direct callers observed (1 total): 0x217599 (FUN_00ff7596)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb7e42, 0x1133700

## Supported behavioral claims
A 15-instruction body over 35 retained bytes with 1 observed direct caller. Mnemonic profile: push:4, mov:4, pop:4, call:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1d7e42 (FUN_00fb7e42). Direct callers (sample): 0x217599 (FUN_00ff7596). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d0ea0; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fb0ea0 push esi
00fb0ea1 push edi
00fb0ea2 mov edi ecx
00fb0ea4 push 2
00fb0ea6 mov edx edi
00fb0ea8 pop ecx
00fb0ea9 call 0xfb7e42
00fb0eae mov esi dword ptr [0x12a21a0]
00fb0eb4 push edi
00fb0eb5 call dword ptr [0x1133700]
00fb0ebb pop ecx
00fb0ebc pop edi
00fb0ebd mov word ptr [esi + 0x4e] ax
00fb0ec1 pop esi
00fb0ec2 ret
```

## Acceptance
The per-RVA result in [acceptance-t647.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t647.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-647` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
