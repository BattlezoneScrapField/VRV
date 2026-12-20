# GetCVarItemInt (0xd5d04)

- Ticket: T-605
- RVA: `0xd5d04` / VA: `0xeb5d04`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 128 bytes, decoded 128 bytes, 46 instructions
- Body SHA256: `1039ad050bf939b0742a03452b94d197c3481a5eb2f1c23e76ae4fdf53769308`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5d04.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5d04.txt`

<!-- procedure-contracts: 0xd5d04 -->

## Observed static contract
- Direct callees observed: 0x1d610e (FUN_00fb610e), 0x1df39d (FUN_00fbf39d), 0x10825 (FUN_00df0825), 0x3335b6 (FUN_011135b6), 0x33426b (FUN_0111426b), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xd49ac (GetPlayerODF)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:11, push:6, call:6, xor:4, test:3, add:3, lea:2, pop:2, sub:1, js:1, cmp:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xeb5d27, 0xeb5d29, 0xfb610e, 0xfbf39d, 0x118d944, 0xdf0825, 0x11135b6

## Supported behavioral claims
A 46-instruction body over 128 retained bytes with 1 observed direct caller. Mnemonic profile: mov:11, push:6, call:6, xor:4, test:3, add:3, lea:2, pop:2, sub:1, js:1, cmp:1, jl:1. Branch census: {"calls_direct": 6, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1d610e (FUN_00fb610e), 0x1df39d (FUN_00fbf39d), 0x10825 (FUN_00df0825), 0x3335b6 (FUN_011135b6), 0x33426b (FUN_0111426b), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xd49ac (GetPlayerODF). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5d04; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00eb5d04 push ebp
00eb5d05 mov ebp esp
00eb5d07 sub esp 0x84
00eb5d0d mov eax dword ptr [0x123c034]
00eb5d12 xor eax ebp
00eb5d14 mov dword ptr [ebp - 4] eax
00eb5d17 push esi
00eb5d18 mov esi dword ptr [ebp + 0xc]
00eb5d1b push edi
00eb5d1c xor edi edi
00eb5d1e test esi esi
00eb5d20 js 0xeb5d27
00eb5d22 cmp esi 0x10
00eb5d25 jl 0xeb5d29
00eb5d27 mov esi edi
00eb5d29 mov ecx dword ptr [ebp + 8]
00eb5d2c call 0xfb610e
00eb5d31 mov ecx eax
00eb5d33 call 0xfbf39d
00eb5d38 xor ecx ecx
00eb5d3a test eax eax
00eb5d3c cmovns ecx eax
00eb5d3f lea eax [ebp - 0x84]
00eb5d45 add ecx 8
00eb5d48 shl ecx 4
00eb5d4b add ecx esi
00eb5d4d push ecx
00eb5d4e push 0x118d944
00eb5d53 push eax
00eb5d54 call 0xdf0825
00eb5d59 add esp 0xc
00eb5d5c lea ecx [ebp - 0x84]
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
