# FUN_00fde7e5 (0x1fe7e5)

- Ticket: T-326
- RVA: `0x1fe7e5` / VA: `0xfde7e5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 35 instructions
- Body SHA256: `c36e813de047a1556e2112b7fd7288e7c55fcb9754ec54dd3ef980014af42444`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x1fe7e5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fe7e5.txt`

<!-- procedure-contracts: 0x1fe7e5 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1fb477 (FUN_00fdb477), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fe8b4 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125d03, 0xe539f5, 0xfdb477, 0x11b8ff4, 0xfde86e, 0x11b8fc0, 0x11a3380, 0x11b70f0

## Supported behavioral claims
This body a 35-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1fb477 (FUN_00fdb477), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fe8b4 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fe7e5; no runtime behavior is claimed.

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
00fde7e5 push 4
00fde7e7 mov eax 0x1125d03
00fde7ec call 0xe539f5
00fde7f1 mov esi ecx
00fde7f3 mov dword ptr [ebp - 0x10] esi
00fde7f6 push dword ptr [ebp + 8]
00fde7f9 call 0xfdb477
00fde7fe and dword ptr [ebp - 4] 0
00fde802 mov ecx 0x4e0
00fde807 mov eax dword ptr [0x12a23b0]
00fde80c mov dword ptr [esi] 0x11b8ff4
00fde812 cmp eax ecx
00fde814 jae 0xfde86e
00fde816 push eax
00fde817 mov edi 0x11b8fc0
00fde81c mov dword ptr [0xb642060] 0x11a3380
00fde826 mov dword ptr [0xb642058] edi
00fde82c mov dword ptr [0xb64205c] 0x1b
00fde836 mov dword ptr [0xb642064] 1
00fde840 mov byte ptr [0xb642069] 1
00fde847 mov eax dword ptr [esi + 0x4a0]
00fde84d push ecx
00fde84e add eax 0x28
00fde851 push eax
00fde852 push 0x11b70f0
00fde857 push 0xb642054
00fde85c call 0x110d6a8
00fde861 add esp 0x14
00fde864 mov ecx edi
00fde866 push 0x1c
00fde868 pop edx
00fde869 call 0x110d53a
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
