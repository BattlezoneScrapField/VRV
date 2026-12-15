# FUN_00f1aab6 (0x13aab6)

- Ticket: T-337
- RVA: `0x13aab6` / VA: `0xf1aab6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 9 instructions
- Body SHA256: `0e6facaf719650ca5b4022a63aeab620a46ed363f0f9a0461cdf79f62884da6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x13aab6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13aab6.txt`

<!-- procedure-contracts: 0x13aab6 -->

## Observed static contract
- Direct callees observed: 0x138c63 (FUN_00f18c63)
- Direct callers observed (2 total): 0xb6998 (FUN_00e9692f), 0xb78d4 (FUN_00e97774)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: ret:2, mov:2, cmp:1, jne:1, xor:1, and:1, call:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf1aac2, 0xf18c63

## Supported behavioral claims
This body a 9-instruction body over 34 retained bytes with 2 observed direct callers. Mnemonic profile: ret:2, mov:2, cmp:1, jne:1, xor:1, and:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x138c63 (FUN_00f18c63). Direct callers (sample): 0xb6998 (FUN_00e9692f), 0xb78d4 (FUN_00e97774). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13aab6; no runtime behavior is claimed.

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
00f1aab6 cmp dword ptr [ecx + 0x934] 0
00f1aabd jne 0xf1aac2
00f1aabf xor al al
00f1aac1 ret
00f1aac2 and dword ptr [ecx + 0x954] 0
00f1aac9 mov byte ptr [ecx + 0x949] 1
00f1aad0 call 0xf18c63
00f1aad5 mov al 1
00f1aad7 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
