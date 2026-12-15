# FUN_00def86d (0xf86d)

- Ticket: T-333
- RVA: `0xf86d` / VA: `0xdef86d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `10f9fa0b1f7fdb204959bea8fc54d497fbb69dc29fbbae8f87eb0d7955f5598f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xf86d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf86d.txt`

<!-- procedure-contracts: 0xf86d -->

## Observed static contract
- Direct callees observed: 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xea37e5, 0xdef89e, 0xdef891, 0x110c88b, 0xdef89e, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xc37e5 (FUN_00ea37e5), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf86d; no runtime behavior is claimed.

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
00def86d push ebp
00def86e mov ebp esp
00def870 push esi
00def871 mov esi ecx
00def873 call 0xea37e5
00def878 test byte ptr [ebp + 8] 1
00def87c je 0xdef89e
00def87e test byte ptr [ebp + 8] 4
00def882 jne 0xdef891
00def884 push esi
00def885 mov ecx 0x14adca0
00def88a call 0x110c88b
00def88f jmp 0xdef89e
00def891 push 0x170
00def896 push esi
00def897 call 0xdeabb0
00def89c pop ecx
00def89d pop ecx
00def89e mov eax esi
00def8a0 pop esi
00def8a1 pop ebp
00def8a2 ret 4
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
