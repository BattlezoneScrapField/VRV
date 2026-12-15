# FUN_00dece5f (0xce5f)

- Ticket: T-333
- RVA: `0xce5f` / VA: `0xdece5f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `f102ac80972c93095096e7abecb0c43c959747cb31b7f8e57a86ffe8788ac568`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xce5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce5f.txt`

<!-- procedure-contracts: 0xce5f -->

## Observed static contract
- Direct callees observed: 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8163f, 0xdece8d, 0xdece83, 0x110c88b, 0xdece8d, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xce5f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00dece5f push ebp
00dece60 mov ebp esp
00dece62 push esi
00dece63 mov esi ecx
00dece65 call 0xe8163f
00dece6a test byte ptr [ebp + 8] 1
00dece6e je 0xdece8d
00dece70 test byte ptr [ebp + 8] 4
00dece74 jne 0xdece83
00dece76 push esi
00dece77 mov ecx 0x1497e30
00dece7c call 0x110c88b
00dece81 jmp 0xdece8d
00dece83 push 0x1c
00dece85 push esi
00dece86 call 0xdeabb0
00dece8b pop ecx
00dece8c pop ecx
00dece8d mov eax esi
00dece8f pop esi
00dece90 pop ebp
00dece91 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
