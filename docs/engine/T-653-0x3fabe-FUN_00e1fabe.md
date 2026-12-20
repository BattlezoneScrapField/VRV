# FUN_00e1fabe (0x3fabe)

- Ticket: T-653
- RVA: `0x3fabe` / VA: `0xe1fabe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 13 bytes, decoded 13 bytes, 6 instructions
- Body SHA256: `44749706b936818ff138faf6699009b96164a1a58926abc8377e29a81c09adeb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-653-0x3fabe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3fabe.txt`

<!-- procedure-contracts: 0x3fabe -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x26d4a2 (FUN_0104bf7a), 0x26e554 (FUN_0104bf7a)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: sub:1, jne:1, mov:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe1faca

## Supported behavioral claims
A 6-instruction body over 13 retained bytes with 2 observed direct callers. Mnemonic profile: sub:1, jne:1, mov:1, push:1, call:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x26d4a2 (FUN_0104bf7a), 0x26e554 (FUN_0104bf7a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3fabe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00e1fabe sub dword ptr [ecx + 4] 1
00e1fac2 jne 0xe1faca
00e1fac4 mov eax dword ptr [ecx]
00e1fac6 push 1
00e1fac8 call dword ptr [eax]
00e1faca ret
```

## Acceptance
The per-RVA result in [acceptance-t653.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t653.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-653` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
