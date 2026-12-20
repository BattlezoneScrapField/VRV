# IFace_Activate (0x9fa3f)

- Ticket: T-602
- RVA: `0x9fa3f` / VA: `0xe7fa3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 15 instructions
- Body SHA256: `c56e959d9516eccfc8b083ebdc1314615a410a8778d781ee7313f8245bf944ff`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9fa3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fa3f.txt`

<!-- procedure-contracts: 0x9fa3f -->

## Observed static contract
- Direct callees observed: 0x326e78 (FUN_01106e78)
- Direct callers observed (6 total): 0xafb80 (FUN_00e8f9dc), 0xb038d (FUN_00e90366), 0xb044f (FUN_00e9042f), 0xb064e (FUN_00e9062d), 0xb071b (FUN_00e90677), 0xb0de5 (FUN_00e90cd5)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:3, call:2, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1106e78, 0xe7fa5a

## Supported behavioral claims
A 15-instruction body over 30 retained bytes with 6 observed direct callers. Mnemonic profile: push:5, mov:3, call:2, pop:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x326e78 (FUN_01106e78). Direct callers (sample): 0xafb80 (FUN_00e8f9dc), 0xb038d (FUN_00e90366), 0xb044f (FUN_00e9042f), 0xb064e (FUN_00e9062d), 0xb071b (FUN_00e90677), 0xb0de5 (FUN_00e90cd5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9fa3f; no runtime behavior is claimed.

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
00e7fa3f push ebp
00e7fa40 mov ebp esp
00e7fa42 push ecx
00e7fa43 push 0
00e7fa45 push dword ptr [ebp + 8]
00e7fa48 call 0x1106e78
00e7fa4d test eax eax
00e7fa4f je 0xe7fa5a
00e7fa51 mov edx dword ptr [eax]
00e7fa53 mov ecx eax
00e7fa55 push 1
00e7fa57 call dword ptr [edx + 0x34]
00e7fa5a pop ecx
00e7fa5b pop ebp
00e7fa5c ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
