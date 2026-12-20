# FUN_00e28dea (0x48dea)

- Ticket: T-600
- RVA: `0x48dea` / VA: `0xe28dea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 2248 bytes, decoded 2248 bytes, 816 instructions
- Body SHA256: `b397aae1c2a4ee6c6baf15c0500f79893d101af27030e9dd97e25f99e7f52830`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-600-0x48dea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x48dea.txt`

<!-- procedure-contracts: 0x48dea -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2a1335 (FUN_010812bb)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:357, add:173, adc:140, mul:64, xor:61, push:9, pop:9, and:1, sub:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 229
- Image immediates referenced: none

## Supported behavioral claims
A 816-instruction body over 2248 retained bytes with 1 observed direct caller. Mnemonic profile: mov:357, add:173, adc:140, mul:64, xor:61, push:9, pop:9, and:1, sub:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2a1335 (FUN_010812bb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x48dea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 816 instructions)
```asm
00e28dea push ebp
00e28deb mov ebp esp
00e28ded and esp 0xfffffff8
00e28df0 sub esp 0x24
00e28df3 push ebx
00e28df4 mov ebx ecx
00e28df6 mov ecx dword ptr [ebp + 8]
00e28df9 push esi
00e28dfa push edi
00e28dfb mov edi edx
00e28dfd mov dword ptr [esp + 0x10] ebx
00e28e01 mov eax dword ptr [ebx]
00e28e03 mov dword ptr [esp + 0xc] edi
00e28e07 push 0
00e28e09 mul dword ptr [edi]
00e28e0b mov dword ptr [ecx] eax
00e28e0d mov esi edx
00e28e0f mov eax dword ptr [ebx + 4]
00e28e12 mul dword ptr [edi]
00e28e14 mov ecx eax
00e28e16 mov edi edx
00e28e18 mov eax dword ptr [ebx]
00e28e1a add ecx esi
00e28e1c mov edx dword ptr [esp + 0x10]
00e28e20 adc edi 0
00e28e23 mul dword ptr [edx + 4]
00e28e26 add eax ecx
00e28e28 mov esi edx
00e28e2a mov ecx dword ptr [ebp + 8]
00e28e2d adc esi 0
00e28e30 xor ebx ebx
00e28e32 add esi edi
```

## Acceptance
The per-RVA result in [acceptance-t600.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t600.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-600` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
