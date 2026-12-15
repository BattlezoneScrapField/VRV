# FUN_00fceb8e (0x1eeb8e)

- Ticket: T-335
- RVA: `0x1eeb8e` / VA: `0xfceb8e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 106 bytes, decoded 106 bytes, 37 instructions
- Body SHA256: `45126881efc7aeb1f373a9749facc8a0c1fe42056098aec3bd7e1476ea5724c1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1eeb8e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eeb8e.txt`

<!-- procedure-contracts: 0x1eeb8e -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x33250b (FUN_0111250b)
- Direct callers observed (1 total): 0x1eea98 (FUN_00fce9fa)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:6, cmp:3, add:3, pop:3, call:2, test:2, jne:2, xor:1, je:1, ja:1, shl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xfcebc5, 0xfcebbf, 0xe5458d, 0xfcebf4, 0xfcebdf, 0x111250b, 0xfcebd3

## Supported behavioral claims
This body a 37-instruction body over 106 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, cmp:3, add:3, pop:3, call:2, test:2, jne:2. Branch census: {"calls_direct": 2, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x33250b (FUN_0111250b). Direct callers (sample): 0x1eea98 (FUN_00fce9fa). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eeb8e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00fceb8e push ebx
00fceb8f push esi
00fceb90 mov esi dword ptr [0x123d730]
00fceb96 xor ebx ebx
00fceb98 push edi
00fceb99 cmp dword ptr [0xb690d30] ebx
00fceb9f je 0xfcebc5
00fceba1 cmp esi 2
00fceba4 ja 0xfcebbf
00fceba6 mov eax esi
00fceba8 push 0x4000
00fcebad shl eax 0xe
00fcebb0 add eax 0xb684c00
00fcebb5 push ebx
00fcebb6 push eax
00fcebb7 call 0xe5458d
00fcebbc add esp 0xc
00fcebbf mov dword ptr [0xb690d30] ebx
00fcebc5 test esi esi
00fcebc7 jne 0xfcebf4
00fcebc9 mov esi ebx
00fcebcb mov edi dword ptr [esi + 0xb690c30]
00fcebd1 jmp 0xfcebdf
00fcebd3 mov ecx edi
00fcebd5 mov dword ptr [edi] ebx
00fcebd7 mov edi dword ptr [edi + 4]
00fcebda call 0x111250b
00fcebdf test edi edi
00fcebe1 jne 0xfcebd3
00fcebe3 mov dword ptr [esi + 0xb690c30] ebx
00fcebe9 add esi 4
00fcebec cmp esi 0x100
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
