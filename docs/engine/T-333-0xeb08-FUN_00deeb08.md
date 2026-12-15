# FUN_00deeb08 (0xeb08)

- Ticket: T-333
- RVA: `0xeb08` / VA: `0xdeeb08`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 22 instructions
- Body SHA256: `872c68768bb8b0ee0e4611f6d9073d1b011725942fa170a0f832b6e38026872a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xeb08.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb08.txt`

<!-- procedure-contracts: 0xeb08 -->

## Observed static contract
- Direct callees observed: 0xbee9b (FUN_00e9ee9b), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe9ee9b, 0xdeeb3c, 0xdeeb2f, 0xfceb03, 0xdeeb3c, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xbee9b (FUN_00e9ee9b), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb08; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00deeb08 push ebp
00deeb09 mov ebp esp
00deeb0b push esi
00deeb0c mov esi ecx
00deeb0e call 0xe9ee9b
00deeb13 test byte ptr [ebp + 8] 1
00deeb17 je 0xdeeb3c
00deeb19 test byte ptr [ebp + 8] 4
00deeb1d jne 0xdeeb2f
00deeb1f and dword ptr [esi + 0x2e0] 0
00deeb26 mov ecx esi
00deeb28 call 0xfceb03
00deeb2d jmp 0xdeeb3c
00deeb2f push 0x990
00deeb34 push esi
00deeb35 call 0xdeabb0
00deeb3a pop ecx
00deeb3b pop ecx
00deeb3c mov eax esi
00deeb3e pop esi
00deeb3f pop ebp
00deeb40 ret 4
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
