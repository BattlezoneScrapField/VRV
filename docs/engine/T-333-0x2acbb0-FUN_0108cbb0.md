# FUN_0108cbb0 (0x2acbb0)

- Ticket: T-333
- RVA: `0x2acbb0` / VA: `0x108cbb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 20 instructions
- Body SHA256: `cf170df2f34593044adb75203976e180cf367beabd59b5cab6d3638fda851660`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2acbb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2acbb0.txt`

<!-- procedure-contracts: 0x2acbb0 -->

## Observed static contract
- Direct callees observed: 0x2acb0d (FUN_0108cb0d), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (2 total): 0x29934f (FUN_01079308), 0x2ab597 (FUN_0108b54c)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:4, push:3, pop:3, test:2, call:2, jle:1, sub:1, jne:1, je:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x108cbe7, 0x108cbe7, 0x108cbdf, 0x108cb0d, 0xe52e8d

## Supported behavioral claims
This body a 20-instruction body over 56 retained bytes with 2 observed direct callers. Mnemonic profile: mov:4, push:3, pop:3, test:2, call:2, jle:1, sub:1, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x2acb0d (FUN_0108cb0d), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x29934f (FUN_01079308), 0x2ab597 (FUN_0108b54c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2acbb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
0108cbb0 mov eax dword ptr [0x13dc03c]
0108cbb5 test eax eax
0108cbb7 jle 0x108cbe7
0108cbb9 sub eax 1
0108cbbc mov dword ptr [0x13dc03c] eax
0108cbc1 jne 0x108cbe7
0108cbc3 push esi
0108cbc4 mov esi dword ptr [0x13dc038]
0108cbca test esi esi
0108cbcc je 0x108cbdf
0108cbce mov ecx esi
0108cbd0 call 0x108cb0d
0108cbd5 push 0xc
0108cbd7 push esi
0108cbd8 call 0xe52e8d
0108cbdd pop ecx
0108cbde pop ecx
0108cbdf and dword ptr [0x13dc038] 0
0108cbe6 pop esi
0108cbe7 ret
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
