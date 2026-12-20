# FUN_00fcebf8 (0x1eebf8)

- Ticket: T-607
- RVA: `0x1eebf8` / VA: `0xfcebf8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 143 bytes, decoded 143 bytes, 36 instructions
- Body SHA256: `ed06251099bc62b56e432d97b706b85bb42938c78f461bdf6f26bf1a8164c2a8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1eebf8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eebf8.txt`

<!-- procedure-contracts: 0x1eebf8 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a)
- Direct callers observed (1 total): 0x1eeaee (FUN_00fceab1)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:8, add:3, call:3, and:2, pop:2, xor:1, inc:1, cmp:1, ja:1, shl:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xfcec26, 0xe5458d, 0xfcec70, 0x11b6540, 0x11b6514, 0x11a0848, 0x110d6a8

## Supported behavioral claims
A 36-instruction body over 143 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, push:8, add:3, call:3, and:2, pop:2, xor:1, inc:1, cmp:1, ja:1, shl:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a). Direct callers (sample): 0x1eeaee (FUN_00fceab1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eebf8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00fcebf8 mov eax dword ptr [0x123d730]
00fcebfd push ebx
00fcebfe xor ebx ebx
00fcec00 inc ebx
00fcec01 push esi
00fcec02 cmp eax 2
00fcec05 ja 0xfcec26
00fcec07 shl eax 0xe
00fcec0a push 0x4000
00fcec0f add eax 0xb684c00
00fcec14 push 0
00fcec16 push eax
00fcec17 mov dword ptr [0xb690d30] eax
00fcec1c call 0xe5458d
00fcec21 add esp 0xc
00fcec24 jmp 0xfcec70
00fcec26 push eax
00fcec27 push 0x11b6540
00fcec2c mov esi 0x11b6514
00fcec31 mov dword ptr [0xb642060] 0x11a0848
00fcec3b push 0xb642054
00fcec40 mov dword ptr [0xb642058] esi
00fcec46 mov dword ptr [0xb64205c] 0x191
00fcec50 mov dword ptr [0xb642064] ebx
00fcec56 mov byte ptr [0xb642069] bl
00fcec5c call 0x110d6a8
00fcec61 add esp 0xc
00fcec64 mov edx 0x192
00fcec69 mov ecx esi
00fcec6b call 0x110d53a
00fcec70 and dword ptr [0xb690d34] 0
00fcec77 and dword ptr [0xb690d3c] 0
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
