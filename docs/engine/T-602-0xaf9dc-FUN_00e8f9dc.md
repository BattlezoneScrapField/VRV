# FUN_00e8f9dc (0xaf9dc)

- Ticket: T-602
- RVA: `0xaf9dc` / VA: `0xe8f9dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 441 bytes, decoded 441 bytes, 116 instructions
- Body SHA256: `2030681710072f89b4ea5e8a25495758f032d2e36dea654906421518ecac9dc5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xaf9dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaf9dc.txt`

<!-- procedure-contracts: 0xaf9dc -->

## Observed static contract
- Direct callees observed: 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand)
- Direct callers observed (1 total): 0xb0dad (FUN_00e90cd5)
- Branch census: `{"calls_direct": 30, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:43, call:30, push:18, pop:8, lea:4, xor:3, cmp:2, add:2, sub:1, jne:1, inc:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 18
- Image immediates referenced: 0x123c034, 0xe8fb7b, 0x11872a8, 0xe7f9fc, 0x11872c0, 0xe7f9fc, 0x11872d4, 0xe7f9fc

## Supported behavioral claims
A 116-instruction body over 441 retained bytes with 1 observed direct caller. Mnemonic profile: mov:43, call:30, push:18, pop:8, lea:4, xor:3, cmp:2, add:2, sub:1, jne:1, inc:1, jl:1. Branch census: {"calls_direct": 30, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand), 0x9f9fc (IFace_CreateCommand). Direct callers (sample): 0xb0dad (FUN_00e90cd5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xaf9dc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 116 instructions)
```asm
00e8f9dc push ebp
00e8f9dd mov ebp esp
00e8f9df sub esp 0x8c
00e8f9e5 mov eax dword ptr [0x123c034]
00e8f9ea xor eax ebp
00e8f9ec mov dword ptr [ebp - 4] eax
00e8f9ef cmp byte ptr [0x1867e6d] 0
00e8f9f6 push ebx
00e8f9f7 push esi
00e8f9f8 push edi
00e8f9f9 jne 0xe8fb7b
00e8f9ff push 0x11872a8
00e8fa04 call 0xe7f9fc
00e8fa09 mov dword ptr [esp] 0x11872c0
00e8fa10 call 0xe7f9fc
00e8fa15 mov dword ptr [esp] 0x11872d4
00e8fa1c call 0xe7f9fc
00e8fa21 mov dword ptr [esp] 0x11872e8
00e8fa28 call 0xe7f9fc
00e8fa2d mov dword ptr [esp] 0x11872f8
00e8fa34 call 0xe7f9fc
00e8fa39 mov dword ptr [esp] 0x118730c
00e8fa40 call 0xe7f9fc
00e8fa45 mov dword ptr [esp] 0x1187324
00e8fa4c call 0xe7f9fc
00e8fa51 mov dword ptr [esp] 0x118733c
00e8fa58 call 0xe7f9fc
00e8fa5d mov dword ptr [esp] 0x1187354
00e8fa64 call 0xe7f9fc
00e8fa69 mov dword ptr [esp] 0x1187370
00e8fa70 call 0xe7f9fc
00e8fa75 mov dword ptr [esp] 0x118737c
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
