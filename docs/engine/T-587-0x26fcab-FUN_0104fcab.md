# FUN_0104fcab (0x26fcab)

- Ticket: T-587
- RVA: `0x26fcab` / VA: `0x104fcab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 134 bytes, decoded 134 bytes, 34 instructions
- Body SHA256: `ff08781c7a193e0266b97f6bc2607ae9fe12c5bec08eba067e9bf69f0251baef`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-587-0x26fcab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x26fcab.txt`

<!-- procedure-contracts: 0x26fcab -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x116f4d (FUN_00ef6ef2), 0x26af55 (FUN_0104af3d)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:6, push:5, pop:5, mov:3, subss:2, rep movsd:2, mulss:2, cmp:1, je:1, addss:1, cvtps2pd:1, movsd:1
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 1
- Image immediates referenced: 0x104fd07, 0x11337d8, 0x104fd1e

## Supported behavioral claims
A 34-instruction body over 134 retained bytes with 2 observed direct callers. Mnemonic profile: movss:6, push:5, pop:5, mov:3, subss:2, rep movsd:2, mulss:2, cmp:1, je:1, addss:1, cvtps2pd:1, movsd:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x116f4d (FUN_00ef6ef2), 0x26af55 (FUN_0104af3d). SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x26fcab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
0104fcab push esi
0104fcac push edi
0104fcad push 8
0104fcaf cmp ecx 9
0104fcb2 mov edi 0x12fa7fc
0104fcb7 pop ecx
0104fcb8 je 0x104fd07
0104fcba movss xmm0 dword ptr [0x12facbc]
0104fcc2 mov esi 0x12faf8c
0104fcc7 movss xmm1 dword ptr [0x12fa7ec]
0104fccf subss xmm0 dword ptr [0x12facc0]
0104fcd7 subss xmm1 dword ptr [0x12fa7f4]
0104fcdf rep movsd dword ptr es:[edi] dword ptr [esi]
0104fce1 mulss xmm0 xmm0
0104fce5 push ecx
0104fce6 mulss xmm1 xmm1
0104fcea push ecx
0104fceb addss xmm0 xmm1
0104fcef cvtps2pd xmm0 xmm0
0104fcf2 movsd qword ptr [esp] xmm0
0104fcf7 call dword ptr [0x11337d8]
0104fcfd pop ecx
0104fcfe fstp dword ptr [0x13dc29c]
0104fd04 pop ecx
0104fd05 jmp 0x104fd1e
0104fd07 movss xmm0 dword ptr [0x12fa83c]
0104fd0f mov esi 0x12fa83c
0104fd14 rep movsd dword ptr es:[edi] dword ptr [esi]
0104fd16 movss dword ptr [0x13dc29c] xmm0
0104fd1e movss xmm0 dword ptr [0x12fa7fc]
0104fd26 pop edi
0104fd27 movss dword ptr [0x12fae58] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t587.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t587.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-587` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
