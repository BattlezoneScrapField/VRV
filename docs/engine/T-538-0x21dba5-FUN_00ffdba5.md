# FUN_00ffdba5 (0x21dba5)

- Ticket: T-538
- RVA: `0x21dba5` / VA: `0xffdba5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 12 instructions
- Body SHA256: `8f75b1cef78667552d4c220228a9f803bf2f41fb7d6931bd68832021a7f278c2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-538-0x21dba5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21dba5.txt`

<!-- procedure-contracts: 0x21dba5 -->

## Observed static contract
- Direct callees observed: 0x21f83f (FUN_00fff83f)
- Direct callers observed (3 total): 0x67679 (FUN_00e468c1), 0xfd0d1 (FUN_00edd055), 0x21d117 (FUN_00ffcf79)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, call:1, test:1, cmove:1, xor:1, inc:1, cmp:1, cmovg:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfff83f, 0x12570ac

## Supported behavioral claims
A 12-instruction body over 35 retained bytes with 3 observed direct callers. Mnemonic profile: mov:2, push:1, call:1, test:1, cmove:1, xor:1, inc:1, cmp:1, cmovg:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x21f83f (FUN_00fff83f). Direct callers (sample): 0x67679 (FUN_00e468c1), 0xfd0d1 (FUN_00edd055), 0x21d117 (FUN_00ffcf79). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21dba5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00ffdba5 push ecx
00ffdba6 mov ecx dword ptr [0x12a2ec0]
00ffdbac call 0xfff83f
00ffdbb1 mov eax dword ptr [eax + 0x50]
00ffdbb4 test eax eax
00ffdbb6 cmove eax dword ptr [0x12570ac]
00ffdbbd xor ecx ecx
00ffdbbf inc ecx
00ffdbc0 cmp eax 3
00ffdbc3 cmovg eax ecx
00ffdbc6 pop ecx
00ffdbc7 ret
```

## Acceptance
The per-RVA result in [acceptance-t538.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t538.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-538` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
