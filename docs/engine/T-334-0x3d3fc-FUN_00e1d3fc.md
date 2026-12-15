# FUN_00e1d3fc (0x3d3fc)

- Ticket: T-334
- RVA: `0x3d3fc` / VA: `0xe1d3fc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `1e46c31fb00f00b9692403e2c087259a264b883950569f5ce8e3cb326dacb4aa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x3d3fc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3d3fc.txt`

<!-- procedure-contracts: 0x3d3fc -->

## Observed static contract
- Direct callees observed: 0x241a7d (FUN_01021a7d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11c084c, 0x1021a7d, 0xe1d436, 0xe1d429, 0xfceb03, 0xe1d436, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x241a7d (FUN_01021a7d), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3d3fc; no runtime behavior is claimed.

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
00e1d3fc push ebp
00e1d3fd mov ebp esp
00e1d3ff push esi
00e1d400 mov esi ecx
00e1d402 mov dword ptr [esi] 0x11c084c
00e1d408 call 0x1021a7d
00e1d40d test byte ptr [ebp + 8] 1
00e1d411 je 0xe1d436
00e1d413 test byte ptr [ebp + 8] 4
00e1d417 jne 0xe1d429
00e1d419 and dword ptr [esi + 0x2e0] 0
00e1d420 mov ecx esi
00e1d422 call 0xfceb03
00e1d427 jmp 0xe1d436
00e1d429 push 0x480
00e1d42e push esi
00e1d42f call 0xdeabb0
00e1d434 pop ecx
00e1d435 pop ecx
00e1d436 mov eax esi
00e1d438 pop esi
00e1d439 pop ebp
00e1d43a ret 4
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
