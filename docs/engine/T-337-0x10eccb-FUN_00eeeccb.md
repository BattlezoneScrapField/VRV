# FUN_00eeeccb (0x10eccb)

- Ticket: T-337
- RVA: `0x10eccb` / VA: `0xeeeccb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 30 instructions
- Body SHA256: `5186779338ec9e9620640638c2756722420aa8406cb5e1b58a62e6a056d1ddab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x10eccb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10eccb.txt`

<!-- procedure-contracts: 0x10eccb -->

## Observed static contract
- Direct callees observed: 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966)
- Direct callers observed (1 total): 0x10f0e0 (FUN_00eeef7d)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, call:4, push:3, inc:3, pop:3, xor:2, test:2, jle:2, cmp:2, jl:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1247cb8, 0x1113966, 0xeeed17, 0x1247ca8, 0x1113966, 0xeeed07, 0x1247ca8, 0x1113966

## Supported behavioral claims
This body a 30-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, call:4, push:3, inc:3, pop:3, xor:2, test:2, jle:2. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966). Direct callers (sample): 0x10f0e0 (FUN_00eeef7d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10eccb; no runtime behavior is claimed.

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
00eeeccb push ebx
00eeeccc mov ebx dword ptr [0x126c0f8]
00eeecd2 mov ecx 0x1247cb8
00eeecd7 push esi
00eeecd8 xor esi esi
00eeecda call 0x1113966
00eeecdf test eax eax
00eeece1 jle 0xeeed17
00eeece3 push edi
00eeece4 mov ecx 0x1247ca8
00eeece9 xor edi edi
00eeeceb call 0x1113966
00eeecf0 test eax eax
00eeecf2 jle 0xeeed07
00eeecf4 mov byte ptr [ebx] 0xff
00eeecf7 mov ecx 0x1247ca8
00eeecfc inc ebx
00eeecfd inc edi
00eeecfe call 0x1113966
00eeed03 cmp edi eax
00eeed05 jl 0xeeecf4
00eeed07 mov ecx 0x1247cb8
00eeed0c inc esi
00eeed0d call 0x1113966
00eeed12 cmp esi eax
00eeed14 jl 0xeeece4
00eeed16 pop edi
00eeed17 pop esi
00eeed18 pop ebx
00eeed19 ret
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
