# FUN_00ed09ca (0xf09ca)

- Ticket: T-331
- RVA: `0xf09ca` / VA: `0xed09ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 175 bytes, decoded 175 bytes, 41 instructions
- Body SHA256: `91d615dec7d0cff52bcf961e20a7c949d7c6d40c1a3c0fe0ceecab112741bc63`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xf09ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf09ca.txt`

<!-- procedure-contracts: 0xf09ca -->

## Observed static contract
- Direct callees observed: 0xf2fc5 (FUN_00ed2fc5)
- Direct callers observed (1 total): 0xf0840 (FUN_00ed0815)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: movss:11, je:3, subss:3, mulss:3, mov:2, cmp:2, test:2, addss:2, leave:2, ret:2, push:1, sub:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 8
- Image immediates referenced: 0xed0a75, 0xed0a75, 0xed0a75, 0xed0a21, 0xed0a2e, 0xed2fc5, 0x11fd768

## Supported behavioral claims
This body a 41-instruction body over 175 retained bytes with 1 observed direct callers. Mnemonic profile: movss:11, je:3, subss:3, mulss:3, mov:2, cmp:2, test:2, addss:2. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): 0xf2fc5 (FUN_00ed2fc5). Direct callers (sample): 0xf0840 (FUN_00ed0815). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xf09ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00ed09ca push ebp
00ed09cb mov ebp esp
00ed09cd sub esp 0xc
00ed09d0 cmp dword ptr [ecx + 4] 0
00ed09d4 je 0xed0a75
00ed09da cmp dword ptr [ecx + 0xa4] 1
00ed09e1 je 0xed0a75
00ed09e7 test dword ptr [ecx + 0x7c] 0x400
00ed09ee jne 0xed0a75
00ed09f4 mov eax dword ptr [0x13dc298]
00ed09f9 test eax eax
00ed09fb je 0xed0a21
00ed09fd movss xmm0 dword ptr [eax + 0xc0]
00ed0a05 movss dword ptr [ebp - 4] xmm0
00ed0a0a movss xmm0 dword ptr [eax + 0xc4]
00ed0a12 movss dword ptr [ebp - 8] xmm0
00ed0a17 movss xmm0 dword ptr [eax + 0xc8]
00ed0a1f jmp 0xed0a2e
00ed0a21 xorps xmm0 xmm0
00ed0a24 movss dword ptr [ebp - 4] xmm0
00ed0a29 movss dword ptr [ebp - 8] xmm0
00ed0a2e movss dword ptr [ebp - 0xc] xmm0
00ed0a33 call 0xed2fc5
00ed0a38 movss xmm1 dword ptr [eax]
00ed0a3c movss xmm2 dword ptr [eax + 4]
00ed0a41 subss xmm2 dword ptr [ebp - 8]
00ed0a46 subss xmm1 dword ptr [ebp - 4]
00ed0a4b movss xmm0 dword ptr [eax + 8]
00ed0a50 subss xmm0 dword ptr [ebp - 0xc]
00ed0a55 mulss xmm2 xmm2
00ed0a59 mulss xmm1 xmm1
00ed0a5d mulss xmm0 xmm0
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
