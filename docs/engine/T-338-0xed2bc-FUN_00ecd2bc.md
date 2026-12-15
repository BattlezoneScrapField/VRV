# FUN_00ecd2bc (0xed2bc)

- Ticket: T-338
- RVA: `0xed2bc` / VA: `0xecd2bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 10 instructions
- Body SHA256: `78defca97b0cc77015e013f67d9cef8ae036246632e5b12ea1989377118dfaca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xed2bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed2bc.txt`

<!-- procedure-contracts: 0xed2bc -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xac2bf (FUN_00e8c2bf)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, call:2, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xe8c2bf

## Supported behavioral claims
This body a 10-instruction body over 26 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, call:2, push:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xac2bf (FUN_00e8c2bf). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed2bc; no runtime behavior is claimed.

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
00ecd2bc push esi
00ecd2bd mov esi ecx
00ecd2bf mov ecx dword ptr [esi + 0x3c]
00ecd2c2 call 0xdeb37d
00ecd2c7 mov ecx dword ptr [esi + 0x34]
00ecd2ca mov edx eax
00ecd2cc call 0xe8c2bf
00ecd2d1 mov dword ptr [esi + 0x38] eax
00ecd2d4 pop esi
00ecd2d5 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
