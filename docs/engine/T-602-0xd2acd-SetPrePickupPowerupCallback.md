# SetPrePickupPowerupCallback (0xd2acd)

- Ticket: T-602
- RVA: `0xd2acd` / VA: `0xeb2acd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 9 instructions
- Body SHA256: `808e35411e1a3f02643f33d6e8d4a248c015cf61ab116e646ccaf86c4699a4dd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2acd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2acd.txt`

<!-- procedure-contracts: 0xd2acd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb2ae0

## Supported behavioral claims
A 9-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:1, test:1, je:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2acd; no runtime behavior is claimed.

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
00eb2acd push ebp
00eb2ace mov ebp esp
00eb2ad0 mov ecx dword ptr [0x1263da0]
00eb2ad6 test ecx ecx
00eb2ad8 je 0xeb2ae0
00eb2ada mov eax dword ptr [ebp + 8]
00eb2add mov dword ptr [ecx + 0xc] eax
00eb2ae0 pop ebp
00eb2ae1 ret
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
