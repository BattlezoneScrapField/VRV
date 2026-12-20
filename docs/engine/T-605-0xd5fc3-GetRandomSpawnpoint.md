# GetRandomSpawnpoint (0xd5fc3)

- Ticket: T-605
- RVA: `0xd5fc3` / VA: `0xeb5fc3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 8 instructions
- Body SHA256: `c9de7214be485fafe54517ad4bcec53baf7772fc48b88300c42fef0ddb28b115`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5fc3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5fc3.txt`

<!-- procedure-contracts: 0xd5fc3 -->

## Observed static contract
- Direct callees observed: 0x1809c7 (FUN_00f609c7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf609c7

## Supported behavioral claims
A 8-instruction body over 19 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1809c7 (FUN_00f609c7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5fc3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00eb5fc3 push ebp
00eb5fc4 mov ebp esp
00eb5fc6 mov edx dword ptr [ebp + 0xc]
00eb5fc9 mov ecx dword ptr [ebp + 8]
00eb5fcc call 0xf609c7
00eb5fd1 mov eax dword ptr [ebp + 8]
00eb5fd4 pop ebp
00eb5fd5 ret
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
