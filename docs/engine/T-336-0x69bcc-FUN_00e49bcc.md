# FUN_00e49bcc (0x69bcc)

- Ticket: T-336
- RVA: `0x69bcc` / VA: `0xe49bcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 13 instructions
- Body SHA256: `0cc868f34c37c34547dcee1c5efabbff71845c09d6022aa955840dee71cf08ee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x69bcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x69bcc.txt`

<!-- procedure-contracts: 0x69bcc -->

## Observed static contract
- Direct callees observed: 0x699b2 (FUN_00e499b2)
- Direct callers observed (1 total): 0x9dbd1 (FUN_00e7db42)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe499b2

## Supported behavioral claims
This body a 13-instruction body over 34 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x699b2 (FUN_00e499b2). Direct callers (sample): 0x9dbd1 (FUN_00e7db42). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x69bcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00e49bcc push ebp
00e49bcd mov ebp esp
00e49bcf push esi
00e49bd0 mov esi ecx
00e49bd2 call 0xe499b2
00e49bd7 mov edx dword ptr [ebp + 8]
00e49bda mov dword ptr [esi] 5
00e49be0 mov eax dword ptr [edx + 4]
00e49be3 mov dword ptr [esi + 4] eax
00e49be6 mov dword ptr [esi + 8] edx
00e49be9 pop esi
00e49bea pop ebp
00e49beb ret 4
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
