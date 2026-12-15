# FUN_00dec6f7 (0xc6f7)

- Ticket: T-562
- RVA: `0xc6f7` / VA: `0xdec6f7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 179 bytes, decoded 179 bytes, 76 instructions
- Body SHA256: `1b46b07c5025992a8140b01108f097736095c431495ff2bb12b6095380599d88`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-562-0xc6f7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc6f7.txt`

<!-- procedure-contracts: 0xc6f7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xc56d (FUN_00dec528), 0xc5db (FUN_00dec58e)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 8, "returns": 1}`
- Mnemonic profile: mov:29, push:10, lea:7, pop:7, cmp:5, test:3, sar:2, jge:2, call:2, je:2, jl:2, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0xdec74d, 0xdec730, 0xdec717, 0xdec768, 0xdec768, 0xdec796, 0xdec796, 0xdec76c

## Supported behavioral claims
A 76-instruction body over 179 retained bytes with 2 observed direct callers. Mnemonic profile: mov:29, push:10, lea:7, pop:7, cmp:5, test:3, sar:2, jge:2, call:2, je:2, jl:2, jne:2. Branch census: {"calls_indirect": 2, "jumps_conditional": 8, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xc56d (FUN_00dec528), 0xc5db (FUN_00dec58e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc6f7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 76 instructions)
```asm
00dec6f7 push ebp
00dec6f8 mov ebp esp
00dec6fa push ecx
00dec6fb push ecx
00dec6fc push ebx
00dec6fd push esi
00dec6fe push edi
00dec6ff mov edi ecx
00dec701 mov dword ptr [ebp - 4] edx
00dec704 mov ecx dword ptr [ebp + 8]
00dec707 mov esi edx
00dec709 mov ebx esi
00dec70b lea eax [ecx - 1]
00dec70e sar eax 1
00dec710 mov dword ptr [ebp - 8] eax
00dec713 cmp esi eax
00dec715 jge 0xdec74d
00dec717 lea ebx [ebx*2 + 2]
00dec71e lea ecx [edi + ebx*8]
00dec721 lea eax [ecx - 8]
00dec724 push eax
00dec725 push ecx
00dec726 call dword ptr [ebp + 0x10]
00dec729 pop ecx
00dec72a pop ecx
00dec72b test al al
00dec72d je 0xdec730
00dec72f dec ebx
00dec730 mov eax dword ptr [edi + ebx*8]
00dec733 mov dword ptr [edi + esi*8] eax
00dec736 mov eax dword ptr [edi + ebx*8 + 4]
00dec73a mov dword ptr [edi + esi*8 + 4] eax
```

## Acceptance
The per-RVA result in [acceptance-t562.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t562.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-562` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
