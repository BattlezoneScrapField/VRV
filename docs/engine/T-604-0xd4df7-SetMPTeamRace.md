# SetMPTeamRace (0xd4df7)

- Ticket: T-604
- RVA: `0xd4df7` / VA: `0xeb4df7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 10 instructions
- Body SHA256: `12c83b59137e8660e4f42809b35b7b6bca9fed2c2c4f18abf1e584014c982425`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4df7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4df7.txt`

<!-- procedure-contracts: 0xd4df7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, pop:2, push:1, test:1, js:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb4e0a, 0xfca92c

## Supported behavioral claims
A 10-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, push:1, test:1, js:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4df7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00eb4df7 push ebp
00eb4df8 mov ebp esp
00eb4dfa mov ecx dword ptr [ebp + 8]
00eb4dfd test ecx ecx
00eb4dff js 0xeb4e0a
00eb4e01 mov dl byte ptr [ebp + 0xc]
00eb4e04 pop ebp
00eb4e05 jmp 0xfca92c
00eb4e0a pop ebp
00eb4e0b ret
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
