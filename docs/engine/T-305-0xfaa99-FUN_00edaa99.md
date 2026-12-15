# FUN_00edaa99 (0xfaa99)

- Ticket: T-305
- RVA: `0xfaa99` / VA: `0xedaa99`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 489 bytes, decoded 489 bytes, 89 instructions
- Body SHA256: `5277fa77194612c045150f92d712f38046fc012b8196bb6bff9ef0f03989a050`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfaa99.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfaa99.txt`

<!-- procedure-contracts: 0xfaa99 -->

## Observed static contract
- Direct callees observed: 0x265e80 (FUN_01045e80), 0xfac91 (FUN_00edac91), 0x27057c (FUN_0105057c), 0x2705e2 (FUN_010505e2), 0x27061d (FUN_0105061d)
- Direct callers observed (3 total): 0x6c9af (FUN_00e4c6a2), 0x26e89c (FUN_0104bf7a), 0x2f5e79 (FUN_010d48d0)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: movss:22, mov:17, push:10, movaps:6, call:6, mulss:6, and:5, movups:4, movsd:4, pop:3, add:2, sub:1
- SSE/FPU mnemonics: movsd, movss, mulss
- Stack memory operands: 9
- Image immediates referenced: 0x11fdef0, 0x1192754, 0x11fdef0, 0x11fdef0, 0x1133958, 0x11fdf40, 0x1045e80, 0xedac91

## Supported behavioral claims
This body a 89-instruction body over 489 retained bytes with 3 observed direct callers. Mnemonic profile: movss:22, mov:17, push:10, movaps:6, call:6, mulss:6, and:5, movups:4. Branch census: {"calls_direct": 5, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x265e80 (FUN_01045e80), 0xfac91 (FUN_00edac91), 0x27057c (FUN_0105057c), 0x2705e2 (FUN_010505e2), 0x27061d (FUN_0105061d). Direct callers (sample): 0x6c9af (FUN_00e4c6a2), 0x26e89c (FUN_0104bf7a), 0x2f5e79 (FUN_010d48d0). SSE/FPU mnemonics: movsd, movss, mulss. These are static observations from the retained linear decode of 0xfaa99; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 89 instructions)
```asm
00edaa99 push ebp
00edaa9a mov ebp esp
00edaa9c sub esp 0x18
00edaa9f movaps xmm0 xmmword ptr [0x11fdef0]
00edaaa6 and dword ptr [0x629f4d0] 0
00edaaad and dword ptr [0x629f4e8] 0
00edaab4 and dword ptr [0x629f4ec] 0
00edaabb and dword ptr [0x126af10] 0
00edaac2 push ebx
00edaac3 push esi
00edaac4 push edi
00edaac5 push -1
00edaac7 movups xmmword ptr [0x629f45c] xmm0
00edaace push 0x1192754
00edaad3 movaps xmm0 xmmword ptr [0x11fdef0]
00edaada movups xmmword ptr [0x629f46c] xmm0
00edaae1 push 0x20
00edaae3 movaps xmm0 xmmword ptr [0x11fdef0]
00edaaea push 0x126aef0
00edaaef mov dword ptr [0x629f44c] 0x41c00000
00edaaf9 mov dword ptr [0x629f450] 0x41400000
00edab03 mov dword ptr [0x629f4d4] 0x42c80000
00edab0d mov dword ptr [0x629f4cc] 0x42480000
00edab17 mov dword ptr [0x629f480] 0x42480000
00edab21 mov word ptr [0x629f4a5] 0x8080
00edab2a mov byte ptr [0x629f4a4] 0x80
00edab31 mov byte ptr [0x629f4a7] 0xff
00edab38 movups xmmword ptr [0x629f430] xmm0
00edab3f mov dword ptr [0x629f440] 0x43480000
00edab49 mov dword ptr [0x629f444] 0x43960000
00edab53 mov dword ptr [0x629f448] 0x43960000
00edab5d call dword ptr [0x1133958]
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
