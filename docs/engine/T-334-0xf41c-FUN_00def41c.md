# FUN_00def41c (0xf41c)

- Ticket: T-334
- RVA: `0xf41c` / VA: `0xdef41c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `b16eff2c87e557f2d3c78b3f1bb2de1bd58eec71d8f6e2bcb394ff4c595dc59b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf41c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf41c.txt`

<!-- procedure-contracts: 0xf41c -->

## Observed static contract
- Direct callees observed: 0xc4b89 (FUN_00ea4b89), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea4b89, 0xdef44a, 0xdef440, 0x110c88b, 0xdef44a, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc4b89 (FUN_00ea4b89), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf41c; no runtime behavior is claimed.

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
00def41c push ebp
00def41d mov ebp esp
00def41f push esi
00def420 mov esi ecx
00def422 call 0xea4b89
00def427 test byte ptr [ebp + 8] 1
00def42b je 0xdef44a
00def42d test byte ptr [ebp + 8] 4
00def431 jne 0xdef440
00def433 push esi
00def434 mov ecx 0x14ad710
00def439 call 0x110c88b
00def43e jmp 0xdef44a
00def440 push 0x64
00def442 push esi
00def443 call 0xdeabb0
00def448 pop ecx
00def449 pop ecx
00def44a mov eax esi
00def44c pop esi
00def44d pop ebp
00def44e ret 4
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
