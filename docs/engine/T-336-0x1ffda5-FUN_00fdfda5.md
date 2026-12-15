# FUN_00fdfda5 (0x1ffda5)

- Ticket: T-336
- RVA: `0x1ffda5` / VA: `0xfdfda5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 221 bytes, decoded 221 bytes, 47 instructions
- Body SHA256: `bbdeb4043d5b3c8f0d632910fcb61e1744b0bf5c876e7d17d392597ec78d2c9f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1ffda5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ffda5.txt`

<!-- procedure-contracts: 0x1ffda5 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1ffee6 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:19, push:8, call:5, and:5, add:2, cmp:1, jae:1, pop:1, movd:1, cvtdq2ps:1, mulss:1, movss:1
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 3
- Image immediates referenced: 0x1125e2b, 0xe539f5, 0xfe3e5e, 0x11b93b4, 0xfdfe2f, 0x11b9380, 0x1185e58, 0x11b70f0

## Supported behavioral claims
This body a 47-instruction body over 221 retained bytes with 1 observed direct callers. Mnemonic profile: mov:19, push:8, call:5, and:5, add:2, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x203e5e (FUN_00fe3e5e), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x1ffee6 (unnamed). SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0x1ffda5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00fdfda5 push 4
00fdfda7 mov eax 0x1125e2b
00fdfdac call 0xe539f5
00fdfdb1 mov esi ecx
00fdfdb3 mov dword ptr [ebp - 0x10] esi
00fdfdb6 mov edi dword ptr [ebp + 8]
00fdfdb9 push edi
00fdfdba call 0xfe3e5e
00fdfdbf and dword ptr [ebp - 4] 0
00fdfdc3 mov ecx 0x4d0
00fdfdc8 mov eax dword ptr [0x12a23b0]
00fdfdcd mov dword ptr [esi] 0x11b93b4
00fdfdd3 cmp eax ecx
00fdfdd5 jae 0xfdfe2f
00fdfdd7 push eax
00fdfdd8 mov ebx 0x11b9380
00fdfddd mov dword ptr [0xb642060] 0x1185e58
00fdfde7 mov dword ptr [0xb642058] ebx
00fdfded mov dword ptr [0xb64205c] 0x1a
00fdfdf7 mov dword ptr [0xb642064] 1
00fdfe01 mov byte ptr [0xb642069] 1
00fdfe08 mov eax dword ptr [esi + 0x4a0]
00fdfe0e push ecx
00fdfe0f add eax 0x28
00fdfe12 push eax
00fdfe13 push 0x11b70f0
00fdfe18 push 0xb642054
00fdfe1d call 0x110d6a8
00fdfe22 add esp 0x14
00fdfe25 mov ecx ebx
00fdfe27 push 0x1b
00fdfe29 pop edx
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
