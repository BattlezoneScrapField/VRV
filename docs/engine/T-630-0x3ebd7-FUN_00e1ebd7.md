# FUN_00e1ebd7 (0x3ebd7)

- Ticket: T-630
- RVA: `0x3ebd7` / VA: `0xe1ebd7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 169 bytes, decoded 169 bytes, 79 instructions
- Body SHA256: `66cb3047c61062eb3a62e0716475f88064ced80089e7af6a46d99c0edaa73bd6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-630-0x3ebd7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3ebd7.txt`

<!-- procedure-contracts: 0x3ebd7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x3e06c (FUN_00e1e03d)
- Branch census: `{"jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:21, movsd:18, add:6, shl:5, push:4, lea:4, cmp:3, pop:3, inc:2, sar:2, comisd:2, sub:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 9
- Image immediates referenced: 0xe1ec6a, 0xe1ec44, 0xe1ec44, 0xe1ec6a, 0xe1ec22

## Supported behavioral claims
A 79-instruction body over 169 retained bytes with 1 observed direct caller. Mnemonic profile: mov:21, movsd:18, add:6, shl:5, push:4, lea:4, cmp:3, pop:3, inc:2, sar:2, comisd:2, sub:1. Branch census: {"jumps_conditional": 5, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x3e06c (FUN_00e1e03d). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x3ebd7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 79 instructions)
```asm
00e1ebd7 push ebp
00e1ebd8 mov ebp esp
00e1ebda sub esp 0x20
00e1ebdd mov eax dword ptr [ecx + 0x10]
00e1ebe0 push ebx
00e1ebe1 mov ebx dword ptr [ebp + 8]
00e1ebe4 push esi
00e1ebe5 mov esi dword ptr [ecx + 4]
00e1ebe8 inc ebx
00e1ebe9 shl esi 4
00e1ebec mov edx ebx
00e1ebee add esi eax
00e1ebf0 shl edx 4
00e1ebf3 push edi
00e1ebf4 mov dword ptr [ebp - 8] ecx
00e1ebf7 lea edi [edx + eax]
00e1ebfa movsd dword ptr es:[edi] dword ptr [esi]
00e1ebfb movsd dword ptr es:[edi] dword ptr [esi]
00e1ebfc movsd dword ptr es:[edi] dword ptr [esi]
00e1ebfd movsd dword ptr es:[edi] dword ptr [esi]
00e1ebfe mov esi dword ptr [ecx + 0x10]
00e1ec01 lea edi [ebp - 0x1c]
00e1ec04 mov eax dword ptr [ecx + 4]
00e1ec07 add esi edx
00e1ec09 dec eax
00e1ec0a mov dword ptr [ecx + 4] eax
00e1ec0d mov dword ptr [ebp + 8] eax
00e1ec10 movsd dword ptr es:[edi] dword ptr [esi]
00e1ec11 sar eax 1
00e1ec13 movsd dword ptr es:[edi] dword ptr [esi]
00e1ec14 movsd dword ptr es:[edi] dword ptr [esi]
00e1ec15 movsd dword ptr es:[edi] dword ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t630.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t630.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-630` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
