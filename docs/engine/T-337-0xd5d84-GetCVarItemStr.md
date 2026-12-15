# GetCVarItemStr (0xd5d84)

- Ticket: T-337
- RVA: `0xd5d84` / VA: `0xeb5d84`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 130 bytes, decoded 130 bytes, 45 instructions
- Body SHA256: `78f3a7115cf94264925c644f196c8633896398bdbb2a3b500f6fab9c6b9b5cb5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd5d84.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5d84.txt`

<!-- procedure-contracts: 0xd5d84 -->

## Observed static contract
- Direct callees observed: 0x1d610e (FUN_00fb610e), 0x1df39d (FUN_00fbf39d), 0x10825 (FUN_00df0825), 0x3335b6 (FUN_011135b6), 0x3341ea (FUN_011141ea), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, call:6, push:5, xor:5, test:3, lea:3, cmp:2, add:2, sub:1, js:1, jl:1, cmovns:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xeb5da4, 0xeb5da6, 0xfb610e, 0xfbf39d, 0x118d92c, 0xdf0825, 0x11135b6

## Supported behavioral claims
This body a 45-instruction body over 130 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, call:6, push:5, xor:5, test:3, lea:3, cmp:2, add:2. Branch census: {"calls_direct": 6, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1d610e (FUN_00fb610e), 0x1df39d (FUN_00fbf39d), 0x10825 (FUN_00df0825), 0x3335b6 (FUN_011135b6), 0x3341ea (FUN_011141ea), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5d84; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00eb5d84 push ebp
00eb5d85 mov ebp esp
00eb5d87 sub esp 0x84
00eb5d8d mov eax dword ptr [0x123c034]
00eb5d92 xor eax ebp
00eb5d94 mov dword ptr [ebp - 4] eax
00eb5d97 push esi
00eb5d98 mov esi dword ptr [ebp + 0xc]
00eb5d9b test esi esi
00eb5d9d js 0xeb5da4
00eb5d9f cmp esi 8
00eb5da2 jl 0xeb5da6
00eb5da4 xor esi esi
00eb5da6 mov ecx dword ptr [ebp + 8]
00eb5da9 call 0xfb610e
00eb5dae mov ecx eax
00eb5db0 call 0xfbf39d
00eb5db5 xor ecx ecx
00eb5db7 test eax eax
00eb5db9 cmovns ecx eax
00eb5dbc add ecx 4
00eb5dbf lea eax [esi + ecx*8]
00eb5dc2 push eax
00eb5dc3 lea eax [ebp - 0x84]
00eb5dc9 push 0x118d92c
00eb5dce push eax
00eb5dcf call 0xdf0825
00eb5dd4 add esp 0xc
00eb5dd7 lea ecx [ebp - 0x84]
00eb5ddd call 0x11135b6
00eb5de2 pop esi
00eb5de3 test eax eax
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
