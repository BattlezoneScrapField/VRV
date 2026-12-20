# FUN_00e8fea4 (0xafea4)

- Ticket: T-602
- RVA: `0xafea4` / VA: `0xe8fea4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 298 bytes, decoded 298 bytes, 62 instructions
- Body SHA256: `fd914b577f5510a20f2d5b3db46ec473df39ca6cbc0d49b0f0ad1b63251a7a13`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xafea4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xafea4.txt`

<!-- procedure-contracts: 0xafea4 -->

## Observed static contract
- Direct callees observed: 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat)
- Direct callers observed (3 total): 0xb10e8 (FUN_00e90e04), 0xb10fe (FUN_00e90e04), 0xb1195 (FUN_00e90e04)
- Branch census: `{"calls_direct": 16, "returns": 1}`
- Mnemonic profile: call:16, mov:13, fstp:13, push:11, lea:3, add:3, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 12
- Image immediates referenced: 0x11870dc, 0xe7f8cd, 0x11870f0, 0xe7f8cd, 0x1187104, 0xe7f8cd, 0x1187118, 0xe7f8cd

## Supported behavioral claims
A 62-instruction body over 298 retained bytes with 3 observed direct callers. Mnemonic profile: call:16, mov:13, fstp:13, push:11, lea:3, add:3, pop:2, ret:1. Branch census: {"calls_direct": 16, "returns": 1}. Resolved callees (sample): 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat), 0x9f8cd (IFace_GetFloat). Direct callers (sample): 0xb10e8 (FUN_00e90e04), 0xb10fe (FUN_00e90e04), 0xb1195 (FUN_00e90e04). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xafea4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
00e8fea4 push esi
00e8fea5 push 0x11870dc
00e8feaa mov esi ecx
00e8feac call 0xe7f8cd
00e8feb1 fstp dword ptr [esi + 0xa0]
00e8feb7 mov dword ptr [esp] 0x11870f0
00e8febe call 0xe7f8cd
00e8fec3 fstp dword ptr [esi + 0xa4]
00e8fec9 mov dword ptr [esp] 0x1187104
00e8fed0 call 0xe7f8cd
00e8fed5 fstp dword ptr [esi + 0xa8]
00e8fedb mov dword ptr [esp] 0x1187118
00e8fee2 call 0xe7f8cd
00e8fee7 fstp dword ptr [esi + 0xac]
00e8feed mov dword ptr [esp] 0x118712c
00e8fef4 call 0xe7f8cd
00e8fef9 fstp dword ptr [esi + 0xb0]
00e8feff mov dword ptr [esp] 0x1187140
00e8ff06 call 0xe7f8cd
00e8ff0b fstp dword ptr [esi + 0xb4]
00e8ff11 mov dword ptr [esp] 0x1187154
00e8ff18 call 0xe7f8cd
00e8ff1d fstp dword ptr [esi + 0xb8]
00e8ff23 mov dword ptr [esp] 0x118716c
00e8ff2a call 0xe7f8cd
00e8ff2f fstp dword ptr [esi + 0xbc]
00e8ff35 mov dword ptr [esp] 0x1187184
00e8ff3c call 0xe7f8cd
00e8ff41 fstp dword ptr [esi + 0xc0]
00e8ff47 mov dword ptr [esp] 0x118719c
00e8ff4e call 0xe7f8cd
00e8ff53 fstp dword ptr [esi + 0xc4]
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
