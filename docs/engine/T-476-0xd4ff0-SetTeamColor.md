# SetTeamColor (0xd4ff0)

- Ticket: T-476
- RVA: `0xd4ff0` / VA: `0xeb4ff0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 14 instructions
- Body SHA256: `54f10bd1dbaee83ef81dbad0ce31ba0573693e82f5aee561cce5da906d7e85ec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-476-0xd4ff0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4ff0.txt`

<!-- procedure-contracts: 0xd4ff0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:1, cmp:1, ja:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeb5021

## Supported behavioral claims
A 14-instruction body over 51 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:1, cmp:1, ja:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4ff0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb4ff0 push ebp
00eb4ff1 mov ebp esp
00eb4ff3 mov ecx dword ptr [ebp + 8]
00eb4ff6 cmp ecx 0xf
00eb4ff9 ja 0xeb5021
00eb4ffb mov al byte ptr [ebp + 0xc]
00eb4ffe mov byte ptr [ecx*4 + 0x16ae4e2] al
00eb5005 mov al byte ptr [ebp + 0x10]
00eb5008 mov byte ptr [ecx*4 + 0x16ae4e1] al
00eb500f mov al byte ptr [ebp + 0x14]
00eb5012 mov byte ptr [ecx*4 + 0x16ae4e0] al
00eb5019 mov byte ptr [ecx*4 + 0x16ae4e3] 0xff
00eb5021 pop ebp
00eb5022 ret
```

## Acceptance
The per-RVA result in [acceptance-t476.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t476.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-476` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
