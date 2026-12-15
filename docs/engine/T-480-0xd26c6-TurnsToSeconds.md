# TurnsToSeconds (0xd26c6)

- Ticket: T-480
- RVA: `0xd26c6` / VA: `0xeb26c6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 10 instructions
- Body SHA256: `42a796d56519231f4b278b6ac37d943b8fbaef3f6f9ad610307a45461204ec8c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-480-0xd26c6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd26c6.txt`

<!-- procedure-contracts: 0xd26c6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:2, push:1, movd:1, cvtdq2ps:1, mulss:1, movss:1, fld:1, pop:1, ret:1
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 3
- Image immediates referenced: none

## Supported behavioral claims
A 10-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, movd:1, cvtdq2ps:1, mulss:1, movss:1, fld:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xd26c6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00eb26c6 push ebp
00eb26c7 mov ebp esp
00eb26c9 movd xmm0 dword ptr [ebp + 8]
00eb26ce mov eax dword ptr [0x12a8e18]
00eb26d3 cvtdq2ps xmm0 xmm0
00eb26d6 mulss xmm0 dword ptr [eax + 0xcc]
00eb26de movss dword ptr [ebp + 8] xmm0
00eb26e3 fld dword ptr [ebp + 8]
00eb26e6 pop ebp
00eb26e7 ret
```

## Acceptance
The per-RVA result in [acceptance-t480.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t480.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-480` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
