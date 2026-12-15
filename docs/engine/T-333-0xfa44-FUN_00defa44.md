# FUN_00defa44 (0xfa44)

- Ticket: T-333
- RVA: `0xfa44` / VA: `0xdefa44`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `b32e1a4123768bae4d1f0f90e358a3f94f5a79551a2ebe5d9b461d25a9b2bf18`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfa44.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfa44.txt`

<!-- procedure-contracts: 0xfa44 -->

## Observed static contract
- Direct callees observed: 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea37e5, 0xdefa75, 0xdefa68, 0x110c88b, 0xdefa75, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfa44; no runtime behavior is claimed.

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
00defa44 push ebp
00defa45 mov ebp esp
00defa47 push esi
00defa48 mov esi ecx
00defa4a call 0xea37e5
00defa4f test byte ptr [ebp + 8] 1
00defa53 je 0xdefa75
00defa55 test byte ptr [ebp + 8] 4
00defa59 jne 0xdefa68
00defa5b push esi
00defa5c mov ecx 0x14ae858
00defa61 call 0x110c88b
00defa66 jmp 0xdefa75
00defa68 push 0x180
00defa6d push esi
00defa6e call 0xdeabb0
00defa73 pop ecx
00defa74 pop ecx
00defa75 mov eax esi
00defa77 pop esi
00defa78 pop ebp
00defa79 ret 4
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
