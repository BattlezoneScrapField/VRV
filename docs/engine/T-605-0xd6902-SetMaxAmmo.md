# SetMaxAmmo (0xd6902)

- Ticket: T-605
- RVA: `0xd6902` / VA: `0xeb6902`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 15 instructions
- Body SHA256: `c21f87241e3edbd62f6ea57694a63ae4600c1539b055cb47d248d9b0442ef290`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6902.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6902.txt`

<!-- procedure-contracts: 0xd6902 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, movd:1, cvtdq2ps:1, movss:1, pop:1, ret:1
- SSE/FPU mnemonics: cvtdq2ps, movss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb6929

## Supported behavioral claims
A 15-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, movd:1, cvtdq2ps:1, movss:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss. These are static observations from the retained linear decode of 0xd6902; no runtime behavior is claimed.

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
00eb6902 push ebp
00eb6903 mov ebp esp
00eb6905 mov ecx dword ptr [ebp + 8]
00eb6908 call 0xdeb37d
00eb690d test eax eax
00eb690f je 0xeb6929
00eb6911 movd xmm0 dword ptr [ebp + 0xc]
00eb6916 mov edx dword ptr [eax]
00eb6918 cvtdq2ps xmm0 xmm0
00eb691b push ecx
00eb691c mov ecx eax
00eb691e movss dword ptr [esp] xmm0
00eb6923 call dword ptr [edx + 0x15c]
00eb6929 pop ebp
00eb692a ret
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
