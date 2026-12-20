# SetMaxHealth (0xd6a31)

- Ticket: T-605
- RVA: `0xd6a31` / VA: `0xeb6a31`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 28 instructions
- Body SHA256: `cf89f7f48b1a62d775509b480b44bb855d432574452c203b1270610570e02fd8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6a31.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6a31.txt`

<!-- procedure-contracts: 0xd6a31 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: pop:6, push:4, mov:4, call:2, test:2, je:2, movss:2, movd:1, cvtdq2ps:1, cvtps2pd:1, movsd:1, jmp:1
- SSE/FPU mnemonics: cvtdq2ps, cvtps2pd, movsd, movss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb6a7a, 0x11337c0, 0xeb6a7a, 0xf35413

## Supported behavioral claims
A 28-instruction body over 76 retained bytes with 0 observed direct callers. Mnemonic profile: pop:6, push:4, mov:4, call:2, test:2, je:2, movss:2, movd:1, cvtdq2ps:1, cvtps2pd:1, movsd:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0xd6a31; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eb6a31 push ebp
00eb6a32 mov ebp esp
00eb6a34 mov ecx dword ptr [ebp + 8]
00eb6a37 push esi
00eb6a38 call 0xdeb37d
00eb6a3d mov esi eax
00eb6a3f test esi esi
00eb6a41 je 0xeb6a7a
00eb6a43 movd xmm0 dword ptr [ebp + 0xc]
00eb6a48 cvtdq2ps xmm0 xmm0
00eb6a4b push ecx
00eb6a4c push ecx
00eb6a4d movss dword ptr [esi + 0x564] xmm0
00eb6a55 movss xmm0 dword ptr [esi + 0x560]
00eb6a5d cvtps2pd xmm0 xmm0
00eb6a60 movsd qword ptr [esp] xmm0
00eb6a65 call dword ptr [0x11337c0]
00eb6a6b pop ecx
00eb6a6c pop ecx
00eb6a6d test eax eax
00eb6a6f je 0xeb6a7a
00eb6a71 mov ecx esi
00eb6a73 pop esi
00eb6a74 pop ebp
00eb6a75 jmp 0xf35413
00eb6a7a pop esi
00eb6a7b pop ebp
00eb6a7c ret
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
