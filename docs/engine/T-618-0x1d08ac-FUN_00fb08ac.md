# FUN_00fb08ac (0x1d08ac)

- Ticket: T-618
- RVA: `0x1d08ac` / VA: `0xfb08ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 9 instructions
- Body SHA256: `19d87e4708dbe1e8fba38ea51bf204ffb3434a6a11a1ba97045f8947b33ad68e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-618-0x1d08ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d08ac.txt`

<!-- procedure-contracts: 0x1d08ac -->

## Observed static contract
- Direct callees observed: 0x1dcb1d (FUN_00fbcb1d)
- Direct callers observed (2 total): 0x241abe (FUN_01021a7d), 0x24235a (FUN_01022307)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:2, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfbcb1d

## Supported behavioral claims
A 9-instruction body over 21 retained bytes with 2 observed direct callers. Mnemonic profile: push:4, mov:2, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1dcb1d (FUN_00fbcb1d). Direct callers (sample): 0x241abe (FUN_01021a7d), 0x24235a (FUN_01022307). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d08ac; no runtime behavior is claimed.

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
00fb08ac push ebp
00fb08ad mov ebp esp
00fb08af push dword ptr [ebp + 8]
00fb08b2 push edx
00fb08b3 push ecx
00fb08b4 mov ecx dword ptr [0x12a1a50]
00fb08ba call 0xfbcb1d
00fb08bf pop ebp
00fb08c0 ret
```

## Acceptance
The per-RVA result in [acceptance-t618.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t618.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-618` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
