# FUN_00deebb8 (0xebb8)

- Ticket: T-334
- RVA: `0xebb8` / VA: `0xdeebb8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `f10b0224f5f4b5fb596ffc52a5f9751222813896f5396d87b63fb0fd3da9f3a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xebb8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xebb8.txt`

<!-- procedure-contracts: 0xebb8 -->

## Observed static contract
- Direct callees observed: 0xbf8ef (FUN_00e9f8ef), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe9f8ef, 0xdeebd3, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xbf8ef (FUN_00e9f8ef), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xebb8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00deebb8 push ebp
00deebb9 mov ebp esp
00deebbb push esi
00deebbc mov esi ecx
00deebbe call 0xe9f8ef
00deebc3 test byte ptr [ebp + 8] 1
00deebc7 je 0xdeebd3
00deebc9 push 0x60
00deebcb push esi
00deebcc call 0xe52e8d
00deebd1 pop ecx
00deebd2 pop ecx
00deebd3 mov eax esi
00deebd5 pop esi
00deebd6 pop ebp
00deebd7 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
