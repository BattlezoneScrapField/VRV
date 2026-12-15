# FUN_00e9f3bc (0xbf3bc)

- Ticket: T-338
- RVA: `0xbf3bc` / VA: `0xe9f3bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `e865995ee726936d3114d0b1f4bd75af647c774b57f05711b297fae1d0b4c5b3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xbf3bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbf3bc.txt`

<!-- procedure-contracts: 0xbf3bc -->

## Observed static contract
- Direct callees observed: 0xbf938 (FUN_00e9f938)
- Direct callers observed (1 total): 0xbf3f9 (FUN_00e9f3d0)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe9f938, 0x1189240

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xbf938 (FUN_00e9f938). Direct callers (sample): 0xbf3f9 (FUN_00e9f3d0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbf3bc; no runtime behavior is claimed.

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
00e9f3bc call 0xe9f938
00e9f3c1 mov dword ptr [ecx] 0x1189240
00e9f3c7 mov eax ecx
00e9f3c9 ret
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
