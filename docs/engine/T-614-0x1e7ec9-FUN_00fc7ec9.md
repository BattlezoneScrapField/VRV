# FUN_00fc7ec9 (0x1e7ec9)

- Ticket: T-614
- RVA: `0x1e7ec9` / VA: `0xfc7ec9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 62 bytes, decoded 62 bytes, 29 instructions
- Body SHA256: `8ef39ef187385b28349a5c7a7a0edb254b6fc7b7013ed1c612d6fac15601ae4a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-614-0x1e7ec9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7ec9.txt`

<!-- procedure-contracts: 0x1e7ec9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x2ea68 (unnamed), 0x1e814e (FUN_00fc7f07)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:10, movsd:4, push:3, lea:2, pop:2, xor:1, sub:1, cmp:1, jb:1, xorps:1, movlpd:1, leave:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 3
- Image immediates referenced: 0xfc7ede

## Supported behavioral claims
A 29-instruction body over 62 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, movsd:4, push:3, lea:2, pop:2, xor:1, sub:1, cmp:1, jb:1, xorps:1, movlpd:1, leave:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2ea68 (unnamed), 0x1e814e (FUN_00fc7f07). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1e7ec9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00fc7ec9 push ebp
00fc7eca mov ebp esp
00fc7ecc xor edx edx
00fc7ece sub esp 0x10
00fc7ed1 cmp dword ptr [ecx + 0x14] 0x10
00fc7ed5 mov eax ecx
00fc7ed7 mov dword ptr [ecx + 0x10] edx
00fc7eda jb 0xfc7ede
00fc7edc mov eax dword ptr [ecx]
00fc7ede push esi
00fc7edf push edi
00fc7ee0 mov byte ptr [eax] dl
00fc7ee2 lea edi [ecx + 0x18]
00fc7ee5 mov byte ptr [ebp - 0x10] dl
00fc7ee8 lea esi [ebp - 0x10]
00fc7eeb xorps xmm0 xmm0
00fc7eee mov dword ptr [ecx + 0x28] edx
00fc7ef1 movlpd qword ptr [ebp - 8] xmm0
00fc7ef6 movsd dword ptr es:[edi] dword ptr [esi]
00fc7ef7 mov dword ptr [ecx + 0x2c] edx
00fc7efa mov byte ptr [ecx + 0x34] dl
00fc7efd mov dword ptr [ecx + 0x30] edx
00fc7f00 movsd dword ptr es:[edi] dword ptr [esi]
00fc7f01 movsd dword ptr es:[edi] dword ptr [esi]
00fc7f02 movsd dword ptr es:[edi] dword ptr [esi]
00fc7f03 pop edi
00fc7f04 pop esi
00fc7f05 leave
00fc7f06 ret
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
