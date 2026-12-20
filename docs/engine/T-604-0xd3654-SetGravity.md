# SetGravity (0xd3654)

- Ticket: T-604
- RVA: `0xd3654` / VA: `0xeb3654`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 8 instructions
- Body SHA256: `4190daa80acc2deb47e68877abd4088ed74391156e8722961a4361b49b14b8b5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3654.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3654.txt`

<!-- procedure-contracts: 0xd3654 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: movss:3, push:1, mov:1, xorps:1, pop:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 1
- Image immediates referenced: 0x1245ce8, 0x11ff180, 0x1257318

## Supported behavioral claims
A 8-instruction body over 33 retained bytes with 0 observed direct callers. Mnemonic profile: movss:3, push:1, mov:1, xorps:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd3654; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00eb3654 push ebp
00eb3655 mov ebp esp
00eb3657 movss xmm0 dword ptr [ebp + 8]
00eb365c movss dword ptr [0x1245ce8] xmm0
00eb3664 xorps xmm0 xmmword ptr [0x11ff180]
00eb366b movss dword ptr [0x1257318] xmm0
00eb3673 pop ebp
00eb3674 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
