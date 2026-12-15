# FUN_00ee6dbb (0x106dbb)

- Ticket: T-284
- RVA: `0x106dbb` / VA: `0xee6dbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 30 instructions
- Body SHA256: `c3bb78c21b95c09940ff811f9ad14b1cf6fef6a33239f4c6b4859a4dd8996c66`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-284-0x106dbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x106dbb.txt`

<!-- procedure-contracts: 0x106dbb -->

## Observed static contract
- Direct callees observed: 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966)
- Direct callers observed (1 total): 0x10717d (FUN_00ee7060)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, call:4, push:3, inc:3, pop:3, xor:2, test:2, jle:2, cmp:2, jl:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1247b38, 0x1113966, 0xee6e07, 0x1247b28, 0x1113966, 0xee6df7, 0x1247b28, 0x1113966

## Supported behavioral claims
This body a 30-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, call:4, push:3, inc:3, pop:3, xor:2, test:2, jle:2. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966). Direct callers (sample): 0x10717d (FUN_00ee7060). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x106dbb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00ee6dbb push ebx
00ee6dbc mov ebx dword ptr [0x126b39c]
00ee6dc2 mov ecx 0x1247b38
00ee6dc7 push esi
00ee6dc8 xor esi esi
00ee6dca call 0x1113966
00ee6dcf test eax eax
00ee6dd1 jle 0xee6e07
00ee6dd3 push edi
00ee6dd4 mov ecx 0x1247b28
00ee6dd9 xor edi edi
00ee6ddb call 0x1113966
00ee6de0 test eax eax
00ee6de2 jle 0xee6df7
00ee6de4 mov byte ptr [ebx] 0xff
00ee6de7 mov ecx 0x1247b28
00ee6dec inc ebx
00ee6ded inc edi
00ee6dee call 0x1113966
00ee6df3 cmp edi eax
00ee6df5 jl 0xee6de4
00ee6df7 mov ecx 0x1247b38
00ee6dfc inc esi
00ee6dfd call 0x1113966
00ee6e02 cmp esi eax
00ee6e04 jl 0xee6dd4
00ee6e06 pop edi
00ee6e07 pop esi
00ee6e08 pop ebx
00ee6e09 ret
```

## Acceptance
The per-RVA result in [acceptance-t284.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t284.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-284` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
