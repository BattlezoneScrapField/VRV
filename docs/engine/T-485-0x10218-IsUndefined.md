# IsUndefined (0x10218)

- Ticket: T-485
- RVA: `0x10218` / VA: `0xdf0218`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 13 instructions
- Body SHA256: `2bb693b7b78d046f381dcebe3686419d103a6a53b21b7acd54888be7a9146117`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-485-0x10218.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10218.txt`

<!-- procedure-contracts: 0x10218 -->

## Observed static contract
- Direct callees observed: 0x292536 (FUN_01072536), 0x292551 (FUN_01072551)
- Direct callers observed (5 total): 0x2a2f46 (unnamed), 0x2a6b2c (FUN_01086b12), 0x2aa4d8 (FUN_0108a4a1), 0x2aa575 (FUN_0108a52d), 0x2aa718 (FUN_0108a6ca)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: push:2, call:2, test:2, je:2, ret:2, add:1, mov:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1246a50, 0x1072536, 0xdf023a, 0x1246a3c, 0x1072551, 0xdf023a

## Supported behavioral claims
A 13-instruction body over 37 retained bytes with 5 observed direct callers. Mnemonic profile: push:2, call:2, test:2, je:2, ret:2, add:1, mov:1, xor:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0x292536 (FUN_01072536), 0x292551 (FUN_01072551). Direct callers (sample): 0x2a2f46 (unnamed), 0x2a6b2c (FUN_01086b12), 0x2aa4d8 (FUN_0108a4a1), 0x2aa575 (FUN_0108a52d), 0x2aa718 (FUN_0108a6ca). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10218; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00df0218 push 0x1246a50
00df021d call 0x1072536
00df0222 test al al
00df0224 je 0xdf023a
00df0226 push 0x1246a3c
00df022b add ecx 0x10
00df022e call 0x1072551
00df0233 test al al
00df0235 je 0xdf023a
00df0237 mov al 1
00df0239 ret
00df023a xor al al
00df023c ret
```

## Acceptance
The per-RVA result in [acceptance-t485.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t485.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-485` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
