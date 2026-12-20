# FUN_00fafb15 (0x1cfb15)

- Ticket: T-606
- RVA: `0x1cfb15` / VA: `0xfafb15`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 719 bytes, decoded 719 bytes, 203 instructions
- Body SHA256: `5232e8115efd274761d327d01ab103e4d6444713572ccf856179807ba21e3498`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1cfb15.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cfb15.txt`

<!-- procedure-contracts: 0x1cfb15 -->

## Observed static contract
- Direct callees observed: 0x1e93e1 (FUN_00fc93e1), 0x1bf1e2 (FUN_00f9f1e2), 0x1c60c5 (FUN_00fa60c5), 0x1ea9fc (FUN_00fca9fc), 0x1d32ae (FUN_00fb32ae), 0x10844 (FUN_00df0844), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (17 total): 0xd363e (KickPlayer), 0x13f68e (FUN_00f1f25a), 0x150991 (FUN_00f3094e), 0x1513b3 (FUN_00f30a23), 0x1545e4 (FUN_00f337c3), 0x1a1b11 (FUN_00f81966), 0x1be3ab (unnamed), 0x1be456 (FUN_00f9e3e9)
- Branch census: `{"calls_direct": 15, "calls_indirect": 1, "jumps_conditional": 21, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:57, push:34, call:16, cmp:15, lea:12, add:11, je:8, jmp:8, jne:8, test:7, xor:6, pop:6
- SSE/FPU mnemonics: none
- Stack memory operands: 28
- Image immediates referenced: 0x123c034, 0xfafb52, 0xfafdd0, 0xfafb8c, 0xfafdd0, 0xfafdd0, 0xfafdd0, 0xfafdd0

## Supported behavioral claims
A 203-instruction body over 719 retained bytes with 17 observed direct callers. Mnemonic profile: mov:57, push:34, call:16, cmp:15, lea:12, add:11, je:8, jmp:8, jne:8, test:7, xor:6, pop:6. Branch census: {"calls_direct": 15, "calls_indirect": 1, "jumps_conditional": 21, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0x1e93e1 (FUN_00fc93e1), 0x1bf1e2 (FUN_00f9f1e2), 0x1c60c5 (FUN_00fa60c5), 0x1ea9fc (FUN_00fca9fc), 0x1d32ae (FUN_00fb32ae), 0x10844 (FUN_00df0844). Direct callers (sample): 0xd363e (KickPlayer), 0x13f68e (FUN_00f1f25a), 0x150991 (FUN_00f3094e), 0x1513b3 (FUN_00f30a23), 0x1545e4 (FUN_00f337c3), 0x1a1b11 (FUN_00f81966). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cfb15; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 203 instructions)
```asm
00fafb15 push ebp
00fafb16 mov ebp esp
00fafb18 sub esp 0x124
00fafb1e mov eax dword ptr [0x123c034]
00fafb23 xor eax ebp
00fafb25 mov dword ptr [ebp - 4] eax
00fafb28 push ebx
00fafb29 push esi
00fafb2a xor al al
00fafb2c mov dword ptr [ebp - 0x120] edx
00fafb32 push edi
00fafb33 mov edi ecx
00fafb35 cmp byte ptr [0x129aa0d] al
00fafb3b je 0xfafb52
00fafb3d test edi edi
00fafb3f js 0xfafdd0
00fafb45 cmp edi dword ptr [0x129aa58]
00fafb4b jl 0xfafb8c
00fafb4d jmp 0xfafdd0
00fafb52 test edi edi
00fafb54 js 0xfafdd0
00fafb5a cmp edi dword ptr [0x129aa58]
00fafb60 jge 0xfafdd0
00fafb66 cmp dword ptr [ebp + 8] 1
00fafb6a jne 0xfafdd0
00fafb70 mov byte ptr [ebp - 0x111] 1
00fafb77 mov dword ptr [0x12a21e4] 0xa
00fafb81 call 0xfc93e1
00fafb86 mov al byte ptr [ebp - 0x111]
00fafb8c mov esi dword ptr [0x129aa54]
00fafb92 imul ebx edi 0xf70
00fafb98 mov dword ptr [ebp - 0x11c] ebx
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
