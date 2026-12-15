# FUN_00fc99cf (0x1e99cf)

- Ticket: T-293
- RVA: `0x1e99cf` / VA: `0xfc99cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 16 instructions
- Body SHA256: `56e4ac03558b412492aa6bea0116032614d633c9cc65234a1b933efe21b7a5a7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0x1e99cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e99cf.txt`

<!-- procedure-contracts: 0x1e99cf -->

## Observed static contract
- Direct callees observed: 0x1e93e1 (FUN_00fc93e1)
- Direct callers observed (2 total): 0x191e09 (FUN_00f71d81), 0x1d6269 (unnamed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:2, pop:2, call:2, cmp:1, cmovne:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133958, 0xfc93e1

## Supported behavioral claims
This body a 16-instruction body over 49 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:2, pop:2, call:2, cmp:1, cmovne:1, add:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1e93e1 (FUN_00fc93e1). Direct callers (sample): 0x191e09 (FUN_00f71d81), 0x1d6269 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e99cf; no runtime behavior is claimed.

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
00fc99cf push ecx
00fc99d0 mov eax dword ptr [0x12a21e4]
00fc99d5 cmp eax 5
00fc99d8 push 0xd
00fc99da pop edx
00fc99db push -1
00fc99dd push ecx
00fc99de cmovne eax edx
00fc99e1 push 0x400
00fc99e6 push 0xb6747b0
00fc99eb mov dword ptr [0x12a21e4] eax
00fc99f0 call dword ptr [0x1133958]
00fc99f6 add esp 0x10
00fc99f9 call 0xfc93e1
00fc99fe pop ecx
00fc99ff ret
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
