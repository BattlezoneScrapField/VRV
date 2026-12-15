# FUN_00e31cee (0x51cee)

- Ticket: T-337
- RVA: `0x51cee` / VA: `0xe31cee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 324 bytes, decoded 324 bytes, 68 instructions
- Body SHA256: `5817385493416dafae768f70e5f31f896bc0541db87a525cddca71c3f7f01685`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x51cee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x51cee.txt`

<!-- procedure-contracts: 0x51cee -->

## Observed static contract
- Direct callees observed: 0x51e32 (FUN_00e31e32), 0x19b5c (FUN_00df9b5c), 0x52f12 (FUN_00e32f12)
- Direct callers observed (1 total): 0x2e9789 (FUN_010c9769)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:46, push:9, lea:4, call:3, pop:2, cmp:1, je:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe31e32, 0xdf9b5c, 0xe31de2, 0xe32f12

## Supported behavioral claims
This body a 68-instruction body over 324 retained bytes with 1 observed direct callers. Mnemonic profile: mov:46, push:9, lea:4, call:3, pop:2, cmp:1, je:1, leave:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x51e32 (FUN_00e31e32), 0x19b5c (FUN_00df9b5c), 0x52f12 (FUN_00e32f12). Direct callers (sample): 0x2e9789 (FUN_010c9769). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x51cee; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00e31cee push ebp
00e31cef mov ebp esp
00e31cf1 push ecx
00e31cf2 push esi
00e31cf3 push edi
00e31cf4 mov edi dword ptr [ebp + 8]
00e31cf7 mov esi ecx
00e31cf9 push edi
00e31cfa call 0xe31e32
00e31cff mov eax dword ptr [edi + 0x150]
00e31d05 lea ecx [esi + 0x160]
00e31d0b mov dword ptr [esi + 0x150] eax
00e31d11 lea eax [edi + 0x160]
00e31d17 push eax
00e31d18 call 0xdf9b5c
00e31d1d mov eax dword ptr [edi + 0x1c0]
00e31d23 lea ecx [esi + 0x200]
00e31d29 mov dword ptr [esi + 0x1c0] eax
00e31d2f mov eax dword ptr [edi + 0x1c4]
00e31d35 mov dword ptr [esi + 0x1c4] eax
00e31d3b mov al byte ptr [edi + 0x1c8]
00e31d41 mov byte ptr [esi + 0x1c8] al
00e31d47 mov al byte ptr [edi + 0x1c9]
00e31d4d mov byte ptr [esi + 0x1c9] al
00e31d53 mov eax dword ptr [edi + 0x1cc]
00e31d59 mov dword ptr [esi + 0x1cc] eax
00e31d5f mov eax dword ptr [edi + 0x1d4]
00e31d65 mov dword ptr [esi + 0x1d4] eax
00e31d6b mov eax dword ptr [edi + 0x1d8]
00e31d71 mov dword ptr [esi + 0x1d8] eax
00e31d77 mov eax dword ptr [edi + 0x1dc]
00e31d7d mov dword ptr [esi + 0x1dc] eax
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
