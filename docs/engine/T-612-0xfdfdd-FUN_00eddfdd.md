# FUN_00eddfdd (0xfdfdd)

- Ticket: T-612
- RVA: `0xfdfdd` / VA: `0xeddfdd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 30 instructions
- Body SHA256: `3deb72877b506e45f57056eeee9d75b109865f91dfed4158663ec748b4a643ea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-612-0xfdfdd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfdfdd.txt`

<!-- procedure-contracts: 0xfdfdd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xfdfb5 (FUN_00eddc09), 0x102505 (FUN_00ee129b)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, mov:4, add:3, pop:3, cmp:2, je:2, xor:2, inc:2, jmp:2, call:1, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xede017, 0xede012, 0x1133614, 0xede01d, 0xeddff3, 0xede019

## Supported behavioral claims
A 30-instruction body over 68 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:4, add:3, pop:3, cmp:2, je:2, xor:2, inc:2, jmp:2, call:1, test:1, jne:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfdfb5 (FUN_00eddc09), 0x102505 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfdfdd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eddfdd push ebx
00eddfde push esi
00eddfdf push edi
00eddfe0 mov edi dword ptr [0x129a574]
00eddfe6 cmp byte ptr [edi + 0x28] 0
00eddfea je 0xede017
00eddfec mov esi dword ptr [edi]
00eddfee xor ebx ebx
00eddff0 inc ebx
00eddff1 jmp 0xede012
00eddff3 mov eax dword ptr [0x12a2ec0]
00eddff8 push 0x10
00eddffa add eax 0x8fc
00eddfff push eax
00ede000 push esi
00ede001 call dword ptr [0x1133614]
00ede007 add esp 0xc
00ede00a test eax eax
00ede00c je 0xede01d
00ede00e add esi 0x2c
00ede011 inc ebx
00ede012 cmp esi dword ptr [edi + 4]
00ede015 jne 0xeddff3
00ede017 xor eax eax
00ede019 pop edi
00ede01a pop esi
00ede01b pop ebx
00ede01c ret
00ede01d mov eax ebx
00ede01f jmp 0xede019
```

## Acceptance
The per-RVA result in [acceptance-t612.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t612.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-612` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
