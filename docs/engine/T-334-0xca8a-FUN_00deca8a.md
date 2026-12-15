# FUN_00deca8a (0xca8a)

- Ticket: T-334
- RVA: `0xca8a` / VA: `0xdeca8a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `7d67aa5ba3ab161060db4f1962c2f82ada231b187c858d5ee3d3356688f60d96`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xca8a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca8a.txt`

<!-- procedure-contracts: 0xca8a -->

## Observed static contract
- Direct callees observed: 0xa7f4d (FUN_00e87f4d), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe87f4d, 0xdecab8, 0xdecaae, 0x110c88b, 0xdecab8, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa7f4d (FUN_00e87f4d), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca8a; no runtime behavior is claimed.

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
00deca8a push ebp
00deca8b mov ebp esp
00deca8d push esi
00deca8e mov esi ecx
00deca90 call 0xe87f4d
00deca95 test byte ptr [ebp + 8] 1
00deca99 je 0xdecab8
00deca9b test byte ptr [ebp + 8] 4
00deca9f jne 0xdecaae
00decaa1 push esi
00decaa2 mov ecx 0x1497c10
00decaa7 call 0x110c88b
00decaac jmp 0xdecab8
00decaae push 0x60
00decab0 push esi
00decab1 call 0xdeabb0
00decab6 pop ecx
00decab7 pop ecx
00decab8 mov eax esi
00decaba pop esi
00decabb pop ebp
00decabc ret 4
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
