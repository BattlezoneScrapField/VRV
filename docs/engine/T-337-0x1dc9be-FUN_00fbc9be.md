# FUN_00fbc9be (0x1dc9be)

- Ticket: T-337
- RVA: `0x1dc9be` / VA: `0xfbc9be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 30 instructions
- Body SHA256: `3cd396eca37875d5a52aaf4c5606067cd6b9c269976a41103a0077c38249ec76`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dc9be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dc9be.txt`

<!-- procedure-contracts: 0x1dc9be -->

## Observed static contract
- Direct callees observed: 0x1e0590 (FUN_00fc0590)
- Direct callers observed (1 total): 0x1d37cc (FUN_00fb37a7)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:4, imul:4, add:4, pop:4, cmp:1, jl:1, and:1, lea:1, call:1, test:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfbca0c, 0xfc0590, 0xfbca0c

## Supported behavioral claims
This body a 30-instruction body over 85 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:4, imul:4, add:4, pop:4, cmp:1, jl:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1e0590 (FUN_00fc0590). Direct callers (sample): 0x1d37cc (FUN_00fb37a7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dc9be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00fbc9be push ebp
00fbc9bf mov ebp esp
00fbc9c1 mov edx dword ptr [ebp + 0xc]
00fbc9c4 push ebx
00fbc9c5 push esi
00fbc9c6 mov esi dword ptr [ecx + 0x1f0]
00fbc9cc push edi
00fbc9cd mov edi dword ptr [ebp + 8]
00fbc9d0 imul ebx edi 0x3e010
00fbc9d6 cmp edx dword ptr [esi + ebx]
00fbc9d9 jl 0xfbca0c
00fbc9db and edx 0x1ff
00fbc9e1 lea ecx [ebx + 0x10]
00fbc9e4 imul eax edx 0x1f0
00fbc9ea add eax esi
00fbc9ec add ecx eax
00fbc9ee call 0xfc0590
00fbc9f3 test al al
00fbc9f5 je 0xfbca0c
00fbc9f7 imul eax edi 0xf804
00fbc9fd imul ecx edx 0x7c
00fbca00 add eax dword ptr [ebp + 0x14]
00fbca03 add ecx eax
00fbca05 mov eax dword ptr [ebp + 0x10]
00fbca08 mov dword ptr [esi + ecx*4 + 0x2c] eax
00fbca0c pop edi
00fbca0d pop esi
00fbca0e pop ebx
00fbca0f pop ebp
00fbca10 ret 0x10
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
