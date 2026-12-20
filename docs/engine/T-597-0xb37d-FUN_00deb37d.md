# FUN_00deb37d (0xb37d)

- Ticket: T-597
- RVA: `0xb37d` / VA: `0xdeb37d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 7 instructions
- Body SHA256: `8d20f2368157eb408476d6cc8894027c1c0b9f3e038c70ccfe32279818358db1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-597-0xb37d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb37d.txt`

<!-- procedure-contracts: 0xb37d -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (381 total): 0xa0474 (FUN_00e8018c), 0xa4623 (FUN_00e845c5), 0xa4807 (FUN_00e845c5), 0xa4a7b (FUN_00e84a0e), 0xa4d33 (FUN_00e84a0e), 0xa5f1b (FUN_00e85dbd), 0xa7e94 (unnamed), 0xa7ef9 (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: test:2, je:2, call:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf36c88, 0xdeb392, 0xdeb394

## Supported behavioral claims
A 7-instruction body over 24 retained bytes with 381 observed direct callers. Mnemonic profile: test:2, je:2, call:1, xor:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): 0xa0474 (FUN_00e8018c), 0xa4623 (FUN_00e845c5), 0xa4807 (FUN_00e845c5), 0xa4a7b (FUN_00e84a0e), 0xa4d33 (FUN_00e84a0e), 0xa5f1b (FUN_00e85dbd). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb37d; no runtime behavior is claimed.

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
00deb37d call 0xf36c88
00deb382 test eax eax
00deb384 je 0xdeb392
00deb386 test dword ptr [eax + 0x2e8] 0x400
00deb390 je 0xdeb394
00deb392 xor eax eax
00deb394 ret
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
