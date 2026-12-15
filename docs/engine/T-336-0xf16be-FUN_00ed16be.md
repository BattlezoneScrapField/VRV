# FUN_00ed16be (0xf16be)

- Ticket: T-336
- RVA: `0xf16be` / VA: `0xed16be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 19 instructions
- Body SHA256: `c660ae3a8863fbea7f880f863bb555b43bebec5b553a06e00dd3d8c45c434743`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xf16be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf16be.txt`

<!-- procedure-contracts: 0xf16be -->

## Observed static contract
- Direct callees observed: 0xef2ed (FUN_00ecf2ed)
- Direct callers observed (1 total): 0xf3095 (FUN_00ed307a)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:3, mov:3, je:3, test:2, call:2, cmp:2, jge:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed16ec, 0xecf2ed, 0xed16ec, 0x123ce43, 0xed16ec, 0xed16ec

## Supported behavioral claims
This body a 19-instruction body over 48 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, mov:3, je:3, test:2, call:2, cmp:2, jge:1, and:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xef2ed (FUN_00ecf2ed). Direct callers (sample): 0xf3095 (FUN_00ed307a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf16be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ed16be push esi
00ed16bf mov esi ecx
00ed16c1 test esi esi
00ed16c3 je 0xed16ec
00ed16c5 push 0
00ed16c7 call 0xecf2ed
00ed16cc cmp dword ptr [esi + 0x18] 0
00ed16d0 jge 0xed16ec
00ed16d2 cmp byte ptr [0x123ce43] 0
00ed16d9 je 0xed16ec
00ed16db mov ecx dword ptr [esi + 0x10]
00ed16de test ecx ecx
00ed16e0 je 0xed16ec
00ed16e2 mov eax dword ptr [ecx]
00ed16e4 push ecx
00ed16e5 call dword ptr [eax + 8]
00ed16e8 and dword ptr [esi + 0x10] 0
00ed16ec pop esi
00ed16ed ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
