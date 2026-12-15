# FUN_00defb39 (0xfb39)

- Ticket: T-333
- RVA: `0xfb39` / VA: `0xdefb39`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 65 bytes, decoded 65 bytes, 23 instructions
- Body SHA256: `2b5f771d8859ae998e2b41a0e5d65b029e5e016c0f02b993f32220047bb63377`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xfb39.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb39.txt`

<!-- procedure-contracts: 0xfb39 -->

## Observed static contract
- Direct callees observed: 0xbee9b (FUN_00e9ee9b), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x118bba4, 0xe9ee9b, 0xdefb73, 0xdefb66, 0xfceb03, 0xdefb73, 0xdeabb0

## Supported behavioral claims
This body a 23-instruction body over 65 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbee9b (FUN_00e9ee9b), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfb39; no runtime behavior is claimed.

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
00defb39 push ebp
00defb3a mov ebp esp
00defb3c push esi
00defb3d mov esi ecx
00defb3f mov dword ptr [esi] 0x118bba4
00defb45 call 0xe9ee9b
00defb4a test byte ptr [ebp + 8] 1
00defb4e je 0xdefb73
00defb50 test byte ptr [ebp + 8] 4
00defb54 jne 0xdefb66
00defb56 and dword ptr [esi + 0x2e0] 0
00defb5d mov ecx esi
00defb5f call 0xfceb03
00defb64 jmp 0xdefb73
00defb66 push 0x990
00defb6b push esi
00defb6c call 0xdeabb0
00defb71 pop ecx
00defb72 pop ecx
00defb73 mov eax esi
00defb75 pop esi
00defb76 pop ebp
00defb77 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
