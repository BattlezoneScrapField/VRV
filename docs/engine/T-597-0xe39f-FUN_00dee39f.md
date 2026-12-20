# FUN_00dee39f (0xe39f)

- Ticket: T-597
- RVA: `0xe39f` / VA: `0xdee39f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 7 instructions
- Body SHA256: `4e500db39673b75a705134f8ab4bbd03f09d651b5aa1a1fb5b2098f61cfdd561`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-597-0xe39f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe39f.txt`

<!-- procedure-contracts: 0xe39f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (17 total): 0xe3de (FUN_00dee3b5), 0x13555b (FUN_00f15384), 0x15257e (FUN_00f31e54), 0x152b71 (FUN_00f3270f), 0x1560a8 (FUN_00f36076), 0x16f252 (FUN_00f4f1d0), 0x16fcf3 (FUN_00f4fc81), 0x1704e5 (FUN_00f50475)
- Branch census: `{"jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, ret:2, test:1, jne:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdee3af, 0x1258280

## Supported behavioral claims
A 7-instruction body over 22 retained bytes with 17 observed direct callers. Mnemonic profile: mov:2, ret:2, test:1, jne:1, add:1. Branch census: {"jumps_conditional": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xe3de (FUN_00dee3b5), 0x13555b (FUN_00f15384), 0x15257e (FUN_00f31e54), 0x152b71 (FUN_00f3270f), 0x1560a8 (FUN_00f36076), 0x16f252 (FUN_00f4f1d0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe39f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00dee39f mov eax dword ptr [ecx + 0x150]
00dee3a5 test eax eax
00dee3a7 jne 0xdee3af
00dee3a9 mov eax 0x1258280
00dee3ae ret
00dee3af add eax 0x2c0
00dee3b4 ret
```

## Acceptance
The per-RVA result in [acceptance-t597.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t597.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-597` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
