# SetCurHealth (0xd6a7d)

- Ticket: T-605
- RVA: `0xd6a7d` / VA: `0xeb6a7d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 15 instructions
- Body SHA256: `2904e9ba1fb024bfde465c8712b6a57047488074ce2cb2b351e35ebddb0bf880`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6a7d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6a7d.txt`

<!-- procedure-contracts: 0xd6a7d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, movd:1, cvtdq2ps:1, movss:1, pop:1, ret:1
- SSE/FPU mnemonics: cvtdq2ps, movss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb6aa4

## Supported behavioral claims
A 15-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, movd:1, cvtdq2ps:1, movss:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss. These are static observations from the retained linear decode of 0xd6a7d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00eb6a7d push ebp
00eb6a7e mov ebp esp
00eb6a80 mov ecx dword ptr [ebp + 8]
00eb6a83 call 0xdeb37d
00eb6a88 test eax eax
00eb6a8a je 0xeb6aa4
00eb6a8c movd xmm0 dword ptr [ebp + 0xc]
00eb6a91 mov edx dword ptr [eax]
00eb6a93 cvtdq2ps xmm0 xmm0
00eb6a96 push ecx
00eb6a97 mov ecx eax
00eb6a99 movss dword ptr [esp] xmm0
00eb6a9e call dword ptr [edx + 0x144]
00eb6aa4 pop ebp
00eb6aa5 ret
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
