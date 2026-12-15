# FUN_00df6bbd (0x16bbd)

- Ticket: T-332
- RVA: `0x16bbd` / VA: `0xdf6bbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 240 bytes, decoded 240 bytes, 89 instructions
- Body SHA256: `c9cee986d64fc89999919bedd99266fc301c4edfe0554f098ae3df1e3fffae53`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x16bbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16bbd.txt`

<!-- procedure-contracts: 0x16bbd -->

## Observed static contract
- Direct callees observed: 0x73a97 (__EH_prolog3_catch_GS), 0x16df8 (FUN_00df6df8), 0x16df8 (FUN_00df6df8), 0x739e4 (FUN_00e539e4)
- Direct callers observed (1 total): 0xfe1ec (FUN_00ede138)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 12, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:38, cmp:12, push:11, jmp:6, je:6, call:4, jne:4, jae:2, lea:2, and:1, setb:1, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x11194be, 0xe53a97, 0xdf6c0c, 0xdf6c03, 0xdf6c06, 0xdf6beb, 0xdf6c7d, 0xdf6c36

## Supported behavioral claims
This body a 89-instruction body over 240 retained bytes with 1 observed direct callers. Mnemonic profile: mov:38, cmp:12, push:11, jmp:6, je:6, call:4, jne:4, jae:2. Branch census: {"calls_direct": 4, "jumps_conditional": 12, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x73a97 (__EH_prolog3_catch_GS), 0x16df8 (FUN_00df6df8), 0x16df8 (FUN_00df6df8), 0x739e4 (FUN_00e539e4). Direct callers (sample): 0xfe1ec (FUN_00ede138). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16bbd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 89 instructions)
```asm
00df6bbd push 0x14
00df6bbf mov eax 0x11194be
00df6bc4 call 0xe53a97
00df6bc9 mov al byte ptr [ebp + 0x14]
00df6bcc mov cl 1
00df6bce and dword ptr [ebp - 4] 0
00df6bd2 mov ebx dword ptr [0x14b8270]
00df6bd8 mov edx ebx
00df6bda mov esi dword ptr [ebp + 8]
00df6bdd mov edi dword ptr [ebp + 0x10]
00df6be0 mov byte ptr [ebp - 0x1c] al
00df6be3 mov eax dword ptr [edx + 4]
00df6be6 mov byte ptr [ebp - 0x20] cl
00df6be9 jmp 0xdf6c0c
00df6beb mov ecx dword ptr [edi]
00df6bed mov edx eax
00df6bef cmp ecx dword ptr [eax + 0x10]
00df6bf2 mov ebx dword ptr [edi]
00df6bf4 setb cl
00df6bf7 mov byte ptr [ebp - 0x20] cl
00df6bfa cmp ebx dword ptr [eax + 0x10]
00df6bfd jae 0xdf6c03
00df6bff mov eax dword ptr [eax]
00df6c01 jmp 0xdf6c06
00df6c03 mov eax dword ptr [eax + 8]
00df6c06 mov ebx dword ptr [0x14b8270]
00df6c0c cmp byte ptr [eax + 0xd] 0
00df6c10 je 0xdf6beb
00df6c12 mov eax edx
00df6c14 test cl cl
00df6c16 je 0xdf6c7d
00df6c18 cmp edx dword ptr [ebx]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
