# CameraReady (0xda650)

- Ticket: T-605
- RVA: `0xda650` / VA: `0xeba650`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 121 bytes, decoded 121 bytes, 26 instructions
- Body SHA256: `4db6a3705bc6055e5ed9f1e2209ec8532d22e59ae6cf20a0279d40f9fef677e9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda650.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda650.txt`

<!-- procedure-contracts: 0xda650 -->

## Observed static contract
- Direct callees observed: 0x117585 (FUN_00ef7585), 0x1962c8 (FUN_00f762c8), 0x19609b (FUN_00f7609b), 0x195f80 (FUN_00f75f80)
- Direct callers observed (3 total): 0xb0e24 (FUN_00e90e04), 0xb0e38 (FUN_00e90e04), 0xb120e (FUN_00e90e04)
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, call:5, and:3, push:3, pop:2, movss:2, cmp:1, jne:1, addss:1, inc:1, ret:1
- SSE/FPU mnemonics: addss, movss
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xeba6c6, 0x11fd330, 0xef7585, 0x124861c, 0xf762c8, 0xf7609b, 0xf75f80

## Supported behavioral claims
A 26-instruction body over 121 retained bytes with 3 observed direct callers. Mnemonic profile: mov:6, call:5, and:3, push:3, pop:2, movss:2, cmp:1, jne:1, addss:1, inc:1, ret:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x117585 (FUN_00ef7585), 0x1962c8 (FUN_00f762c8), 0x19609b (FUN_00f7609b), 0x195f80 (FUN_00f75f80). Direct callers (sample): 0xb0e24 (FUN_00e90e04), 0xb0e38 (FUN_00e90e04), 0xb120e (FUN_00e90e04). SSE/FPU mnemonics: addss, movss. These are static observations from the retained linear decode of 0xda650; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eba650 cmp dword ptr [0x123d730] 0
00eba657 jne 0xeba6c6
00eba659 and dword ptr [0x188fe6c] 0
00eba660 push esi
00eba661 mov esi dword ptr [0x12a8e18]
00eba667 mov byte ptr [0x188fe1c] 1
00eba66e push 6
00eba670 pop ecx
00eba671 movss xmm0 dword ptr [esi + 0xb0]
00eba679 addss xmm0 dword ptr [0x11fd330]
00eba681 mov byte ptr [0x188fe1d] 0
00eba688 movss dword ptr [0x629f50c] xmm0
00eba690 call 0xef7585
00eba695 mov ecx dword ptr [esi + 0x68]
00eba698 and dword ptr [0x124861c] 0
00eba69f inc ecx
00eba6a0 and ecx 0x7f
00eba6a3 mov dword ptr [ecx*4 + 0xb65b740] 6
00eba6ae call 0xf762c8
00eba6b3 call 0xf7609b
00eba6b8 call 0xf75f80
00eba6bd push 0x20
00eba6bf call dword ptr [0x11334e0]
00eba6c5 pop esi
00eba6c6 mov al 1
00eba6c8 ret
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
