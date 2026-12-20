# FUN_01083fce (0x2a3fce)

- Ticket: T-654
- RVA: `0x2a3fce` / VA: `0x1083fce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 9 instructions
- Body SHA256: `a4f1a5857fd62ea24585634aff743a9dfbb6744e1c2b06a321296ffb943ea563`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-654-0x2a3fce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2a3fce.txt`

<!-- procedure-contracts: 0x2a3fce -->

## Observed static contract
- Direct callees observed: 0x9ed60 (__aullshr)
- Direct callers observed (1 total): 0x2ab0ef (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, call:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe7ed60

## Supported behavioral claims
A 9-instruction body over 30 retained bytes with 1 observed direct caller. Mnemonic profile: mov:4, push:1, call:1, xor:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x9ed60 (__aullshr). Direct callers (sample): 0x2ab0ef (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2a3fce; no runtime behavior is claimed.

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
01083fce push esi
01083fcf mov esi ecx
01083fd1 mov cl 0x20
01083fd3 mov eax dword ptr [esi + 0x450]
01083fd9 mov edx dword ptr [esi + 0x454]
01083fdf call 0xe7ed60
01083fe4 xor eax dword ptr [esi + 0x450]
01083fea pop esi
01083feb ret
```

## Acceptance
The per-RVA result in [acceptance-t654.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t654.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-654` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
