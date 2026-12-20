# FUN_00ead61a (0xcd61a)

- Ticket: T-639
- RVA: `0xcd61a` / VA: `0xead61a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 129 bytes, decoded 129 bytes, 41 instructions
- Body SHA256: `7c136384018a5461c0f2125b1c05a01a1c7111ec54fb6bb1782139697a264b68`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-639-0xcd61a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd61a.txt`

<!-- procedure-contracts: 0xcd61a -->

## Observed static contract
- Direct callees observed: 0xbee7f (FUN_00e9ee7f), 0x182771 (FUN_00f62771), 0x1b3102 (FUN_00f93102)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:11, mov:11, call:3, and:3, pop:3, test:2, je:2, movzx:2, add:1, cmp:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe9ee7f, 0xead67e, 0xf62771, 0xead67c, 0xf93102, 0x123d730, 0xead699

## Supported behavioral claims
A 41-instruction body over 129 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:11, call:3, and:3, pop:3, test:2, je:2, movzx:2, add:1, cmp:1, jne:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xbee7f (FUN_00e9ee7f), 0x182771 (FUN_00f62771), 0x1b3102 (FUN_00f93102). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd61a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00ead61a push esi
00ead61b mov esi ecx
00ead61d call 0xe9ee7f
00ead622 mov ecx dword ptr [esi + 0x49c]
00ead628 test ecx ecx
00ead62a je 0xead67e
00ead62c push ebx
00ead62d push edi
00ead62e mov edi dword ptr [esi + 0x478]
00ead634 mov ebx dword ptr [edi + 0x45f0]
00ead63a push ebx
00ead63b push esi
00ead63c call 0xf62771
00ead641 test al al
00ead643 je 0xead67c
00ead645 movzx eax byte ptr [edi + 0x45f4]
00ead64c mov edx esi
00ead64e push eax
00ead64f movzx eax byte ptr [edi + 0x45f8]
00ead656 push eax
00ead657 mov eax dword ptr [esi + 0x2e0]
00ead65d push 2
00ead65f push ecx
00ead660 and dword ptr [esp] 0
00ead664 and eax 0xfffff
00ead669 mov ecx dword ptr [esi + 0x2e8]
00ead66f push ebx
00ead670 push eax
00ead671 and ecx 0xf
00ead674 call 0xf93102
00ead679 add esp 0x18
00ead67c pop edi
```

## Acceptance
The per-RVA result in [acceptance-t639.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t639.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-639` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
