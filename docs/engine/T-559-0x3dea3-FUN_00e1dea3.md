# FUN_00e1dea3 (0x3dea3)

- Ticket: T-559
- RVA: `0x3dea3` / VA: `0xe1dea3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 24 instructions
- Body SHA256: `03702080886856a57294226a148facee9dde14f6be7ece1b3131486a21ece132`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-559-0x3dea3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3dea3.txt`

<!-- procedure-contracts: 0x3dea3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x2517d8 (FUN_01031677), 0x2517e6 (FUN_01031677), 0x2518a4 (FUN_01031677)
- Branch census: `{"returns": 1}`
- Mnemonic profile: sub:6, push:3, mov:3, pop:3, lea:3, shr:2, cmovs:2, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 24-instruction body over 67 retained bytes with 3 observed direct callers. Mnemonic profile: sub:6, push:3, mov:3, pop:3, lea:3, shr:2, cmovs:2, xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2517d8 (FUN_01031677), 0x2517e6 (FUN_01031677), 0x2518a4 (FUN_01031677). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3dea3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00e1dea3 push esi
00e1dea4 mov esi ecx
00e1dea6 sub ecx dword ptr [0x12faccc]
00e1deac sub esi dword ptr [0x12facc4]
00e1deb2 push edi
00e1deb3 shr esi 0x1f
00e1deb6 sub ecx 1
00e1deb9 push 1
00e1debb pop edi
00e1debc mov eax esi
00e1debe mov ecx edx
00e1dec0 cmovs eax edi
00e1dec3 sub ecx dword ptr [0x12facc8]
00e1dec9 sub edx dword ptr [0x12facd0]
00e1decf shr ecx 0x1f
00e1ded2 sub edx edi
00e1ded4 lea eax [eax + esi*2]
00e1ded7 lea eax [ecx + eax*2]
00e1deda cmovs ecx edi
00e1dedd pop edi
00e1dede pop esi
00e1dedf lea eax [ecx + eax*2]
00e1dee2 xor eax 5
00e1dee5 ret
```

## Acceptance
The per-RVA result in [acceptance-t559.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t559.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-559` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
