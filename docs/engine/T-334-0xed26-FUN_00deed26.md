# FUN_00deed26 (0xed26)

- Ticket: T-334
- RVA: `0xed26` / VA: `0xdeed26`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 24 instructions
- Body SHA256: `473fe698337d4b2c6446863e375664b5b4aa7658cc3e774af322d5a540a95e4d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xed26.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed26.txt`

<!-- procedure-contracts: 0xed26 -->

## Observed static contract
- Direct callees observed: 0xefa4 (FUN_00deefa4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, lea:1, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1189acc, 0xdeefa4, 0xdeed5d, 0xdeed53, 0x110c88b, 0xdeed5d, 0xdeabb0

## Supported behavioral claims
This body a 24-instruction body over 62 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, call:3, test:2, lea:1, je:1, jne:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xefa4 (FUN_00deefa4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed26; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00deed26 push ebp
00deed27 mov ebp esp
00deed29 push esi
00deed2a mov esi ecx
00deed2c lea ecx [esi + 8]
00deed2f mov dword ptr [esi] 0x1189acc
00deed35 call 0xdeefa4
00deed3a test byte ptr [ebp + 8] 1
00deed3e je 0xdeed5d
00deed40 test byte ptr [ebp + 8] 4
00deed44 jne 0xdeed53
00deed46 push esi
00deed47 mov ecx 0x14ad310
00deed4c call 0x110c88b
00deed51 jmp 0xdeed5d
00deed53 push 0x24
00deed55 push esi
00deed56 call 0xdeabb0
00deed5b pop ecx
00deed5c pop ecx
00deed5d mov eax esi
00deed5f pop esi
00deed60 pop ebp
00deed61 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
