# FUN_00fcdb6c (0x1edb6c)

- Ticket: T-337
- RVA: `0x1edb6c` / VA: `0xfcdb6c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 37 instructions
- Body SHA256: `19a2991b755880083149ac6e2b927e42e1714545b9a67ae1aa8f10e426f20201`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1edb6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edb6c.txt`

<!-- procedure-contracts: 0x1edb6c -->

## Observed static contract
- Direct callees observed: 0x33250b (FUN_0111250b), 0x32e409 (FUN_0110e409), 0x33250b (FUN_0111250b), 0x32e409 (FUN_0110e409)
- Direct callers observed (1 total): 0x280bf4 (FUN_010609e9)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:18, call:5, push:4, pop:3, cmp:2, jae:2, imul:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x1133140, 0xfcdba1, 0x111250b, 0x110e409, 0xfcdbbf, 0x111250b, 0x110e409

## Supported behavioral claims
This body a 37-instruction body over 105 retained bytes with 1 observed direct callers. Mnemonic profile: mov:18, call:5, push:4, pop:3, cmp:2, jae:2, imul:1, lea:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x33250b (FUN_0111250b), 0x32e409 (FUN_0110e409), 0x33250b (FUN_0111250b), 0x32e409 (FUN_0110e409). Direct callers (sample): 0x280bf4 (FUN_010609e9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1edb6c; no runtime behavior is claimed.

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
00fcdb6c push ebp
00fcdb6d mov ebp esp
00fcdb6f push esi
00fcdb70 mov esi dword ptr [0x13dc28c]
00fcdb76 push edi
00fcdb77 mov edi ecx
00fcdb79 push edi
00fcdb7a call dword ptr [0x1133140]
00fcdb80 mov dword ptr [edi + 0x18] esi
00fcdb83 mov esi dword ptr [ebp + 0x10]
00fcdb86 cmp dword ptr [edi + 0x1c] esi
00fcdb89 jae 0xfcdba1
00fcdb8b mov ecx dword ptr [edi + 0x2c]
00fcdb8e call 0x111250b
00fcdb93 imul ecx esi 0x24
00fcdb96 mov dword ptr [edi + 0x1c] esi
00fcdb99 call 0x110e409
00fcdb9e mov dword ptr [edi + 0x2c] eax
00fcdba1 mov esi dword ptr [ebp + 0x14]
00fcdba4 cmp dword ptr [edi + 0x24] esi
00fcdba7 jae 0xfcdbbf
00fcdba9 mov ecx dword ptr [edi + 0x30]
00fcdbac call 0x111250b
00fcdbb1 lea ecx [esi + esi]
00fcdbb4 mov dword ptr [edi + 0x24] esi
00fcdbb7 call 0x110e409
00fcdbbc mov dword ptr [edi + 0x30] eax
00fcdbbf mov eax dword ptr [ebp + 8]
00fcdbc2 mov ecx dword ptr [edi + 0x2c]
00fcdbc5 mov dword ptr [eax] ecx
00fcdbc7 mov eax dword ptr [ebp + 0xc]
00fcdbca mov ecx dword ptr [edi + 0x30]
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
