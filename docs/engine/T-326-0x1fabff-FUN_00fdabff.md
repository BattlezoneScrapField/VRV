# FUN_00fdabff (0x1fabff)

- Ticket: T-326
- RVA: `0x1fabff` / VA: `0xfdabff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 216 bytes, decoded 216 bytes, 50 instructions
- Body SHA256: `78ed1303a770ce99595e5e08b5f5fcb0e4d293cf303293e0e15987b0daa1be19`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x1fabff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fabff.txt`

<!-- procedure-contracts: 0x1fabff -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x735f8 (`eh_vector_constructor_iterator'), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fad3d (unnamed)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:22, push:13, call:6, add:2, lea:1, xor:1, cmp:1, jae:1, pop:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x11258f7, 0xe539f5, 0xfe3e5e, 0x100f2ce, 0xdf05dd, 0x11b82e4, 0xe535f8, 0xfdaca7

## Supported behavioral claims
This body a 50-instruction body over 216 retained bytes with 1 observed direct callers. Mnemonic profile: mov:22, push:13, call:6, add:2, lea:1, xor:1, cmp:1, jae:1. Branch census: {"calls_direct": 6, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x735f8 (`eh_vector_constructor_iterator'), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fad3d (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fabff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 50 instructions)
```asm
00fdabff push 4
00fdac01 mov eax 0x11258f7
00fdac06 call 0xe539f5
00fdac0b mov esi ecx
00fdac0d mov dword ptr [ebp - 0x10] esi
00fdac10 push dword ptr [ebp + 8]
00fdac13 call 0xfe3e5e
00fdac18 push 0x100f2ce
00fdac1d push 0xdf05dd
00fdac22 push 2
00fdac24 push 4
00fdac26 lea eax [esi + 0x4bc]
00fdac2c xor ebx ebx
00fdac2e mov dword ptr [ebp - 4] ebx
00fdac31 push eax
00fdac32 mov dword ptr [esi] 0x11b82e4
00fdac38 call 0xe535f8
00fdac3d mov byte ptr [ebp - 4] 1
00fdac41 mov ecx 0x4d0
00fdac46 mov eax dword ptr [0x12a23b0]
00fdac4b cmp eax ecx
00fdac4d jae 0xfdaca7
00fdac4f push eax
00fdac50 mov edi 0x11b828c
00fdac55 mov dword ptr [0xb642060] 0x1191c2c
00fdac5f mov dword ptr [0xb642058] edi
00fdac65 mov dword ptr [0xb64205c] 0x19
00fdac6f mov dword ptr [0xb642064] 1
00fdac79 mov byte ptr [0xb642069] 1
00fdac80 mov eax dword ptr [esi + 0x4a0]
00fdac86 push ecx
00fdac87 add eax 0x28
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
