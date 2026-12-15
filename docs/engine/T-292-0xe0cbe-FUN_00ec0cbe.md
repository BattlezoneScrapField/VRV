# FUN_00ec0cbe (0xe0cbe)

- Ticket: T-292
- RVA: `0xe0cbe` / VA: `0xec0cbe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 40 instructions
- Body SHA256: `fffa578b49c09d30b1a3756db5d2a671526513b7118c1dd6904b02002f7885ba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xe0cbe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe0cbe.txt`

<!-- procedure-contracts: 0xe0cbe -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (29 total): 0xfcea (FUN_00defcbf), 0xa7f78 (FUN_00e87f4d), 0xa8dbb (FUN_00e88d90), 0xaa3c9 (FUN_00e8a39e), 0xac974 (~ExternalContextBase), 0xae217 (FUN_00e8e1ec), 0xb80b5 (FUN_00e9808a), 0xbd897 (FUN_00e9d86c)
- Branch census: `{"jumps_conditional": 1, "jumps_indirect": 18, "returns": 1}`
- Mnemonic profile: mov:18, jmp:18, add:1, cmp:1, ja:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec0d50, 0xec0d52

## Supported behavioral claims
This body a 40-instruction body over 147 retained bytes with 29 observed direct callers. Mnemonic profile: mov:18, jmp:18, add:1, cmp:1, ja:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_indirect": 18, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfcea (FUN_00defcbf), 0xa7f78 (FUN_00e87f4d), 0xa8dbb (FUN_00e88d90), 0xaa3c9 (FUN_00e8a39e), 0xac974 (~ExternalContextBase), 0xae217 (FUN_00e8e1ec). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe0cbe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00ec0cbe mov eax dword ptr [ecx + 0x20]
00ec0cc1 add eax -3
00ec0cc4 cmp eax 0x10
00ec0cc7 ja 0xec0d50
00ec0ccd jmp dword ptr [eax*4 + 0xec0d52]
00ec0cd4 mov eax dword ptr [ecx]
00ec0cd6 jmp dword ptr [eax + 0x110]
00ec0cdc mov eax dword ptr [ecx]
00ec0cde jmp dword ptr [eax + 0x50]
00ec0ce1 mov eax dword ptr [ecx]
00ec0ce3 jmp dword ptr [eax + 0x5c]
00ec0ce6 mov eax dword ptr [ecx]
00ec0ce8 jmp dword ptr [eax + 0x68]
00ec0ceb mov eax dword ptr [ecx]
00ec0ced jmp dword ptr [eax + 0x74]
00ec0cf0 mov eax dword ptr [ecx]
00ec0cf2 jmp dword ptr [eax + 0x80]
00ec0cf8 mov eax dword ptr [ecx]
00ec0cfa jmp dword ptr [eax + 0x8c]
00ec0d00 mov eax dword ptr [ecx]
00ec0d02 jmp dword ptr [eax + 0x98]
00ec0d08 mov eax dword ptr [ecx]
00ec0d0a jmp dword ptr [eax + 0xa4]
00ec0d10 mov eax dword ptr [ecx]
00ec0d12 jmp dword ptr [eax + 0xb0]
00ec0d18 mov eax dword ptr [ecx]
00ec0d1a jmp dword ptr [eax + 0xbc]
00ec0d20 mov eax dword ptr [ecx]
00ec0d22 jmp dword ptr [eax + 0xc8]
00ec0d28 mov eax dword ptr [ecx]
00ec0d2a jmp dword ptr [eax + 0xd4]
00ec0d30 mov eax dword ptr [ecx]
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
