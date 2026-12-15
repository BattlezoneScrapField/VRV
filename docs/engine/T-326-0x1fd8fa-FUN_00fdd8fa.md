# FUN_00fdd8fa (0x1fd8fa)

- Ticket: T-326
- RVA: `0x1fd8fa` / VA: `0xfdd8fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 35 instructions
- Body SHA256: `09202ca43ec906612159274cf8960d9c5d8e194235dfcf10bf90ae6c3d31d434`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x1fd8fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fd8fa.txt`

<!-- procedure-contracts: 0x1fd8fa -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1f6c97 (FUN_00fd6c97), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1fd9c9 (unnamed), 0x1fefd1 (FUN_00fdefbc)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125b47, 0xe539f5, 0xfd6c97, 0x11b8a5c, 0xfdd983, 0x11b8a30, 0x1191c2c, 0x11b70f0

## Supported behavioral claims
This body a 35-instruction body over 147 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1f6c97 (FUN_00fd6c97), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fd9c9 (unnamed), 0x1fefd1 (FUN_00fdefbc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fd8fa; no runtime behavior is claimed.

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
00fdd8fa push 4
00fdd8fc mov eax 0x1125b47
00fdd901 call 0xe539f5
00fdd906 mov esi ecx
00fdd908 mov dword ptr [ebp - 0x10] esi
00fdd90b push dword ptr [ebp + 8]
00fdd90e call 0xfd6c97
00fdd913 and dword ptr [ebp - 4] 0
00fdd917 mov ecx 0x4d0
00fdd91c mov eax dword ptr [0x12a23b0]
00fdd921 mov dword ptr [esi] 0x11b8a5c
00fdd927 cmp eax ecx
00fdd929 jae 0xfdd983
00fdd92b push eax
00fdd92c mov edi 0x11b8a30
00fdd931 mov dword ptr [0xb642060] 0x1191c2c
00fdd93b mov dword ptr [0xb642058] edi
00fdd941 mov dword ptr [0xb64205c] 0x17
00fdd94b mov dword ptr [0xb642064] 1
00fdd955 mov byte ptr [0xb642069] 1
00fdd95c mov eax dword ptr [esi + 0x4a0]
00fdd962 push ecx
00fdd963 add eax 0x28
00fdd966 push eax
00fdd967 push 0x11b70f0
00fdd96c push 0xb642054
00fdd971 call 0x110d6a8
00fdd976 add esp 0x14
00fdd979 mov ecx edi
00fdd97b push 0x18
00fdd97d pop edx
00fdd97e call 0x110d53a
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
