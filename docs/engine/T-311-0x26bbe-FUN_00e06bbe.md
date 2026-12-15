# FUN_00e06bbe (0x26bbe)

- Ticket: T-311
- RVA: `0x26bbe` / VA: `0xe06bbe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 452 bytes, decoded 452 bytes, 172 instructions
- Body SHA256: `a784fe557d2205c577eb8a85923c17d2e230c800dc06c1e0d436ffd9eb7b54fa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x26bbe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x26bbe.txt`

<!-- procedure-contracts: 0x26bbe -->

## Observed static contract
- Direct callees observed: 0x26b57 (FUN_00e06b57), 0x26b57 (FUN_00e06b57), 0x26973 (FUN_00e06973), 0x26973 (FUN_00e06973), 0x2620a (FUN_00e0620a), 0x26973 (FUN_00e06973), 0x26973 (FUN_00e06973), 0x26973 (FUN_00e06973)
- Direct callers observed (8 total): 0x20a4ef (FUN_00fea43f), 0x20aa7f (FUN_00fea53b), 0x20b2ca (FUN_00feb083), 0x20b2fe (FUN_00feb083), 0x20b335 (FUN_00feb083), 0x20b375 (FUN_00feb083), 0x20b3b5 (FUN_00feb083), 0x21f75a (FUN_00fff53a)
- Branch census: `{"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 24, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:62, push:21, cmp:19, je:16, call:12, pop:9, lea:6, jmp:6, test:5, jne:5, and:4, jns:3
- SSE/FPU mnemonics: none
- Stack memory operands: 30
- Image immediates referenced: 0xe06d79, 0xe06b57, 0xe06c1a, 0x11337f8, 0xe06c21, 0xe06d79, 0xe06d01, 0xe06b57

## Supported behavioral claims
This body a 172-instruction body over 452 retained bytes with 8 observed direct callers. Mnemonic profile: mov:62, push:21, cmp:19, je:16, call:12, pop:9, lea:6, jmp:6. Branch census: {"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 24, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x26b57 (FUN_00e06b57), 0x26b57 (FUN_00e06b57), 0x26973 (FUN_00e06973), 0x26973 (FUN_00e06973), 0x2620a (FUN_00e0620a), 0x26973 (FUN_00e06973). Direct callers (sample): 0x20a4ef (FUN_00fea43f), 0x20aa7f (FUN_00fea53b), 0x20b2ca (FUN_00feb083), 0x20b2fe (FUN_00feb083), 0x20b335 (FUN_00feb083), 0x20b375 (FUN_00feb083). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x26bbe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 172 instructions)
```asm
00e06bbe push ebp
00e06bbf mov ebp esp
00e06bc1 sub esp 0x24
00e06bc4 push ebx
00e06bc5 push esi
00e06bc6 mov esi dword ptr [ebp + 8]
00e06bc9 mov eax ecx
00e06bcb mov ecx dword ptr [ebp + 0xc]
00e06bce mov dword ptr [ebp - 0xc] eax
00e06bd1 mov dword ptr [ebp - 4] ecx
00e06bd4 push edi
00e06bd5 test esi esi
00e06bd7 je 0xe06d79
00e06bdd and dword ptr [ebp - 0x18] 0
00e06be1 lea ebx [eax + 0xc]
00e06be4 and dword ptr [ebp - 0x14] 0
00e06be8 lea eax [ebp - 0x1c]
00e06beb push eax
00e06bec mov ecx ebx
00e06bee mov dword ptr [ebp - 0x1c] esi
00e06bf1 mov dword ptr [ebp - 0x20] ebx
00e06bf4 call 0xe06b57
00e06bf9 mov ecx dword ptr [ebx]
00e06bfb mov edi eax
00e06bfd mov dword ptr [ebp - 8] edi
00e06c00 mov eax ecx
00e06c02 cmp edi ecx
00e06c04 je 0xe06c1a
00e06c06 push dword ptr [edi + 0x10]
00e06c09 push esi
00e06c0a call dword ptr [0x11337f8]
00e06c10 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
