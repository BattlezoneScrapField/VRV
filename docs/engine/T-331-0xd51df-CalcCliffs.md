# CalcCliffs (0xd51df)

- Ticket: T-331
- RVA: `0xd51df` / VA: `0xeb51df`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 336 bytes, decoded 336 bytes, 74 instructions
- Body SHA256: `b43b688c9746e5590c20dccafdc10f6ff0a4b0dd73b8cf1b4f36010d0e9bded1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd51df.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd51df.txt`

<!-- procedure-contracts: 0xd51df -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x272581 (FUN_01052581)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movsd:12, movss:11, movaps:6, mov:5, mulss:4, cvtps2pd:4, subsd:4, addsd:4, push:3, call:3, test:2, je:2
- SSE/FPU mnemonics: addsd, addss, cvtps2pd, maxss, minss, movsd, movss, mulss, subsd, subss
- Stack memory operands: 19
- Image immediates referenced: 0xf36c88, 0xeb532d, 0xf36c88, 0xeb525f, 0xeb5265, 0x1246530, 0x1246538, 0x1246530

## Supported behavioral claims
This body a 74-instruction body over 336 retained bytes with 0 observed direct callers. Mnemonic profile: movsd:12, movss:11, movaps:6, mov:5, mulss:4, cvtps2pd:4, subsd:4, addsd:4. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x272581 (FUN_01052581). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, addss, cvtps2pd, maxss, minss, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0xd51df; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 74 instructions)
```asm
00eb51df push ebp
00eb51e0 mov ebp esp
00eb51e2 mov ecx dword ptr [ebp + 8]
00eb51e5 sub esp 0x20
00eb51e8 call 0xf36c88
00eb51ed test eax eax
00eb51ef je 0xeb532d
00eb51f5 movss xmm0 dword ptr [eax + 0x80]
00eb51fd movss xmm1 dword ptr [eax + 0x88]
00eb5205 mov ecx dword ptr [ebp + 0xc]
00eb5208 movss dword ptr [ebp - 4] xmm0
00eb520d movss dword ptr [ebp - 0xc] xmm1
00eb5212 movss dword ptr [ebp - 0x14] xmm0
00eb5217 movss dword ptr [ebp - 0x1c] xmm1
00eb521c call 0xf36c88
00eb5221 movss xmm3 dword ptr [ebp - 4]
00eb5226 movss xmm4 dword ptr [ebp - 0xc]
00eb522b test eax eax
00eb522d je 0xeb525f
00eb522f movss xmm1 dword ptr [eax + 0x80]
00eb5237 movss xmm2 dword ptr [eax + 0x88]
00eb523f movaps xmm5 xmm1
00eb5242 minss xmm5 dword ptr [ebp - 0x14]
00eb5247 movaps xmm6 xmm2
00eb524a maxss xmm1 xmm3
00eb524e minss xmm6 dword ptr [ebp - 0x1c]
00eb5253 maxss xmm2 xmm4
00eb5257 movaps xmm3 xmm1
00eb525a movaps xmm4 xmm2
00eb525d jmp 0xeb5265
00eb525f movaps xmm5 xmm3
00eb5262 movaps xmm6 xmm4
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
