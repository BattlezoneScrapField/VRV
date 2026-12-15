# FUN_00ec3c0e (0xe3c0e)

- Ticket: T-414
- RVA: `0xe3c0e` / VA: `0xec3c0e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 11 instructions
- Body SHA256: `d1fa4dcc3b1b4c1c39831f2c3e441a54751809a199c299d1a10469a9381e1a57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-414-0xe3c0e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe3c0e.txt`

<!-- procedure-contracts: 0xe3c0e -->

## Observed static contract
- Direct callees observed: 0x3372c1 (FUN_011172c1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, movss:2, subss:2, push:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: movss, subss
- Stack memory operands: 2
- Image immediates referenced: 0x11172c1

## Supported behavioral claims
This body a 11-instruction body over 36 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, movss:2, subss:2, push:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x3372c1 (FUN_011172c1). Direct callers (sample): none observed. SSE/FPU mnemonics: movss, subss. These are static observations from the retained linear decode of 0xe3c0e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00ec3c0e push ebp
00ec3c0f mov ebp esp
00ec3c11 mov ecx dword ptr [ebp + 0xc]
00ec3c14 mov eax dword ptr [ebp + 8]
00ec3c17 movss xmm1 dword ptr [ecx + 8]
00ec3c1c movss xmm0 dword ptr [ecx]
00ec3c20 subss xmm1 dword ptr [eax + 8]
00ec3c25 subss xmm0 dword ptr [eax]
00ec3c29 call 0x11172c1
00ec3c2e pop ebp
00ec3c2f ret 8
```

## Acceptance
The per-RVA result in [acceptance-t414.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t414.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-414` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
