# FUN_00ebf0c4 (0xdf0c4)

- Ticket: T-338
- RVA: `0xdf0c4` / VA: `0xebf0c4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 16 instructions
- Body SHA256: `fd8af05a08ac1bfe3681f31c039ce1ed57fa2f16f8990ce0754e2a83879cdab1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdf0c4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdf0c4.txt`

<!-- procedure-contracts: 0xdf0c4 -->

## Observed static contract
- Direct callees observed: 0xe6ab8 (FUN_00ec6ab8)
- Direct callers observed (1 total): 0xdf137 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, and:3, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec6ab8, 0x118e6dc

## Supported behavioral claims
This body a 16-instruction body over 54 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:3, and:3, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6ab8 (FUN_00ec6ab8). Direct callers (sample): 0xdf137 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdf0c4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00ebf0c4 push ebp
00ebf0c5 mov ebp esp
00ebf0c7 push ecx
00ebf0c8 push esi
00ebf0c9 mov esi ecx
00ebf0cb mov dword ptr [ebp - 4] esi
00ebf0ce call 0xec6ab8
00ebf0d3 mov dword ptr [esi] 0x118e6dc
00ebf0d9 mov eax esi
00ebf0db mov byte ptr [esi + 0x164] 0
00ebf0e2 and dword ptr [esi + 0x158] 0
00ebf0e9 and dword ptr [esi + 0x15c] 0
00ebf0f0 and dword ptr [esi + 0x160] 0
00ebf0f7 pop esi
00ebf0f8 leave
00ebf0f9 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
