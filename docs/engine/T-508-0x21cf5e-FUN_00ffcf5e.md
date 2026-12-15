# FUN_00ffcf5e (0x21cf5e)

- Ticket: T-508
- RVA: `0x21cf5e` / VA: `0xffcf5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 6 instructions
- Body SHA256: `39e41314235a48449b702bebd9f978e2aa6e12e0ce53e23658fe7e27e22ae876`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-508-0x21cf5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21cf5e.txt`

<!-- procedure-contracts: 0x21cf5e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (12 total): 0xfc34b (FUN_00edc20e), 0xfc9a8 (FUN_00edc76a), 0xfca76 (unnamed), 0xfccc8 (FUN_00edcbcc), 0x11c5b7 (FUN_00efc556), 0x11fe61 (FUN_00effded), 0x120bf1 (unnamed), 0x1217dd (unnamed)
- Branch census: `{"calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:3, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133948

## Supported behavioral claims
A 6-instruction body over 21 retained bytes with 12 observed direct callers. Mnemonic profile: push:3, call:1, add:1, ret:1. Branch census: {"calls_indirect": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfc34b (FUN_00edc20e), 0xfc9a8 (FUN_00edc76a), 0xfca76 (unnamed), 0xfccc8 (FUN_00edcbcc), 0x11c5b7 (FUN_00efc556), 0x11fe61 (FUN_00effded). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21cf5e; no runtime behavior is claimed.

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
00ffcf5e push ecx
00ffcf5f push 0x104
00ffcf64 push 0xb690d98
00ffcf69 call dword ptr [0x1133948]
00ffcf6f add esp 0xc
00ffcf72 ret
```

## Acceptance
The per-RVA result in [acceptance-t508.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t508.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-508` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
