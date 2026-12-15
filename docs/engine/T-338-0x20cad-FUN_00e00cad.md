# FUN_00e00cad (0x20cad)

- Ticket: T-338
- RVA: `0x20cad` / VA: `0xe00cad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `10cdd99989f974ca63bed778dfbc2e7e2a8694a449fa879a14310a5758f990e1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x20cad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20cad.txt`

<!-- procedure-contracts: 0x20cad -->

## Observed static contract
- Direct callees observed: 0x13e098 (FUN_00f1e098), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11a64d8, 0xf1e098, 0xe00ce7, 0xe00cda, 0xfceb03, 0xe00ce7, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x13e098 (FUN_00f1e098), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x20cad; no runtime behavior is claimed.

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
00e00cad push ebp
00e00cae mov ebp esp
00e00cb0 push esi
00e00cb1 mov esi ecx
00e00cb3 mov dword ptr [esi] 0x11a64d8
00e00cb9 call 0xf1e098
00e00cbe test byte ptr [ebp + 8] 1
00e00cc2 je 0xe00ce7
00e00cc4 test byte ptr [ebp + 8] 4
00e00cc8 jne 0xe00cda
00e00cca and dword ptr [esi + 0x2e0] 0
00e00cd1 mov ecx esi
00e00cd3 call 0xfceb03
00e00cd8 jmp 0xe00ce7
00e00cda push 0xa00
00e00cdf push esi
00e00ce0 call 0xdeabb0
00e00ce5 pop ecx
00e00ce6 pop ecx
00e00ce7 mov eax esi
00e00ce9 pop esi
00e00cea pop ebp
00e00ceb ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
