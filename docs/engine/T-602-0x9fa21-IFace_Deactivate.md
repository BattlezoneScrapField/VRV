# IFace_Deactivate (0x9fa21)

- Ticket: T-602
- RVA: `0x9fa21` / VA: `0xe7fa21`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 15 instructions
- Body SHA256: `3a9e05942f052abca6d9b822180fe2b0f74e567fe940700e791e305952b90a0d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9fa21.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fa21.txt`

<!-- procedure-contracts: 0x9fa21 -->

## Observed static contract
- Direct callees observed: 0x326e78 (FUN_01106e78)
- Direct callers observed (5 total): 0xb0381 (FUN_00e90366), 0xb0443 (FUN_00e9042f), 0xb0642 (FUN_00e9062d), 0xb0703 (FUN_00e90677), 0xb070f (FUN_00e90677)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:3, call:2, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1106e78, 0xe7fa3c

## Supported behavioral claims
A 15-instruction body over 30 retained bytes with 5 observed direct callers. Mnemonic profile: push:5, mov:3, call:2, pop:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x326e78 (FUN_01106e78). Direct callers (sample): 0xb0381 (FUN_00e90366), 0xb0443 (FUN_00e9042f), 0xb0642 (FUN_00e9062d), 0xb0703 (FUN_00e90677), 0xb070f (FUN_00e90677). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9fa21; no runtime behavior is claimed.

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
00e7fa21 push ebp
00e7fa22 mov ebp esp
00e7fa24 push ecx
00e7fa25 push 0
00e7fa27 push dword ptr [ebp + 8]
00e7fa2a call 0x1106e78
00e7fa2f test eax eax
00e7fa31 je 0xe7fa3c
00e7fa33 mov edx dword ptr [eax]
00e7fa35 mov ecx eax
00e7fa37 push 1
00e7fa39 call dword ptr [edx + 0x38]
00e7fa3c pop ecx
00e7fa3d pop ebp
00e7fa3e ret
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
