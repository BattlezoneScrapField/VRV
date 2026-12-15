# FUN_00def33a (0xf33a)

- Ticket: T-334
- RVA: `0xf33a` / VA: `0xdef33a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `64a5970ba5c8894a8968b6822eb4c9a34c93a05079cd6ffef5a9b1a414b5b734`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf33a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf33a.txt`

<!-- procedure-contracts: 0xf33a -->

## Observed static contract
- Direct callees observed: 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea37e5, 0xdef36b, 0xdef35e, 0x110c88b, 0xdef36b, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf33a; no runtime behavior is claimed.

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
00def33a push ebp
00def33b mov ebp esp
00def33d push esi
00def33e mov esi ecx
00def340 call 0xea37e5
00def345 test byte ptr [ebp + 8] 1
00def349 je 0xdef36b
00def34b test byte ptr [ebp + 8] 4
00def34f jne 0xdef35e
00def351 push esi
00def352 mov ecx 0x14ad558
00def357 call 0x110c88b
00def35c jmp 0xdef36b
00def35e push 0x170
00def363 push esi
00def364 call 0xdeabb0
00def369 pop ecx
00def36a pop ecx
00def36b mov eax esi
00def36d pop esi
00def36e pop ebp
00def36f ret 4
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
