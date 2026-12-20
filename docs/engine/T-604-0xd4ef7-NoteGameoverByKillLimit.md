# NoteGameoverByKillLimit (0xd4ef7)

- Ticket: T-604
- RVA: `0xd4ef7` / VA: `0xeb4ef7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 7 instructions
- Body SHA256: `09f94350e38bd5f04309034a6eb2913d2c9e41af6a9b0488b6c05fca2fc1235b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4ef7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4ef7.txt`

<!-- procedure-contracts: 0xd4ef7 -->

## Observed static contract
- Direct callees observed: 0xd5ba4 (FUN_00eb5ba4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:3, push:1, call:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb5ba4, 0xfc9880

## Supported behavioral claims
A 7-instruction body over 19 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:1, call:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0xd5ba4 (FUN_00eb5ba4). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4ef7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00eb4ef7 push ebp
00eb4ef8 mov ebp esp
00eb4efa mov ecx dword ptr [ebp + 8]
00eb4efd call 0xeb5ba4
00eb4f02 mov ecx eax
00eb4f04 pop ebp
00eb4f05 jmp 0xfc9880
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
