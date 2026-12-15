# FUN_00f71eed (0x191eed)

- Ticket: T-335
- RVA: `0x191eed` / VA: `0xf71eed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 717 bytes, decoded 717 bytes, 173 instructions
- Body SHA256: `4f9fb3d5f1763952bc171c6648f3072e783d265312f8f82b4b4a8bf47b120d3d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x191eed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x191eed.txt`

<!-- procedure-contracts: 0x191eed -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x117a5 (FUN_00df17a5), 0x117a5 (FUN_00df17a5), 0x32d6a8 (FUN_0110d6a8), 0x117a5 (FUN_00df17a5), 0x32d6a8 (FUN_0110d6a8), 0x1923ec (FUN_00f723ec), 0x16a37 (FUN_00df6a37)
- Direct callers observed (2 total): 0x191ec7 (FUN_00f71ec4), 0x192652 (FUN_00f7264b)
- Branch census: `{"calls_direct": 15, "calls_indirect": 1, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:54, push:33, call:16, lea:13, test:9, cmp:7, je:7, jne:6, movss:6, pop:4, jmp:3, and:3
- SSE/FPU mnemonics: movss
- Stack memory operands: 28
- Image immediates referenced: 0x1123943, 0xe53a29, 0xf71f4c, 0x123d730, 0x11a7c80, 0xdf17a5, 0xf71f7d, 0xf72053

## Supported behavioral claims
This body a 173-instruction body over 717 retained bytes with 2 observed direct callers. Mnemonic profile: mov:54, push:33, call:16, lea:13, test:9, cmp:7, je:7, jne:6. Branch census: {"calls_direct": 15, "calls_indirect": 1, "jumps_conditional": 16, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x117a5 (FUN_00df17a5), 0x117a5 (FUN_00df17a5), 0x32d6a8 (FUN_0110d6a8), 0x117a5 (FUN_00df17a5), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x191ec7 (FUN_00f71ec4), 0x192652 (FUN_00f7264b). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x191eed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 173 instructions)
```asm
00f71eed push 0x224
00f71ef2 mov eax 0x1123943
00f71ef7 call 0xe53a29
00f71efc mov ecx dword ptr [0x12a8e18]
00f71f02 mov esi dword ptr [0xb684bfc]
00f71f08 mov ebx dword ptr [0x126d8c4]
00f71f0e mov dword ptr [ebp - 0x224] ebx
00f71f14 mov eax dword ptr [ecx + 0x60]
00f71f17 mov dword ptr [0x126d980] eax
00f71f1c mov dword ptr [0xb65b6cc] esi
00f71f22 test esi esi
00f71f24 jne 0xf71f4c
00f71f26 push dword ptr [0x123d730]
00f71f2c lea eax [ebp - 0x214]
00f71f32 push dword ptr [ecx + 0x60]
00f71f35 push 0x11a7c80
00f71f3a push eax
00f71f3b call 0xdf17a5
00f71f40 mov dword ptr [0xb64205c] 0x177
00f71f4a jmp 0xf71f7d
00f71f4c mov eax dword ptr [0x13dc298]
00f71f51 test eax eax
00f71f53 jne 0xf72053
00f71f59 push dword ptr [0x123d730]
00f71f5f lea eax [ebp - 0x214]
00f71f65 push dword ptr [ecx + 0x60]
00f71f68 push 0x11a7d00
00f71f6d push eax
00f71f6e call 0xdf17a5
00f71f73 mov dword ptr [0xb64205c] 0x186
00f71f7d lea eax [ebp - 0x214]
00f71f83 mov dword ptr [0xb642058] 0x11a7cd4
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
