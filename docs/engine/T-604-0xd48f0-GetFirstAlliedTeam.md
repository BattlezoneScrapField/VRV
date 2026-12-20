# GetFirstAlliedTeam (0xd48f0)

- Ticket: T-604
- RVA: `0xd48f0` / VA: `0xeb48f0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 15 instructions
- Body SHA256: `fee044543c4e05c01aa0cb8ba37e7465892ea72b1a584c5c8e27e688b7a5dbd3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd48f0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd48f0.txt`

<!-- procedure-contracts: 0xd48f0 -->

## Observed static contract
- Direct callees observed: 0xd4965 (WhichTeamGroup)
- Direct callers observed (1 total): 0xd492e (CountAllies)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:3, pop:3, push:2, ret:2, cmp:1, je:1, call:1, test:1, js:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb4912, 0xeb4965, 0xeb4912, 0x117a060

## Supported behavioral claims
A 15-instruction body over 39 retained bytes with 1 observed direct caller. Mnemonic profile: mov:3, pop:3, push:2, ret:2, cmp:1, je:1, call:1, test:1, js:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xd4965 (WhichTeamGroup). Direct callers (sample): 0xd492e (CountAllies). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd48f0; no runtime behavior is claimed.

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
00eb48f0 push ebp
00eb48f1 mov ebp esp
00eb48f3 cmp byte ptr [0x129aa29] 0
00eb48fa je 0xeb4912
00eb48fc push dword ptr [ebp + 8]
00eb48ff call 0xeb4965
00eb4904 pop ecx
00eb4905 test eax eax
00eb4907 js 0xeb4912
00eb4909 mov eax dword ptr [eax*4 + 0x117a060]
00eb4910 pop ebp
00eb4911 ret
00eb4912 mov eax dword ptr [ebp + 8]
00eb4915 pop ebp
00eb4916 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
