# FUN_00e45bba (0x65bba)

- Ticket: T-614
- RVA: `0x65bba` / VA: `0xe45bba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 34 instructions
- Body SHA256: `80086b1fd91e85111e91b2fb4c6cc9561fde9e0ef08087168c0f0ae7d72c723e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-614-0x65bba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x65bba.txt`

<!-- procedure-contracts: 0x65bba -->

## Observed static contract
- Direct callees observed: 0x25ef6 (FUN_00e05ef6), 0x68086 (FUN_00e48086)
- Direct callers observed (1 total): 0x65c7c (FUN_00e45c04)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:15, push:7, movsd:3, pop:3, call:2, sub:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 8
- Image immediates referenced: 0xe05ef6, 0xe48086

## Supported behavioral claims
A 34-instruction body over 74 retained bytes with 1 observed direct caller. Mnemonic profile: mov:15, push:7, movsd:3, pop:3, call:2, sub:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x25ef6 (FUN_00e05ef6), 0x68086 (FUN_00e48086). Direct callers (sample): 0x65c7c (FUN_00e45c04). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x65bba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00e45bba push ebp
00e45bbb mov ebp esp
00e45bbd sub esp 0xc
00e45bc0 mov eax dword ptr [ebp + 8]
00e45bc3 mov edx ecx
00e45bc5 push ebx
00e45bc6 push esi
00e45bc7 push edi
00e45bc8 mov ecx dword ptr [eax + 4]
00e45bcb push ecx
00e45bcc mov dword ptr [ebp - 0xc] ecx
00e45bcf mov ecx edx
00e45bd1 push eax
00e45bd2 mov dword ptr [ebp - 4] edx
00e45bd5 mov dword ptr [ebp - 8] eax
00e45bd8 call 0xe05ef6
00e45bdd mov esi dword ptr [ebp + 0xc]
00e45be0 mov ebx eax
00e45be2 mov ecx dword ptr [ebp - 4]
00e45be5 push 1
00e45be7 lea edi [ebx + 8]
00e45bea movsd dword ptr es:[edi] dword ptr [esi]
00e45beb movsd dword ptr es:[edi] dword ptr [esi]
00e45bec movsd dword ptr es:[edi] dword ptr [esi]
00e45bed call 0xe48086
00e45bf2 mov eax dword ptr [ebp - 8]
00e45bf5 pop edi
00e45bf6 pop esi
00e45bf7 mov dword ptr [eax + 4] ebx
00e45bfa mov eax dword ptr [ebp - 0xc]
00e45bfd mov dword ptr [eax] ebx
00e45bff pop ebx
```

## Acceptance
The per-RVA result in [acceptance-t614.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t614.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-614` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
