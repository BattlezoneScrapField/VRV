# SetNoScrapFlagByHandle (0xd5c59)

- Ticket: T-605
- RVA: `0xd5c59` / VA: `0xeb5c59`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 9 instructions
- Body SHA256: `4e35a19ed73bc3fedd7c3782be94aff668a8446cf9e45dc9e12a81c8224fde23`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5c59.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5c59.txt`

<!-- procedure-contracts: 0xd5c59 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (1 total): 0xd48a4 (BuildEmptyCraftNear)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, call:1, test:1, je:1, or:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5c72

## Supported behavioral claims
A 9-instruction body over 27 retained bytes with 1 observed direct caller. Mnemonic profile: mov:2, push:1, call:1, test:1, je:1, or:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): 0xd48a4 (BuildEmptyCraftNear). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5c59; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb5c59 push ebp
00eb5c5a mov ebp esp
00eb5c5c mov ecx dword ptr [ebp + 8]
00eb5c5f call 0xf36c88
00eb5c64 test eax eax
00eb5c66 je 0xeb5c72
00eb5c68 or dword ptr [eax + 0x2e8] 0x200
00eb5c72 pop ebp
00eb5c73 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
