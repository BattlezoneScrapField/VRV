# FUN_00f0e3ee (0x12e3ee)

- Ticket: T-326
- RVA: `0x12e3ee` / VA: `0xf0e3ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 549 bytes, decoded 549 bytes, 138 instructions
- Body SHA256: `e3af30f63fee81a9cdb24ece48c80c792c653b7eefdf0db9334534bca53a321f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x12e3ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12e3ee.txt`

<!-- procedure-contracts: 0x12e3ee -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x184cb7 (FUN_00f64cb7), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0x224844 (FUN_01004844), 0x217b9b (FUN_00ff7b9b)
- Direct callers observed (1 total): 0x12e677 (unnamed)
- Branch census: `{"calls_direct": 13, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:33, push:31, call:13, movss:12, and:8, cmp:6, add:6, xor:4, je:4, jmp:4, inc:2, pop:2
- SSE/FPU mnemonics: divss, movss
- Stack memory operands: 17
- Image immediates referenced: 0x11206cb, 0xe539f5, 0xf64cb7, 0x119a448, 0xf0e475, 0x119a418, 0x1185e58, 0x11879b4

## Supported behavioral claims
This body a 138-instruction body over 549 retained bytes with 1 observed direct callers. Mnemonic profile: mov:33, push:31, call:13, movss:12, and:8, cmp:6, add:6, xor:4. Branch census: {"calls_direct": 13, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x184cb7 (FUN_00f64cb7), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32c613 (FUN_0110c613), 0x7458d (memset). Direct callers (sample): 0x12e677 (unnamed). SSE/FPU mnemonics: divss, movss. These are static observations from the retained linear decode of 0x12e3ee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 138 instructions)
```asm
00f0e3ee push 8
00f0e3f0 mov eax 0x11206cb
00f0e3f5 call 0xe539f5
00f0e3fa mov esi ecx
00f0e3fc mov dword ptr [ebp - 0x10] esi
00f0e3ff push dword ptr [ebp + 8]
00f0e402 call 0xf64cb7
00f0e407 and dword ptr [ebp - 4] 0
00f0e40b xor ebx ebx
00f0e40d mov eax dword ptr [0x12a23b0]
00f0e412 mov ecx 0xa10
00f0e417 inc ebx
00f0e418 mov dword ptr [esi] 0x119a448
00f0e41e cmp eax ecx
00f0e420 jae 0xf0e475
00f0e422 push eax
00f0e423 mov edi 0x119a418
00f0e428 mov dword ptr [0xb642060] 0x1185e58
00f0e432 mov dword ptr [0xb642058] edi
00f0e438 mov dword ptr [0xb64205c] 0x21
00f0e442 mov dword ptr [0xb642064] ebx
00f0e448 mov byte ptr [0xb642069] bl
00f0e44e mov eax dword ptr [esi + 0x478]
00f0e454 push ecx
00f0e455 add eax 0x28
00f0e458 push eax
00f0e459 push 0x11879b4
00f0e45e push 0xb642054
00f0e463 call 0x110d6a8
00f0e468 add esp 0x14
00f0e46b mov ecx edi
00f0e46d push 0x22
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
