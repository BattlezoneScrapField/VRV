# FUN_00e1cbce (0x3cbce)

- Ticket: T-338
- RVA: `0x3cbce` / VA: `0xe1cbce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 112 bytes, decoded 112 bytes, 45 instructions
- Body SHA256: `c51d504cbfef4340cb0989adef11ceb559bfea574b2dd6df349deb8009e5c656`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x3cbce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3cbce.txt`

<!-- procedure-contracts: 0x3cbce -->

## Observed static contract
- Direct callees observed: 0x3cbb0 (FUN_00e1cbb0), 0xae50 (FUN_00deae50)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:11, push:8, call:3, cmp:3, pop:3, lea:2, test:2, je:2, jmp:2, xor:1, jne:1, jg:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe1cbb0, 0xe1cc1c, 0xe1cc02, 0xe1cbff, 0xe1cbf5, 0xe1cc17, 0xdeae50, 0xe1cc0c

## Supported behavioral claims
This body a 45-instruction body over 112 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:8, call:3, cmp:3, pop:3, lea:2, test:2, je:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x3cbb0 (FUN_00e1cbb0), 0xae50 (FUN_00deae50). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3cbce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00e1cbce push ebp
00e1cbcf mov ebp esp
00e1cbd1 push ecx
00e1cbd2 push ebx
00e1cbd3 push esi
00e1cbd4 mov eax ecx
00e1cbd6 xor ebx ebx
00e1cbd8 push edi
00e1cbd9 mov dword ptr [ebp - 4] eax
00e1cbdc mov edi 0x16bb864
00e1cbe1 push ebx
00e1cbe2 mov ecx eax
00e1cbe4 call 0xe1cbb0
00e1cbe9 lea eax [edi - 0x10]
00e1cbec test eax eax
00e1cbee je 0xe1cc1c
00e1cbf0 mov esi dword ptr [edi - 0xc]
00e1cbf3 jmp 0xe1cc02
00e1cbf5 test ecx ecx
00e1cbf7 je 0xe1cbff
00e1cbf9 mov eax dword ptr [ecx]
00e1cbfb push 1
00e1cbfd call dword ptr [eax]
00e1cbff mov esi dword ptr [esi + 4]
00e1cc02 mov ecx dword ptr [esi + 0xc]
00e1cc05 cmp ecx dword ptr [edi - 4]
00e1cc08 jne 0xe1cbf5
00e1cc0a jmp 0xe1cc17
00e1cc0c push dword ptr [edi - 0xc]
00e1cc0f lea ecx [edi - 0x10]
00e1cc12 call 0xdeae50
00e1cc17 cmp dword ptr [edi] 0
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
