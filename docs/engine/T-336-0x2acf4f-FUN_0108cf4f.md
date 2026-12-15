# FUN_0108cf4f (0x2acf4f)

- Ticket: T-336
- RVA: `0x2acf4f` / VA: `0x108cf4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 9 instructions
- Body SHA256: `5f3b5fe9b643823a6c1cd1668790c5c489677a9b0f0505ba884ba4e55926f196`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2acf4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2acf4f.txt`

<!-- procedure-contracts: 0x2acf4f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (7 total): 0x2acf46 (unnamed), 0x2ad35c (FUN_0108d353), 0x2ada46 (FUN_0108d9ff), 0x2aed18 (FUN_0108eb68), 0x2aef68 (FUN_0108eb68), 0x2af200 (FUN_0108eb68), 0x2af76d (FUN_0108f666)
- Branch census: `{"returns": 1}`
- Mnemonic profile: push:2, pop:2, cmp:1, cmove:1, mov:1, sub:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
This body a 9-instruction body over 25 retained bytes with 7 observed direct callers. Mnemonic profile: push:2, pop:2, cmp:1, cmove:1, mov:1, sub:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2acf46 (unnamed), 0x2ad35c (FUN_0108d353), 0x2ada46 (FUN_0108d9ff), 0x2aed18 (FUN_0108eb68), 0x2aef68 (FUN_0108eb68), 0x2af200 (FUN_0108eb68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2acf4f; no runtime behavior is claimed.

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
0108cf4f cmp byte ptr [ecx + 0x1350] 0
0108cf56 push 0x14
0108cf58 pop edx
0108cf59 push 9
0108cf5b pop eax
0108cf5c cmove edx eax
0108cf5f mov eax dword ptr [ecx + 0xea0]
0108cf65 sub eax edx
0108cf67 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
