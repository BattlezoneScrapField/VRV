# FUN_00e3cbbe (0x5cbbe)

- Ticket: T-603
- RVA: `0x5cbbe` / VA: `0xe3cbbe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 13 instructions
- Body SHA256: `7997cd20de26cda0f37af7e6796fdea2a829806a03468db88be642e96e58e595`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-603-0x5cbbe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5cbbe.txt`

<!-- procedure-contracts: 0x5cbbe -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x5b976 (FUN_00e3b94a), 0x5bc15 (FUN_00e3b9ac), 0x1c1cd6 (FUN_00fa1b55)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:2, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe3cbd1

## Supported behavioral claims
A 13-instruction body over 21 retained bytes with 3 observed direct callers. Mnemonic profile: push:3, pop:3, mov:2, call:2, test:1, je:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5b976 (FUN_00e3b94a), 0x5bc15 (FUN_00e3b9ac), 0x1c1cd6 (FUN_00fa1b55). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5cbbe; no runtime behavior is claimed.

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
00e3cbbe push esi
00e3cbbf mov esi ecx
00e3cbc1 mov eax dword ptr [esi + 0x5c]
00e3cbc4 test eax eax
00e3cbc6 je 0xe3cbd1
00e3cbc8 push esi
00e3cbc9 call eax
00e3cbcb push esi
00e3cbcc call dword ptr [esi + 0x18]
00e3cbcf pop ecx
00e3cbd0 pop ecx
00e3cbd1 pop esi
00e3cbd2 ret
```

## Acceptance
The per-RVA result in [acceptance-t603.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t603.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-603` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
