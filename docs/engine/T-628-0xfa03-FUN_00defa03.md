# FUN_00defa03 (0xfa03)

- Ticket: T-628
- RVA: `0xfa03` / VA: `0xdefa03`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 3 bytes, decoded 3 bytes, 2 instructions
- Body SHA256: `4bc724f3b1d0caf4fe369c18cba3102e6c4ea057f63fe1587e3973134a7f755e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-628-0xfa03.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfa03.txt`

<!-- procedure-contracts: 0xfa03 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x7378d (unnamed), 0x737ed (unnamed), 0x73807 (unnamed), 0x7382b (unnamed)
- Branch census: `{"returns": 1}`
- Mnemonic profile: xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 2-instruction body over 3 retained bytes with 4 observed direct callers. Mnemonic profile: xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x7378d (unnamed), 0x737ed (unnamed), 0x73807 (unnamed), 0x7382b (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfa03; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 2 instructions)
```asm
00defa03 xor eax eax
00defa05 ret
```

## Acceptance
The per-RVA result in [acceptance-t628.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t628.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-628` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
