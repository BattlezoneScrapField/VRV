# GetRemainingLifespan (0xd298e)

- Ticket: T-602
- RVA: `0xd298e` / VA: `0xeb298e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 24 instructions
- Body SHA256: `fab5e2f60ff32be32190fc45f291a8a9b846dcb971979ad0e0b6a99905786048`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd298e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd298e.txt`

<!-- procedure-contracts: 0xd298e -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 3}`
- Mnemonic profile: mov:4, leave:3, ret:3, push:2, test:2, fld:2, call:1, jne:1, jg:1, fldz:1, movd:1, cvtdq2ps:1
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb29a6, 0x11fd824, 0xeb29b4

## Supported behavioral claims
A 24-instruction body over 68 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, leave:3, ret:3, push:2, test:2, fld:2, call:1, jne:1, jg:1, fldz:1, movd:1, cvtdq2ps:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 3}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xd298e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eb298e push ebp
00eb298f mov ebp esp
00eb2991 push ecx
00eb2992 mov ecx dword ptr [ebp + 8]
00eb2995 call 0xdeb37d
00eb299a test eax eax
00eb299c jne 0xeb29a6
00eb299e fld dword ptr [0x11fd824]
00eb29a4 leave
00eb29a5 ret
00eb29a6 mov eax dword ptr [eax + 0x548]
00eb29ac test eax eax
00eb29ae jg 0xeb29b4
00eb29b0 fldz
00eb29b2 leave
00eb29b3 ret
00eb29b4 movd xmm0 eax
00eb29b8 mov eax dword ptr [0x12a8e18]
00eb29bd cvtdq2ps xmm0 xmm0
00eb29c0 mulss xmm0 dword ptr [eax + 0xcc]
00eb29c8 movss dword ptr [ebp - 4] xmm0
00eb29cd fld dword ptr [ebp - 4]
00eb29d0 leave
00eb29d1 ret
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
