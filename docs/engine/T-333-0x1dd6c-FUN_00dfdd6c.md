# FUN_00dfdd6c (0x1dd6c)

- Ticket: T-333
- RVA: `0x1dd6c` / VA: `0xdfdd6c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 22 instructions
- Body SHA256: `521f2e508fc989e9d74b6ba3b991e6721df972716f67bc268089866cde5ca87d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1dd6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd6c.txt`

<!-- procedure-contracts: 0x1dd6c -->

## Observed static contract
- Direct callees observed: 0x1669d0 (FUN_00f469d0), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf469d0, 0xdfdda0, 0xdfdd93, 0xfceb03, 0xdfdda0, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1669d0 (FUN_00f469d0), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd6c; no runtime behavior is claimed.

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
00dfdd6c push ebp
00dfdd6d mov ebp esp
00dfdd6f push esi
00dfdd70 mov esi ecx
00dfdd72 call 0xf469d0
00dfdd77 test byte ptr [ebp + 8] 1
00dfdd7b je 0xdfdda0
00dfdd7d test byte ptr [ebp + 8] 4
00dfdd81 jne 0xdfdd93
00dfdd83 and dword ptr [esi + 0x2e0] 0
00dfdd8a mov ecx esi
00dfdd8c call 0xfceb03
00dfdd91 jmp 0xdfdda0
00dfdd93 push 0x940
00dfdd98 push esi
00dfdd99 call 0xdeabb0
00dfdd9e pop ecx
00dfdd9f pop ecx
00dfdda0 mov eax esi
00dfdda2 pop esi
00dfdda3 pop ebp
00dfdda4 ret 4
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
