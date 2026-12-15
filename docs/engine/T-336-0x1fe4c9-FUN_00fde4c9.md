# FUN_00fde4c9 (0x1fe4c9)

- Ticket: T-336
- RVA: `0x1fe4c9` / VA: `0xfde4c9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 35 instructions
- Body SHA256: `441e7c3d6f5c9c815bc6c1572afd5875b3ad4463521e9fa94fa4706fcc8b4485`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1fe4c9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fe4c9.txt`

<!-- procedure-contracts: 0x1fe4c9 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x20111e (FUN_00fe111e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fe598 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125c6f, 0xe539f5, 0xfe111e, 0x11b8e18, 0xfde552, 0x11b8de8, 0x11a3380, 0x11b70f0

## Supported behavioral claims
This body a 35-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x20111e (FUN_00fe111e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fe598 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fe4c9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00fde4c9 push 4
00fde4cb mov eax 0x1125c6f
00fde4d0 call 0xe539f5
00fde4d5 mov esi ecx
00fde4d7 mov dword ptr [ebp - 0x10] esi
00fde4da push dword ptr [ebp + 8]
00fde4dd call 0xfe111e
00fde4e2 and dword ptr [ebp - 4] 0
00fde4e6 mov ecx 0x4c0
00fde4eb mov eax dword ptr [0x12a23b0]
00fde4f0 mov dword ptr [esi] 0x11b8e18
00fde4f6 cmp eax ecx
00fde4f8 jae 0xfde552
00fde4fa push eax
00fde4fb mov edi 0x11b8de8
00fde500 mov dword ptr [0xb642060] 0x11a3380
00fde50a mov dword ptr [0xb642058] edi
00fde510 mov dword ptr [0xb64205c] 0x17
00fde51a mov dword ptr [0xb642064] 1
00fde524 mov byte ptr [0xb642069] 1
00fde52b mov eax dword ptr [esi + 0x4a0]
00fde531 push ecx
00fde532 add eax 0x28
00fde535 push eax
00fde536 push 0x11b70f0
00fde53b push 0xb642054
00fde540 call 0x110d6a8
00fde545 add esp 0x14
00fde548 mov ecx edi
00fde54a push 0x18
00fde54c pop edx
00fde54d call 0x110d53a
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
