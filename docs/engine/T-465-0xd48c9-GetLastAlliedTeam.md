# GetLastAlliedTeam (0xd48c9)

- Ticket: T-465
- RVA: `0xd48c9` / VA: `0xeb48c9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 15 instructions
- Body SHA256: `04c31103233af68a57e0760ea10683243d99e58abd03900e3d86f3e8531378c4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-465-0xd48c9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd48c9.txt`

<!-- procedure-contracts: 0xd48c9 -->

## Observed static contract
- Direct callees observed: 0xd4965 (WhichTeamGroup)
- Direct callers observed (2 total): 0xd4938 (CountAllies), 0xd4955 (CountAllies)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:3, pop:3, push:2, ret:2, cmp:1, je:1, call:1, test:1, js:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb48eb, 0xeb4965, 0xeb48eb, 0x117a050

## Supported behavioral claims
This body a 15-instruction body over 39 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, pop:3, push:2, ret:2, cmp:1, je:1, call:1, test:1, js:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xd4965 (WhichTeamGroup). Direct callers (sample): 0xd4938 (CountAllies), 0xd4955 (CountAllies). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd48c9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00eb48c9 push ebp
00eb48ca mov ebp esp
00eb48cc cmp byte ptr [0x129aa29] 0
00eb48d3 je 0xeb48eb
00eb48d5 push dword ptr [ebp + 8]
00eb48d8 call 0xeb4965
00eb48dd pop ecx
00eb48de test eax eax
00eb48e0 js 0xeb48eb
00eb48e2 mov eax dword ptr [eax*4 + 0x117a050]
00eb48e9 pop ebp
00eb48ea ret
00eb48eb mov eax dword ptr [ebp + 8]
00eb48ee pop ebp
00eb48ef ret
```

## Acceptance
The per-RVA result in [acceptance-t465.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t465.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-465` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
