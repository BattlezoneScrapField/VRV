# SetPathType (0xd6c46)

- Ticket: T-605
- RVA: `0xd6c46` / VA: `0xeb6c46`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 23 bytes, decoded 23 bytes, 10 instructions
- Body SHA256: `981afc4676d84ab991e8947812d00a8442cd68534a68528f012b61ed8e90dafc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6c46.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6c46.txt`

<!-- procedure-contracts: 0xd6c46 -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22)
- Direct callers observed (1 total): 0xd6ef7 (Patrol)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, call:1, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe80d22, 0xeb6c5b

## Supported behavioral claims
A 10-instruction body over 23 retained bytes with 1 observed direct caller. Mnemonic profile: mov:4, push:1, call:1, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22). Direct callers (sample): 0xd6ef7 (Patrol). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6c46; no runtime behavior is claimed.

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
00eb6c46 push ebp
00eb6c47 mov ebp esp
00eb6c49 mov ecx dword ptr [ebp + 8]
00eb6c4c call 0xe80d22
00eb6c51 test eax eax
00eb6c53 je 0xeb6c5b
00eb6c55 mov ecx dword ptr [ebp + 0xc]
00eb6c58 mov dword ptr [eax + 0x10] ecx
00eb6c5b pop ebp
00eb6c5c ret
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
