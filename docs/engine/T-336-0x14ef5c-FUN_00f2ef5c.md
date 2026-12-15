# FUN_00f2ef5c (0x14ef5c)

- Ticket: T-336
- RVA: `0x14ef5c` / VA: `0xf2ef5c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 7 instructions
- Body SHA256: `3adc40df158ec97a8b1eb929f573eb642537f25affcb582ec005df2faa5e3ec8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x14ef5c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14ef5c.txt`

<!-- procedure-contracts: 0x14ef5c -->

## Observed static contract
- Direct callees observed: 0x1c9aa (FUN_00dfc9aa)
- Direct callers observed (7 total): 0x19aeb4 (FUN_00f7aeae), 0x19f0b8 (FUN_00f7f09c), 0x19f0d1 (FUN_00f7f09c), 0x19fd4b (FUN_00f7fd01), 0x19ff08 (FUN_00f7fe7b), 0x1a95a6 (FUN_00f89590), 0x1b22f0 (FUN_00f9223e)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, test:1, je:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf2ef6e, 0xdfc9aa

## Supported behavioral claims
This body a 7-instruction body over 19 retained bytes with 7 observed direct callers. Mnemonic profile: mov:2, test:1, je:1, push:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1c9aa (FUN_00dfc9aa). Direct callers (sample): 0x19aeb4 (FUN_00f7aeae), 0x19f0b8 (FUN_00f7f09c), 0x19f0d1 (FUN_00f7f09c), 0x19fd4b (FUN_00f7fd01), 0x19ff08 (FUN_00f7fe7b), 0x1a95a6 (FUN_00f89590). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14ef5c; no runtime behavior is claimed.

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
00f2ef5c mov eax ecx
00f2ef5e mov ecx dword ptr [0x126d8ac]
00f2ef64 test ecx ecx
00f2ef66 je 0xf2ef6e
00f2ef68 push eax
00f2ef69 call 0xdfc9aa
00f2ef6e ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
