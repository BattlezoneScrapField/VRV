# FUN_00dfe1ef (0x1e1ef)

- Ticket: T-332
- RVA: `0x1e1ef` / VA: `0xdfe1ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 10 instructions
- Body SHA256: `35994450f9613206d00ceb2e572360c73e883acd9f08ff67d972503c87821f8d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1e1ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e1ef.txt`

<!-- procedure-contracts: 0x1e1ef -->

## Observed static contract
- Direct callees observed: 0x1e27b (FUN_00dfe27b), 0xb26e (FUN_00deb26e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:3, pop:3, call:2, mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdfe27b, 0xdeb26e

## Supported behavioral claims
This body a 10-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, pop:3, call:2, mov:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x1e27b (FUN_00dfe27b), 0xb26e (FUN_00deb26e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e1ef; no runtime behavior is claimed.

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
00dfe1ef push esi
00dfe1f0 mov esi ecx
00dfe1f2 call 0xdfe27b
00dfe1f7 push 0x4c
00dfe1f9 push dword ptr [esi]
00dfe1fb call 0xdeb26e
00dfe200 pop ecx
00dfe201 pop ecx
00dfe202 pop esi
00dfe203 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
