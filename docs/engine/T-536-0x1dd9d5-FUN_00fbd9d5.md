# FUN_00fbd9d5 (0x1dd9d5)

- Ticket: T-536
- RVA: `0x1dd9d5` / VA: `0xfbd9d5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 31 instructions
- Body SHA256: `c7b3020a2402714128889714cde19f527875dfe23bae42bcb0e7631dcbba3e0a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-536-0x1dd9d5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd9d5.txt`

<!-- procedure-contracts: 0x1dd9d5 -->

## Observed static contract
- Direct callees observed: 0x1bf1e2 (FUN_00f9f1e2), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (1 total): 0x1eaf21 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:6, push:4, pop:4, add:3, and:2, call:2, xor:2, cmp:2, test:1, jle:1, je:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf9f1e2, 0xfbda24, 0xfbda19, 0xf9f1e2, 0xfbd9f6

## Supported behavioral claims
A 31-instruction body over 82 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, push:4, pop:4, add:3, and:2, call:2, xor:2, cmp:2, test:1, jle:1, je:1, inc:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1bf1e2 (FUN_00f9f1e2), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): 0x1eaf21 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd9d5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00fbd9d5 push esi
00fbd9d6 push edi
00fbd9d7 push ecx
00fbd9d8 mov ecx dword ptr [0xb65cdfc]
00fbd9de mov eax esp
00fbd9e0 and dword ptr [eax] 0
00fbd9e3 call 0xf9f1e2
00fbd9e8 mov eax dword ptr [0x129aa58]
00fbd9ed xor edi edi
00fbd9ef pop ecx
00fbd9f0 test eax eax
00fbd9f2 jle 0xfbda24
00fbd9f4 xor esi esi
00fbd9f6 mov ecx dword ptr [0x129aa54]
00fbd9fc cmp byte ptr [esi + ecx + 0x10] 0
00fbda01 je 0xfbda19
00fbda03 push ecx
00fbda04 mov eax esp
00fbda06 add ecx 0x14
00fbda09 add ecx esi
00fbda0b and dword ptr [eax] 0
00fbda0e call 0xf9f1e2
00fbda13 mov eax dword ptr [0x129aa58]
00fbda18 pop ecx
00fbda19 inc edi
00fbda1a add esi 0xf70
00fbda20 cmp edi eax
00fbda22 jl 0xfbd9f6
00fbda24 pop edi
00fbda25 pop esi
00fbda26 ret
```

## Acceptance
The per-RVA result in [acceptance-t536.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t536.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-536` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
