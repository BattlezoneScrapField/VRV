# FUN_00e0fe8f (0x2fe8f)

- Ticket: T-333
- RVA: `0x2fe8f` / VA: `0xe0fe8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 22 instructions
- Body SHA256: `0218e5b778ddb5612d6fdf047174ee47fca4df60ed5d6d0b39c2d81529c948ee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2fe8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fe8f.txt`

<!-- procedure-contracts: 0x2fe8f -->

## Observed static contract
- Direct callees observed: 0x1f8789 (FUN_00fd8789), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfd8789, 0xe0fec3, 0xe0feb6, 0xfceb03, 0xe0fec3, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1f8789 (FUN_00fd8789), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fe8f; no runtime behavior is claimed.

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
00e0fe8f push ebp
00e0fe90 mov ebp esp
00e0fe92 push esi
00e0fe93 mov esi ecx
00e0fe95 call 0xfd8789
00e0fe9a test byte ptr [ebp + 8] 1
00e0fe9e je 0xe0fec3
00e0fea0 test byte ptr [ebp + 8] 4
00e0fea4 jne 0xe0feb6
00e0fea6 and dword ptr [esi + 0x2e0] 0
00e0fead mov ecx esi
00e0feaf call 0xfceb03
00e0feb4 jmp 0xe0fec3
00e0feb6 push 0x4c0
00e0febb push esi
00e0febc call 0xdeabb0
00e0fec1 pop ecx
00e0fec2 pop ecx
00e0fec3 mov eax esi
00e0fec5 pop esi
00e0fec6 pop ebp
00e0fec7 ret 4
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
