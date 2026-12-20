# SetLifespan (0xd3e81)

- Ticket: T-604
- RVA: `0xd3e81` / VA: `0xeb3e81`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 14 instructions
- Body SHA256: `f864b328eb86d7c58f0e425d1148c4ff5eccffcaee92c40f0e0d571ca9f0c303`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3e81.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3e81.txt`

<!-- procedure-contracts: 0xd3e81 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:1, call:1, test:1, je:1, movss:1, mulss:1, addss:1, cvttss2si:1, pop:1, ret:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb3eb5, 0x11fd1d4

## Supported behavioral claims
A 14-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:1, call:1, test:1, je:1, movss:1, mulss:1, addss:1, cvttss2si:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xd3e81; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb3e81 push ebp
00eb3e82 mov ebp esp
00eb3e84 mov ecx dword ptr [ebp + 8]
00eb3e87 call 0xdeb37d
00eb3e8c test eax eax
00eb3e8e je 0xeb3eb5
00eb3e90 mov ecx dword ptr [0x12a8e18]
00eb3e96 movss xmm0 dword ptr [ecx + 0xc8]
00eb3e9e mulss xmm0 dword ptr [ebp + 0xc]
00eb3ea3 addss xmm0 dword ptr [0x11fd1d4]
00eb3eab cvttss2si ecx xmm0
00eb3eaf mov dword ptr [eax + 0x548] ecx
00eb3eb5 pop ebp
00eb3eb6 ret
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
