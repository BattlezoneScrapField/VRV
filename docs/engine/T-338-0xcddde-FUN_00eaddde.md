# FUN_00eaddde (0xcddde)

- Ticket: T-338
- RVA: `0xcddde` / VA: `0xeaddde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 52 bytes, decoded 52 bytes, 16 instructions
- Body SHA256: `b488219b51e6c68af783787453b06506870571b31ed3ad86c0066800a0f31f52`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcddde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcddde.txt`

<!-- procedure-contracts: 0xcddde -->

## Observed static contract
- Direct callees observed: 0xc384c (FUN_00ea384c)
- Direct callers observed (1 total): 0xce0ac (FUN_00eae017)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, movss:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0x11fd5f8, 0xea384c, 0x118c06c

## Supported behavioral claims
This body a 16-instruction body over 52 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:5, movss:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xc384c (FUN_00ea384c). Direct callers (sample): 0xce0ac (FUN_00eae017). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xcddde; no runtime behavior is claimed.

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
00eaddde push ebp
00eadddf mov ebp esp
00eadde1 push ecx
00eadde2 movss xmm3 dword ptr [0x11fd5f8]
00eaddea push esi
00eaddeb push dword ptr [ebp + 0xc]
00eaddee mov esi ecx
00eaddf0 push dword ptr [ebp + 8]
00eaddf3 mov dword ptr [ebp - 4] esi
00eaddf6 call 0xea384c
00eaddfb mov dword ptr [esi] 0x118c06c
00eade01 mov eax esi
00eade03 mov dword ptr [esi + 0x110] 0x40a00000
00eade0d pop esi
00eade0e leave
00eade0f ret 8
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
