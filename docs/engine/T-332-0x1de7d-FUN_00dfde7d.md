# FUN_00dfde7d (0x1de7d)

- Ticket: T-332
- RVA: `0x1de7d` / VA: `0xdfde7d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `04c5696c963f036524c15661b8f4a2d41abe73cf646c2ac224727abaea972865`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1de7d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1de7d.txt`

<!-- procedure-contracts: 0x1de7d -->

## Observed static contract
- Direct callees observed: 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11a1994, 0xf3259d, 0xdfdeb7, 0xdfdeaa, 0xfceb03, 0xdfdeb7, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1de7d; no runtime behavior is claimed.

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
00dfde7d push ebp
00dfde7e mov ebp esp
00dfde80 push esi
00dfde81 mov esi ecx
00dfde83 mov dword ptr [esi] 0x11a1994
00dfde89 call 0xf3259d
00dfde8e test byte ptr [ebp + 8] 1
00dfde92 je 0xdfdeb7
00dfde94 test byte ptr [ebp + 8] 4
00dfde98 jne 0xdfdeaa
00dfde9a and dword ptr [esi + 0x2e0] 0
00dfdea1 mov ecx esi
00dfdea3 call 0xfceb03
00dfdea8 jmp 0xdfdeb7
00dfdeaa push 0x5a0
00dfdeaf push esi
00dfdeb0 call 0xdeabb0
00dfdeb5 pop ecx
00dfdeb6 pop ecx
00dfdeb7 mov eax esi
00dfdeb9 pop esi
00dfdeba pop ebp
00dfdebb ret 4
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
