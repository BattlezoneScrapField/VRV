# FUN_00ebda64 (0xdda64)

- Ticket: T-332
- RVA: `0xdda64` / VA: `0xebda64`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 67 bytes, decoded 67 bytes, 17 instructions
- Body SHA256: `a5cce91ea3ac5d9d088de038f5809ede276f82c7507d8ca0eab4a7c29e8051b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdda64.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdda64.txt`

<!-- procedure-contracts: 0xdda64 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xc384c (FUN_00ea384c), 0x1568dc (FUN_00f368dc), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xde243 (FUN_00ebe080)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:6, push:4, call:4, movss:1, and:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 6
- Image immediates referenced: 0x111eddb, 0xe539f5, 0x11fd5e4, 0xea384c, 0x118e628, 0xf368dc, 0xe539be

## Supported behavioral claims
This body a 17-instruction body over 67 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:4, call:4, movss:1, and:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xc384c (FUN_00ea384c), 0x1568dc (FUN_00f368dc), 0x739be (__EH_epilog3). Direct callers (sample): 0xde243 (FUN_00ebe080). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xdda64; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00ebda64 push 4
00ebda66 mov eax 0x111eddb
00ebda6b call 0xe539f5
00ebda70 mov esi ecx
00ebda72 mov dword ptr [ebp - 0x10] esi
00ebda75 push dword ptr [ebp + 0xc]
00ebda78 movss xmm3 dword ptr [0x11fd5e4]
00ebda80 push dword ptr [ebp + 8]
00ebda83 call 0xea384c
00ebda88 and dword ptr [ebp - 4] 0
00ebda8c push dword ptr [ebp + 0xc]
00ebda8f mov ecx dword ptr [ebp + 8]
00ebda92 mov dword ptr [esi] 0x118e628
00ebda98 call 0xf368dc
00ebda9d mov eax esi
00ebda9f call 0xe539be
00ebdaa4 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
