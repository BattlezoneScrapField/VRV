# FUN_00def69d (0xf69d)

- Ticket: T-334
- RVA: `0xf69d` / VA: `0xdef69d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `0a2bf9fcd04f324ee83e1ecaecb5645d69494713f23078f786010a8adce63ce5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf69d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf69d.txt`

<!-- procedure-contracts: 0xf69d -->

## Observed static contract
- Direct callees observed: 0xc95f4 (FUN_00ea95f4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea95f4, 0xdef6cb, 0xdef6c1, 0x110c88b, 0xdef6cb, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc95f4 (FUN_00ea95f4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf69d; no runtime behavior is claimed.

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
00def69d push ebp
00def69e mov ebp esp
00def6a0 push esi
00def6a1 mov esi ecx
00def6a3 call 0xea95f4
00def6a8 test byte ptr [ebp + 8] 1
00def6ac je 0xdef6cb
00def6ae test byte ptr [ebp + 8] 4
00def6b2 jne 0xdef6c1
00def6b4 push esi
00def6b5 mov ecx 0x14ad9e0
00def6ba call 0x110c88b
00def6bf jmp 0xdef6cb
00def6c1 push 0x60
00def6c3 push esi
00def6c4 call 0xdeabb0
00def6c9 pop ecx
00def6ca pop ecx
00def6cb mov eax esi
00def6cd pop esi
00def6ce pop ebp
00def6cf ret 4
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
