# FUN_00eab89d (0xcb89d)

- Ticket: T-336
- RVA: `0xcb89d` / VA: `0xeab89d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `07d5d48e42c4194e056e96e39f4681c23af44026ae568a62412f04cbab82c683`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xcb89d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb89d.txt`

<!-- procedure-contracts: 0xcb89d -->

## Observed static contract
- Direct callees observed: 0xcbd6a (FUN_00eabd6a)
- Direct callers observed (1 total): 0xcb8de (FUN_00eab8b1)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeabd6a, 0x118b21c

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xcbd6a (FUN_00eabd6a). Direct callers (sample): 0xcb8de (FUN_00eab8b1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb89d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 4 instructions)
```asm
00eab89d call 0xeabd6a
00eab8a2 mov dword ptr [ecx] 0x118b21c
00eab8a8 mov eax ecx
00eab8aa ret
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
