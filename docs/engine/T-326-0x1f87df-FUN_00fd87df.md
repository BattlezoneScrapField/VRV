# FUN_00fd87df (0x1f87df)

- Ticket: T-326
- RVA: `0x1f87df` / VA: `0xfd87df`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 179 bytes, decoded 179 bytes, 40 instructions
- Body SHA256: `b3b1625cc3a06d377fc4a280d625e1f24dd97ac1aa05069ce02ba78c860f83bc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x1f87df.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f87df.txt`

<!-- procedure-contracts: 0x1f87df -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1f88f6 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:19, push:8, call:5, and:2, add:2, cmp:1, jae:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x11255b7, 0xe539f5, 0xfe3e5e, 0x11b7968, 0xfd886e, 0x11b791c, 0x11b7948, 0x11b70f0

## Supported behavioral claims
This body a 40-instruction body over 179 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:8, call:5, and:2, add:2, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1f88f6 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f87df; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00fd87df push 4
00fd87e1 mov eax 0x11255b7
00fd87e6 call 0xe539f5
00fd87eb mov esi ecx
00fd87ed mov dword ptr [ebp - 0x10] esi
00fd87f0 push dword ptr [ebp + 8]
00fd87f3 call 0xfe3e5e
00fd87f8 and dword ptr [ebp - 4] 0
00fd87fc mov ecx 0x4c0
00fd8801 mov eax dword ptr [0x12a23b0]
00fd8806 mov edi dword ptr [esi + 0x4a0]
00fd880c mov dword ptr [esi] 0x11b7968
00fd8812 cmp eax ecx
00fd8814 jae 0xfd886e
00fd8816 push eax
00fd8817 mov ebx 0x11b791c
00fd881c mov dword ptr [0xb642060] 0x11b7948
00fd8826 mov dword ptr [0xb642058] ebx
00fd882c mov dword ptr [0xb64205c] 0x1e
00fd8836 mov dword ptr [0xb642064] 1
00fd8840 mov byte ptr [0xb642069] 1
00fd8847 mov eax dword ptr [esi + 0x4a0]
00fd884d push ecx
00fd884e add eax 0x28
00fd8851 push eax
00fd8852 push 0x11b70f0
00fd8857 push 0xb642054
00fd885c call 0x110d6a8
00fd8861 add esp 0x14
00fd8864 mov ecx ebx
00fd8866 push 0x1f
00fd8868 pop edx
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
