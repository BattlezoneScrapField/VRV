# FUN_00e49bee (0x69bee)

- Ticket: T-336
- RVA: `0x69bee` / VA: `0xe49bee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 12 instructions
- Body SHA256: `91941fe4428e1d0602a02e39869f9156ad1acec844283c19738c8d613d88b5b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x69bee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x69bee.txt`

<!-- procedure-contracts: 0x69bee -->

## Observed static contract
- Direct callees observed: 0x699b2 (FUN_00e499b2)
- Direct callers observed (1 total): 0x68d6e (FUN_00e48ce0)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe499b2

## Supported behavioral claims
This body a 12-instruction body over 35 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x699b2 (FUN_00e499b2). Direct callers (sample): 0x68d6e (FUN_00e48ce0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x69bee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00e49bee push ebp
00e49bef mov ebp esp
00e49bf1 push esi
00e49bf2 mov esi ecx
00e49bf4 call 0xe499b2
00e49bf9 mov eax dword ptr [ebp + 8]
00e49bfc mov dword ptr [esi] 6
00e49c02 mov dword ptr [esi + 4] 4
00e49c09 mov dword ptr [esi + 8] eax
00e49c0c pop esi
00e49c0d pop ebp
00e49c0e ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
