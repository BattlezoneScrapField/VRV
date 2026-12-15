# FUN_00e1fbb0 (0x3fbb0)

- Ticket: T-333
- RVA: `0x3fbb0` / VA: `0xe1fbb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 9 instructions
- Body SHA256: `d366af610ebfca9da0cebb2bb6c5f6e38decb8e6943804fe68099f706741b0a5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x3fbb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3fbb0.txt`

<!-- procedure-contracts: 0x3fbb0 -->

## Observed static contract
- Direct callees observed: 0x275c24 (FUN_01055c24), 0x32c88b (FUN_0110c88b)
- Direct callers observed (4 total): 0x275475 (FUN_01055463), 0x27548c (FUN_01055463), 0x2754a3 (FUN_01055463), 0x2754ba (FUN_01055463)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:3, push:2, call:2, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1055c24, 0x110c88b

## Supported behavioral claims
This body a 9-instruction body over 25 retained bytes with 4 observed direct callers. Mnemonic profile: mov:3, push:2, call:2, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x275c24 (FUN_01055c24), 0x32c88b (FUN_0110c88b). Direct callers (sample): 0x275475 (FUN_01055463), 0x27548c (FUN_01055463), 0x2754a3 (FUN_01055463), 0x2754ba (FUN_01055463). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3fbb0; no runtime behavior is claimed.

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
00e1fbb0 push esi
00e1fbb1 mov esi ecx
00e1fbb3 call 0x1055c24
00e1fbb8 push esi
00e1fbb9 mov ecx 0x65ed940
00e1fbbe call 0x110c88b
00e1fbc3 mov eax esi
00e1fbc5 pop esi
00e1fbc6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
