# FUN_00fba3e9 (0x1da3e9)

- Ticket: T-607
- RVA: `0x1da3e9` / VA: `0xfba3e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 271 bytes, decoded 271 bytes, 70 instructions
- Body SHA256: `5f7c6f7db57e51b30c9ea23191eba9b669e20215d75dd9bd7c56b442eea852fa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1da3e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1da3e9.txt`

<!-- procedure-contracts: 0x1da3e9 -->

## Observed static contract
- Direct callees observed: 0x1bc428 (FUN_00f9c428), 0x1dd416 (FUN_00fbd416), 0x32d6a8 (FUN_0110d6a8), 0x1bc5ae (FUN_00f9c5ae)
- Direct callers observed (2 total): 0x1d9e81 (FUN_00fb9e1e), 0x1d9eb6 (FUN_00fb9e1e)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:24, push:12, cmp:6, call:4, add:4, xor:3, pop:3, stosd:2, jl:2, lea:1, imul:1, stosw:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf9c428, 0xfba482, 0xfba471, 0xfbd416, 0xfba45c, 0xfba4ee, 0xfba4ee, 0x1185e58

## Supported behavioral claims
A 70-instruction body over 271 retained bytes with 2 observed direct callers. Mnemonic profile: mov:24, push:12, cmp:6, call:4, add:4, xor:3, pop:3, stosd:2, jl:2, lea:1, imul:1, stosw:1. Branch census: {"calls_direct": 4, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x1bc428 (FUN_00f9c428), 0x1dd416 (FUN_00fbd416), 0x32d6a8 (FUN_0110d6a8), 0x1bc5ae (FUN_00f9c5ae). Direct callers (sample): 0x1d9e81 (FUN_00fb9e1e), 0x1d9eb6 (FUN_00fb9e1e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1da3e9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00fba3e9 push ebp
00fba3ea mov ebp esp
00fba3ec push ecx
00fba3ed push ebx
00fba3ee push esi
00fba3ef mov esi ecx
00fba3f1 xor ecx ecx
00fba3f3 push edi
00fba3f4 call 0xf9c428
00fba3f9 mov dword ptr [esi + 0x228] eax
00fba3ff lea edi [esi + 0x23d]
00fba405 xor ebx ebx
00fba407 mov byte ptr [eax + 4] bl
00fba40a imul eax dword ptr [esi + 0x200] 0xcc
00fba414 mov dword ptr [esi + 0x22c] 5
00fba41e add eax dword ptr [esi + 0x1f4]
00fba424 mov dword ptr [esi + 0x230] eax
00fba42a xor eax eax
00fba42c stosd dword ptr es:[edi] eax
00fba42d stosd dword ptr es:[edi] eax
00fba42e stosw word ptr es:[edi] ax
00fba430 mov dword ptr [esi + 0x238] 0xfffffc22
00fba43a mov byte ptr [esi + 0x23c] 0xfb
00fba441 mov eax dword ptr [0x12a8e18]
00fba446 mov edi dword ptr [eax + 0x64]
00fba449 cmp dword ptr [0x129aa58] ecx
00fba44f jle 0xfba482
00fba451 mov eax dword ptr [0x129aa54]
00fba456 add eax 0xc
00fba459 mov dword ptr [ebp - 4] eax
00fba45c cmp dword ptr [eax] 5
00fba45f jne 0xfba471
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
