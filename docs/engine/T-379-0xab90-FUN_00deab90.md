# FUN_00deab90 (0xab90)

- Ticket: T-379
- RVA: `0xab90` / VA: `0xdeab90`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 8 instructions
- Body SHA256: `f2d37d6078bba8d4acf207d9a140cdcf83df345e1cff97300e1fe943040ed132`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xab90.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xab90.txt`

<!-- procedure-contracts: 0xab90 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (6 total): 0xae2b5 (FUN_00e8e278), 0xae537 (FUN_00e8e278), 0xae58c (FUN_00e8e278), 0x28b719 (FUN_0106b6cc), 0x28b8ad (FUN_0106b84d), 0x28c8e2 (FUN_0106c88a)
- Branch census: `{"jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: cmp:2, jne:2, ret:2, xor:1, mov:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeaba5, 0xdeaba5

## Supported behavioral claims
This body a 8-instruction body over 24 retained bytes with 6 observed direct callers. Mnemonic profile: cmp:2, jne:2, ret:2, xor:1, mov:1. Branch census: {"jumps_conditional": 2, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xae2b5 (FUN_00e8e278), 0xae537 (FUN_00e8e278), 0xae58c (FUN_00e8e278), 0x28b719 (FUN_0106b6cc), 0x28b8ad (FUN_0106b84d), 0x28c8e2 (FUN_0106c88a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xab90; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00deab90 cmp byte ptr [ecx + 0x888] 0
00deab97 jne 0xdeaba5
00deab99 cmp byte ptr [ecx + 0x889] 0
00deaba0 jne 0xdeaba5
00deaba2 xor al al
00deaba4 ret
00deaba5 mov al 1
00deaba7 ret
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
