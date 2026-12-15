# FUN_00deebda (0xebda)

- Ticket: T-334
- RVA: `0xebda` / VA: `0xdeebda`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `cde8141bf927539db54f46e195ee065ff5006ca046e30dfe5ca8c6f5abb72ccf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xebda.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xebda.txt`

<!-- procedure-contracts: 0xebda -->

## Observed static contract
- Direct callees observed: 0xbf8ef (FUN_00e9f8ef), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9f8ef, 0xdeec08, 0xdeebfe, 0x110c88b, 0xdeec08, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbf8ef (FUN_00e9f8ef), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xebda; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00deebda push ebp
00deebdb mov ebp esp
00deebdd push esi
00deebde mov esi ecx
00deebe0 call 0xe9f8ef
00deebe5 test byte ptr [ebp + 8] 1
00deebe9 je 0xdeec08
00deebeb test byte ptr [ebp + 8] 4
00deebef jne 0xdeebfe
00deebf1 push esi
00deebf2 mov ecx 0x14ad100
00deebf7 call 0x110c88b
00deebfc jmp 0xdeec08
00deebfe push 0x60
00deec00 push esi
00deec01 call 0xdeabb0
00deec06 pop ecx
00deec07 pop ecx
00deec08 mov eax esi
00deec0a pop esi
00deec0b pop ebp
00deec0c ret 4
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
