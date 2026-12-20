# FUN_0104bedf (0x26bedf)

- Ticket: T-608
- RVA: `0x26bedf` / VA: `0x104bedf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 155 bytes, decoded 155 bytes, 44 instructions
- Body SHA256: `ac6c1122949044fb0bdd3282d699c190f8349a02c560ac36218a67b68b29503b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x26bedf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x26bedf.txt`

<!-- procedure-contracts: 0x26bedf -->

## Observed static contract
- Direct callees observed: 0x16a9f8 (FUN_00f4a9f8), 0x16a8b3 (FUN_00f4a8b3), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (5 total): 0x21b1ae (FUN_00ffb133), 0x21c050 (FUN_00ffb9ad), 0x21c086 (FUN_00ffb9ad), 0x26e941 (unnamed), 0x26ece4 (FUN_0104ea48)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:16, mov:11, call:6, pop:3, je:2, add:2, cmp:1, test:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x104bef9, 0xf4a9f8, 0x1133958, 0x11335f0, 0x104bf1c, 0x11c4fd0, 0x1133900, 0xf4a8b3

## Supported behavioral claims
A 44-instruction body over 155 retained bytes with 5 observed direct callers. Mnemonic profile: push:16, mov:11, call:6, pop:3, je:2, add:2, cmp:1, test:1, xor:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x16a9f8 (FUN_00f4a9f8), 0x16a8b3 (FUN_00f4a8b3), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x21b1ae (FUN_00ffb133), 0x21c050 (FUN_00ffb9ad), 0x21c086 (FUN_00ffb9ad), 0x26e941 (unnamed), 0x26ece4 (FUN_0104ea48). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x26bedf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
0104bedf push ecx
0104bee0 cmp byte ptr [0x126b060] 0
0104bee7 push esi
0104bee8 push edi
0104bee9 mov esi ecx
0104beeb mov edi 0x126b060
0104bef0 je 0x104bef9
0104bef2 mov ecx edi
0104bef4 call 0xf4a9f8
0104bef9 push -1
0104befb push esi
0104befc mov esi 0x104
0104bf01 push esi
0104bf02 push edi
0104bf03 call dword ptr [0x1133958]
0104bf09 push 0x2e
0104bf0b push edi
0104bf0c call dword ptr [0x11335f0]
0104bf12 add esp 0x18
0104bf15 test eax eax
0104bf17 je 0x104bf1c
0104bf19 mov byte ptr [eax] 0
0104bf1c push -1
0104bf1e push 0x11c4fd0
0104bf23 push esi
0104bf24 push edi
0104bf25 call dword ptr [0x1133900]
0104bf2b xor dl dl
0104bf2d mov ecx edi
0104bf2f call 0xf4a8b3
0104bf34 push edi
0104bf35 push 0x11c4fb8
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
