# FUN_00ffaac3 (0x21aac3)

- Ticket: T-321
- RVA: `0x21aac3` / VA: `0xffaac3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 17 instructions
- Body SHA256: `b0915d6c57029fb19616b6bce28d656376142e7f104714fe77cc0cdfa781ac52`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-321-0x21aac3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21aac3.txt`

<!-- procedure-contracts: 0x21aac3 -->

## Observed static contract
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (2 total): 0x192839 (FUN_00f727c4), 0x21b970 (FUN_00ffb531)
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:8, push:5, call:1, add:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11bd9e8, 0x1185e58, 0x11bda24, 0x110d6a8, 0x110d53a

## Supported behavioral claims
This body a 17-instruction body over 88 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, push:5, call:1, add:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x192839 (FUN_00f727c4), 0x21b970 (FUN_00ffb531). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21aac3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00ffaac3 push esi
00ffaac4 push dword ptr [0x16bb688]
00ffaaca mov esi 0x11bd9e8
00ffaacf mov dword ptr [0xb642060] 0x1185e58
00ffaad9 mov dword ptr [0xb642058] esi
00ffaadf mov dword ptr [0xb64205c] 0xb2
00ffaae9 mov dword ptr [0xb642064] 1
00ffaaf3 mov byte ptr [0xb642069] 1
00ffaafa push dword ptr [ecx]
00ffaafc push 0x11bda24
00ffab01 push 0xb642054
00ffab06 call 0x110d6a8
00ffab0b add esp 0x10
00ffab0e mov edx 0xb3
00ffab13 mov ecx esi
00ffab15 pop esi
00ffab16 jmp 0x110d53a
```

## Acceptance
The per-RVA result in [acceptance-t321.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t321.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-321` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
