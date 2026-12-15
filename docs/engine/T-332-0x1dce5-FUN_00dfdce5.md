# FUN_00dfdce5 (0x1dce5)

- Ticket: T-332
- RVA: `0x1dce5` / VA: `0xdfdce5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `3795eec2bce0e22c45203319687a154dbd1a541e3d3c6434dc97852efbc40d09`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1dce5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dce5.txt`

<!-- procedure-contracts: 0x1dce5 -->

## Observed static contract
- Direct callees observed: 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11a3620, 0xf3259d, 0xdfdd1f, 0xdfdd12, 0xfceb03, 0xdfdd1f, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15259d (FUN_00f3259d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dce5; no runtime behavior is claimed.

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
00dfdce5 push ebp
00dfdce6 mov ebp esp
00dfdce8 push esi
00dfdce9 mov esi ecx
00dfdceb mov dword ptr [esi] 0x11a3620
00dfdcf1 call 0xf3259d
00dfdcf6 test byte ptr [ebp + 8] 1
00dfdcfa je 0xdfdd1f
00dfdcfc test byte ptr [ebp + 8] 4
00dfdd00 jne 0xdfdd12
00dfdd02 and dword ptr [esi + 0x2e0] 0
00dfdd09 mov ecx esi
00dfdd0b call 0xfceb03
00dfdd10 jmp 0xdfdd1f
00dfdd12 push 0x740
00dfdd17 push esi
00dfdd18 call 0xdeabb0
00dfdd1d pop ecx
00dfdd1e pop ecx
00dfdd1f mov eax esi
00dfdd21 pop esi
00dfdd22 pop ebp
00dfdd23 ret 4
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
