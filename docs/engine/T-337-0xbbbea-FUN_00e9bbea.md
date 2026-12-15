# FUN_00e9bbea (0xbbbea)

- Ticket: T-337
- RVA: `0xbbbea` / VA: `0xe9bbea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 27 instructions
- Body SHA256: `a4da48b1d2271b3ad679ef171781995d4f75b4918937054f639c1206c02b7630`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbbbea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbbbea.txt`

<!-- procedure-contracts: 0xbbbea -->

## Observed static contract
- Direct callees observed: 0x140a1d (FUN_00f20a1d)
- Direct callers observed (1 total): 0xe9ce (FUN_00dee9c8)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1}`
- Mnemonic profile: mov:12, cmp:2, push:1, test:1, je:1, add:1, jle:1, jne:1, and:1, jbe:1, imul:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1188cc0, 0xe9bc3a, 0xe9bc11, 0x123d730, 0xe9bc3a, 0xe9bc3a, 0xf20a1d, 0xea37e5

## Supported behavioral claims
This body a 27-instruction body over 96 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, cmp:2, push:1, test:1, je:1, add:1, jle:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1}. Resolved callees (sample): 0x140a1d (FUN_00f20a1d). Direct callers (sample): 0xe9ce (FUN_00dee9c8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbbbea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00e9bbea push esi
00e9bbeb mov esi ecx
00e9bbed mov ecx dword ptr [esi + 0x184]
00e9bbf3 mov dword ptr [esi] 0x1188cc0
00e9bbf9 test ecx ecx
00e9bbfb je 0xe9bc3a
00e9bbfd mov eax dword ptr [esi + 0x14]
00e9bc00 mov eax dword ptr [eax + 0x49c]
00e9bc06 add dword ptr [eax] ecx
00e9bc08 mov ecx dword ptr [eax + 4]
00e9bc0b cmp dword ptr [eax] ecx
00e9bc0d jle 0xe9bc11
00e9bc0f mov dword ptr [eax] ecx
00e9bc11 cmp dword ptr [0x123d730] 0
00e9bc18 jne 0xe9bc3a
00e9bc1a mov eax dword ptr [esi + 0x14]
00e9bc1d mov eax dword ptr [eax + 0x2e8]
00e9bc23 and eax 0xf
00e9bc26 jbe 0xe9bc3a
00e9bc28 imul ecx eax 0x16c
00e9bc2e mov eax dword ptr [esi + 0x184]
00e9bc34 sub dword ptr [ecx + 0x12a3038] eax
00e9bc3a mov ecx dword ptr [esi + 0x14]
00e9bc3d call 0xf20a1d
00e9bc42 mov ecx esi
00e9bc44 pop esi
00e9bc45 jmp 0xea37e5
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
