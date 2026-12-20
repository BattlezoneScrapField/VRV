# AddHealth (0xd6a10)

- Ticket: T-605
- RVA: `0xd6a10` / VA: `0xeb6a10`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 13 instructions
- Body SHA256: `3081689354215e38f5a8a6be47eb2ca9c609c2ad662ba48fee74c3f6f4e91797`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6a10.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6a10.txt`

<!-- procedure-contracts: 0xd6a10 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, je:1, movd:1, cvtdq2ps:1, jmp:1, ret:1
- SSE/FPU mnemonics: cvtdq2ps
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb6a2f, 0xf35459

## Supported behavioral claims
A 13-instruction body over 33 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, je:1, movd:1, cvtdq2ps:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps. These are static observations from the retained linear decode of 0xd6a10; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eb6a10 push ebp
00eb6a11 mov ebp esp
00eb6a13 mov ecx dword ptr [ebp + 8]
00eb6a16 call 0xdeb37d
00eb6a1b test eax eax
00eb6a1d je 0xeb6a2f
00eb6a1f movd xmm1 dword ptr [ebp + 0xc]
00eb6a24 mov ecx eax
00eb6a26 cvtdq2ps xmm1 xmm1
00eb6a29 pop ebp
00eb6a2a jmp 0xf35459
00eb6a2f pop ebp
00eb6a30 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
