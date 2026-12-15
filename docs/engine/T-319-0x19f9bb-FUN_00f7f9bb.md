# FUN_00f7f9bb (0x19f9bb)

- Ticket: T-319
- RVA: `0x19f9bb` / VA: `0xf7f9bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 838 bytes, decoded 838 bytes, 215 instructions
- Body SHA256: `17a55ff15c2e8581eeaf454e8bae97e2cef87d89f93fa47cecb7d733cd3cf4bb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-319-0x19f9bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19f9bb.txt`

<!-- procedure-contracts: 0x19f9bb -->

## Observed static contract
- Direct callees observed: 0x1db336 (FUN_00fbb336), 0x1db3ee (FUN_00fbb3ee), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9)
- Direct callers observed (1 total): 0x196967 (FUN_00f768c1)
- Branch census: `{"calls_direct": 23, "calls_indirect": 4, "jumps_conditional": 26, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:51, call:27, push:25, cmp:22, je:17, movaps:10, jne:8, pop:7, movss:6, lea:6, xor:5, test:5
- SSE/FPU mnemonics: movss, mulss, subss
- Stack memory operands: 30
- Image immediates referenced: 0x123c034, 0xf7fa14, 0xfbb336, 0xfbb3ee, 0x123d730, 0x124a458, 0x124a448, 0xf7fa5e

## Supported behavioral claims
This body a 215-instruction body over 838 retained bytes with 1 observed direct callers. Mnemonic profile: mov:51, call:27, push:25, cmp:22, je:17, movaps:10, jne:8, pop:7. Branch census: {"calls_direct": 23, "calls_indirect": 4, "jumps_conditional": 26, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1db336 (FUN_00fbb336), 0x1db3ee (FUN_00fbb3ee), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9), 0x3338d9 (FUN_011138d9). Direct callers (sample): 0x196967 (FUN_00f768c1). SSE/FPU mnemonics: movss, mulss, subss. These are static observations from the retained linear decode of 0x19f9bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 215 instructions)
```asm
00f7f9bb push ebp
00f7f9bc mov ebp esp
00f7f9be and esp 0xfffffff0
00f7f9c1 sub esp 0xf8
00f7f9c7 mov eax dword ptr [0x123c034]
00f7f9cc xor eax esp
00f7f9ce mov dword ptr [esp + 0xf4] eax
00f7f9d5 cmp byte ptr [0x126e1cb] 0
00f7f9dc push esi
00f7f9dd push edi
00f7f9de je 0xf7fa14
00f7f9e0 mov ecx dword ptr [0x12a1a50]
00f7f9e6 push 1
00f7f9e8 push 0
00f7f9ea push dword ptr [0x126edcc]
00f7f9f0 push 0x29
00f7f9f2 call 0xfbb336
00f7f9f7 mov eax dword ptr [0x126d8c8]
00f7f9fc mov ecx dword ptr [0x12a1a50]
00f7fa02 push dword ptr [eax + 0x2e0]
00f7fa08 call 0xfbb3ee
00f7fa0d mov byte ptr [0x126e1cb] 0
00f7fa14 mov eax dword ptr [0x123d730]
00f7fa19 mov esi 0x124a458
00f7fa1e mov edi 0x124a448
00f7fa23 cmp dword ptr [eax*4 + 0xb65b730] 4
00f7fa2b jne 0xf7fa5e
00f7fa2d cmp byte ptr [0x126d990] 0
00f7fa34 je 0xf7fa4e
00f7fa36 mov eax dword ptr [0x123d768]
00f7fa3b cmp dword ptr [eax + 0x70] 0
00f7fa3f je 0xf7fa4e
```

## Acceptance
The per-RVA result in [acceptance-t319.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t319.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-319` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
