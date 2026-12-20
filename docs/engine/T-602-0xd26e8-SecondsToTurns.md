# SecondsToTurns (0xd26e8)

- Ticket: T-602
- RVA: `0xd26e8` / VA: `0xeb26e8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 9 instructions
- Body SHA256: `7c7d379faceba8196734f9d32c3c038636b28dd8055230659b6489204cffcb7b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd26e8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd26e8.txt`

<!-- procedure-contracts: 0xd26e8 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:2, push:1, movss:1, mulss:1, addss:1, cvttss2si:1, pop:1, ret:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 1
- Image immediates referenced: 0x11fd1d4

## Supported behavioral claims
A 9-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, movss:1, mulss:1, addss:1, cvttss2si:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xd26e8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb26e8 push ebp
00eb26e9 mov ebp esp
00eb26eb mov eax dword ptr [0x12a8e18]
00eb26f0 movss xmm0 dword ptr [eax + 0xc8]
00eb26f8 mulss xmm0 dword ptr [ebp + 8]
00eb26fd addss xmm0 dword ptr [0x11fd1d4]
00eb2705 cvttss2si eax xmm0
00eb2709 pop ebp
00eb270a ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
