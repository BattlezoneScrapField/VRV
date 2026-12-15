# FreeAiPath (0xd61fa)

- Ticket: T-481
- RVA: `0xd61fa` / VA: `0xeb61fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 18 bytes, decoded 18 bytes, 10 instructions
- Body SHA256: `b28356deee45a46b0303e092dada6b1ec0ef9304553de64409926b8bec8b1d68`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-481-0xd61fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd61fa.txt`

<!-- procedure-contracts: 0xd61fa -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, test:1, je:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb620a

## Supported behavioral claims
A 10-instruction body over 18 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, test:1, je:1, call:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd61fa; no runtime behavior is claimed.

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
00eb61fa push ebp
00eb61fb mov ebp esp
00eb61fd mov ecx dword ptr [ebp + 8]
00eb6200 test ecx ecx
00eb6202 je 0xeb620a
00eb6204 mov eax dword ptr [ecx]
00eb6206 push 1
00eb6208 call dword ptr [eax]
00eb620a pop ebp
00eb620b ret
```

## Acceptance
The per-RVA result in [acceptance-t481.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t481.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-481` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
