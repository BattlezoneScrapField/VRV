# FUN_00fbd35c (0x1dd35c)

- Ticket: T-587
- RVA: `0x1dd35c` / VA: `0xfbd35c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 142 bytes, decoded 142 bytes, 36 instructions
- Body SHA256: `b86e239daae3257eae0a9f5735881ed08f5890d0e0b3633a4171b5c5f86bc884`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-587-0x1dd35c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd35c.txt`

<!-- procedure-contracts: 0x1dd35c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1c3136 (FUN_00fa2cd0), 0x1db7fd (FUN_00fbb579)
- Branch census: `{"jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:4, pop:4, imul:3, movsd:2, mulsd:2, add:2, test:1, je:1, cmp:1, jb:1, movd:1
- SSE/FPU mnemonics: movsd, subsd
- Stack memory operands: 4
- Image immediates referenced: 0xfbd382, 0xfbd3e3, 0x11fd4e8

## Supported behavioral claims
A 36-instruction body over 142 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, push:4, pop:4, imul:3, movsd:2, mulsd:2, add:2, test:1, je:1, cmp:1, jb:1, movd:1. Branch census: {"jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c3136 (FUN_00fa2cd0), 0x1db7fd (FUN_00fbb579). SSE/FPU mnemonics: movsd, subsd. These are static observations from the retained linear decode of 0x1dd35c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00fbd35c push ebp
00fbd35d mov ebp esp
00fbd35f push ebx
00fbd360 mov ebx dword ptr [0x12a8e18]
00fbd366 push esi
00fbd367 mov esi dword ptr [0x129aa54]
00fbd36d push edi
00fbd36e imul edi dword ptr [ebp + 8] 0xf70
00fbd375 mov eax dword ptr [edi + esi + 0x60]
00fbd379 test eax eax
00fbd37b je 0xfbd382
00fbd37d cmp dword ptr [ebx + 0x78] eax
00fbd380 jb 0xfbd3e3
00fbd382 mov ecx dword ptr [ebp + 0xc]
00fbd385 movsd xmm1 qword ptr [ebx + 0x80]
00fbd38d mulsd xmm1 qword ptr [0x11fd4e8]
00fbd395 mov edx dword ptr [edi + esi + 0x210]
00fbd39c imul eax dword ptr [ebp + 8] 0x1ee
00fbd3a3 movd xmm0 ecx
00fbd3a7 cvtdq2pd xmm0 xmm0
00fbd3ab add eax edx
00fbd3ad mulsd xmm0 qword ptr [ebx + 0x20]
00fbd3b2 subsd xmm1 xmm0
00fbd3b6 movsd qword ptr [esi + eax*8 + 0x150] xmm1
00fbd3bf imul eax dword ptr [ebp + 8] 0x3dc
00fbd3c6 add eax edx
00fbd3c8 mov dword ptr [esi + eax*4 + 0x1d0] ecx
00fbd3cf lea eax [edx + 1]
00fbd3d2 and eax 0xf
00fbd3d5 inc dword ptr [edi + esi + 0x214]
00fbd3dc mov dword ptr [edi + esi + 0x210] eax
00fbd3e3 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t587.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t587.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-587` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
