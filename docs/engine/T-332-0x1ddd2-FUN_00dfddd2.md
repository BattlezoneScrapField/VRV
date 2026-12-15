# FUN_00dfddd2 (0x1ddd2)

- Ticket: T-332
- RVA: `0x1ddd2` / VA: `0xdfddd2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `13053d157b7644665ba26db3b36fa3d988d135e01633aac0298e42b80555e6d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1ddd2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ddd2.txt`

<!-- procedure-contracts: 0x1ddd2 -->

## Observed static contract
- Direct callees observed: 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x119b210, 0xf3259d, 0xdfde0c, 0xdfddff, 0xfceb03, 0xdfde0c, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ddd2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00dfddd2 push ebp
00dfddd3 mov ebp esp
00dfddd5 push esi
00dfddd6 mov esi ecx
00dfddd8 mov dword ptr [esi] 0x119b210
00dfddde call 0xf3259d
00dfdde3 test byte ptr [ebp + 8] 1
00dfdde7 je 0xdfde0c
00dfdde9 test byte ptr [ebp + 8] 4
00dfdded jne 0xdfddff
00dfddef and dword ptr [esi + 0x2e0] 0
00dfddf6 mov ecx esi
00dfddf8 call 0xfceb03
00dfddfd jmp 0xdfde0c
00dfddff push 0xa80
00dfde04 push esi
00dfde05 call 0xdeabb0
00dfde0a pop ecx
00dfde0b pop ecx
00dfde0c mov eax esi
00dfde0e pop esi
00dfde0f pop ebp
00dfde10 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
