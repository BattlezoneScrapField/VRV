# FUN_00e1ffb9 (0x3ffb9)

- Ticket: T-333
- RVA: `0x3ffb9` / VA: `0xe1ffb9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 139 bytes, decoded 139 bytes, 41 instructions
- Body SHA256: `c667d28ef749cf4c4e5e6dc5a34be5b08a62dc0c4a7c4edf67e2d881f82b68a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x3ffb9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3ffb9.txt`

<!-- procedure-contracts: 0x3ffb9 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x40044 (FUN_00e20044), 0x1650f (FUN_00df650f), 0x3aa94 (FUN_00e1aa94), 0xb26e (FUN_00deb26e), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x3ff7b (FUN_00e1feeb), 0x3ffa3 (FUN_00e1ff93)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, call:6, push:5, cmp:3, jne:3, and:2, pop:2, jmp:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0x11196c0, 0xe539f5, 0xe20033, 0xe20033, 0xe20044, 0xe2003a, 0xdf650f, 0xe1aa94

## Supported behavioral claims
This body a 41-instruction body over 139 retained bytes with 2 observed direct callers. Mnemonic profile: mov:17, call:6, push:5, cmp:3, jne:3, and:2, pop:2, jmp:1. Branch census: {"calls_direct": 6, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x40044 (FUN_00e20044), 0x1650f (FUN_00df650f), 0x3aa94 (FUN_00e1aa94), 0xb26e (FUN_00deb26e), 0x739be (__EH_epilog3). Direct callers (sample): 0x3ff7b (FUN_00e1feeb), 0x3ffa3 (FUN_00e1ff93). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3ffb9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00e1ffb9 push 0
00e1ffbb mov eax 0x11196c0
00e1ffc0 call 0xe539f5
00e1ffc5 mov edi dword ptr [0x63552a8]
00e1ffcb mov esi dword ptr [ebp + 0xc]
00e1ffce mov ebx dword ptr [ebp + 8]
00e1ffd1 cmp esi dword ptr [edi]
00e1ffd3 jne 0xe20033
00e1ffd5 cmp dword ptr [ebp + 0x10] edi
00e1ffd8 jne 0xe20033
00e1ffda and dword ptr [ebp - 4] 0
00e1ffde push dword ptr [edi + 4]
00e1ffe1 call 0xe20044
00e1ffe6 mov ecx dword ptr [0x63552a8]
00e1ffec mov dword ptr [ecx + 4] edi
00e1ffef mov ecx dword ptr [0x63552a8]
00e1fff5 mov dword ptr [ecx] edi
00e1fff7 mov ecx dword ptr [0x63552a8]
00e1fffd mov dword ptr [ecx + 8] edi
00e20000 mov ecx dword ptr [0x63552a8]
00e20006 and dword ptr [0x63552ac] 0
00e2000d mov ecx dword ptr [ecx]
00e2000f mov dword ptr [ebx] ecx
00e20011 jmp 0xe2003a
00e20013 lea ecx [ebp + 0xc]
00e20016 call 0xdf650f
00e2001b push esi
00e2001c mov ecx 0x63552a8
00e20021 call 0xe1aa94
00e20026 push 0x14
00e20028 push eax
00e20029 call 0xdeb26e
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
