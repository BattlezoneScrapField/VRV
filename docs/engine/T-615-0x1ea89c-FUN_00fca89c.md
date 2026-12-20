# FUN_00fca89c (0x1ea89c)

- Ticket: T-615
- RVA: `0x1ea89c` / VA: `0xfca89c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 6 instructions
- Body SHA256: `949449901af79bf74eaedabd1827b53f12f4854f2531f629db5a07c5dcc84b71`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-615-0x1ea89c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea89c.txt`

<!-- procedure-contracts: 0x1ea89c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1cb69d (FUN_00fab59f), 0x1cc545 (FUN_00fac29f), 0x1ccbc0 (FUN_00facaf3)
- Branch census: `{"jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: cmp:2, ja:1, jne:1, mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfca8b0, 0xfca8b0

## Supported behavioral claims
A 6-instruction body over 21 retained bytes with 3 observed direct callers. Mnemonic profile: cmp:2, ja:1, jne:1, mov:1, ret:1. Branch census: {"jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1cb69d (FUN_00fab59f), 0x1cc545 (FUN_00fac29f), 0x1ccbc0 (FUN_00facaf3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea89c; no runtime behavior is claimed.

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
00fca89c cmp ecx 1
00fca89f ja 0xfca8b0
00fca8a1 cmp byte ptr [ecx + 0xb674484] 0
00fca8a8 jne 0xfca8b0
00fca8aa mov byte ptr [ecx + 0xb6746ac] dl
00fca8b0 ret
```

## Acceptance
The per-RVA result in [acceptance-t615.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t615.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-615` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
