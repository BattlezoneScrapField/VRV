# ResumeAnimation (0xd1f99)

- Ticket: T-602
- RVA: `0xd1f99` / VA: `0xeb1f99`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 12 instructions
- Body SHA256: `e799f90970073ccf43b49ad7c43eafd0f98fd5eb4c92a1ac339a0a1b888d00dc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd1f99.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1f99.txt`

<!-- procedure-contracts: 0xd1f99 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, call:1, test:1, je:1, movd:1, or:1, cvtdq2ps:1, movss:1, pop:1, ret:1
- SSE/FPU mnemonics: cvtdq2ps, movss
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb1fbf

## Supported behavioral claims
A 12-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, call:1, test:1, je:1, movd:1, or:1, cvtdq2ps:1, movss:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss. These are static observations from the retained linear decode of 0xd1f99; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00eb1f99 push ebp
00eb1f9a mov ebp esp
00eb1f9c mov ecx dword ptr [ebp + 8]
00eb1f9f call 0xf36c88
00eb1fa4 test eax eax
00eb1fa6 je 0xeb1fbf
00eb1fa8 movd xmm0 dword ptr [ebp + 0xc]
00eb1fad or dword ptr [eax + 0x24c] 1
00eb1fb4 cvtdq2ps xmm0 xmm0
00eb1fb7 movss dword ptr [eax + 0x27c] xmm0
00eb1fbf pop ebp
00eb1fc0 ret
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
