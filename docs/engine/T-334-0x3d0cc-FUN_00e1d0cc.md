# FUN_00e1d0cc (0x3d0cc)

- Ticket: T-334
- RVA: `0x3d0cc` / VA: `0xe1d0cc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `fc9e94c4bdd562e8f03a3cb7bb7604151bc7d9239d7555dddf69786807d7a2cf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x3d0cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3d0cc.txt`

<!-- procedure-contracts: 0x3d0cc -->

## Observed static contract
- Direct callees observed: 0x241a7d (FUN_01021a7d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11c084c, 0x1021a7d, 0xe1d106, 0xe1d0f9, 0xfceb03, 0xe1d106, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x241a7d (FUN_01021a7d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3d0cc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e1d0cc push ebp
00e1d0cd mov ebp esp
00e1d0cf push esi
00e1d0d0 mov esi ecx
00e1d0d2 mov dword ptr [esi] 0x11c084c
00e1d0d8 call 0x1021a7d
00e1d0dd test byte ptr [ebp + 8] 1
00e1d0e1 je 0xe1d106
00e1d0e3 test byte ptr [ebp + 8] 4
00e1d0e7 jne 0xe1d0f9
00e1d0e9 and dword ptr [esi + 0x2e0] 0
00e1d0f0 mov ecx esi
00e1d0f2 call 0xfceb03
00e1d0f7 jmp 0xe1d106
00e1d0f9 push 0x440
00e1d0fe push esi
00e1d0ff call 0xdeabb0
00e1d104 pop ecx
00e1d105 pop ecx
00e1d106 mov eax esi
00e1d108 pop esi
00e1d109 pop ebp
00e1d10a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
