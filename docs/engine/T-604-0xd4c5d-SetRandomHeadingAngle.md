# SetRandomHeadingAngle (0xd4c5d)

- Ticket: T-604
- RVA: `0xd4c5d` / VA: `0xeb4c5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 268 bytes, decoded 268 bytes, 65 instructions
- Body SHA256: `14bdd85a1dc9e3c8f51139c61c62af68db52862e7afbf1e9c5cb0a3b02f801d3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4c5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4c5d.txt`

<!-- procedure-contracts: 0xd4c5d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x222262 (FUN_01002262), 0x21e7a7 (FUN_00ffe7a7), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xd489d (BuildEmptyCraftNear)
- Branch census: `{"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:14, movss:13, call:8, movups:8, test:4, push:3, je:3, xor:2, lea:2, pop:2, and:1, sub:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb4d59, 0xeb4ca4, 0xeb4d59, 0x11fd554, 0x1002262, 0xffe7a7

## Supported behavioral claims
A 65-instruction body over 268 retained bytes with 1 observed direct caller. Mnemonic profile: mov:14, movss:13, call:8, movups:8, test:4, push:3, je:3, xor:2, lea:2, pop:2, and:1, sub:1. Branch census: {"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x222262 (FUN_01002262), 0x21e7a7 (FUN_00ffe7a7), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xd489d (BuildEmptyCraftNear). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd4c5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00eb4c5d push ebp
00eb4c5e mov ebp esp
00eb4c60 and esp 0xfffffff0
00eb4c63 sub esp 0x5c
00eb4c66 mov eax dword ptr [0x123c034]
00eb4c6b xor eax esp
00eb4c6d mov dword ptr [esp + 0x58] eax
00eb4c71 mov ecx dword ptr [ebp + 8]
00eb4c74 push esi
00eb4c75 call 0xdeb37d
00eb4c7a mov esi eax
00eb4c7c test esi esi
00eb4c7e je 0xeb4d59
00eb4c84 mov edx dword ptr [esi]
00eb4c86 mov ecx esi
00eb4c88 call dword ptr [edx + 0xcc]
00eb4c8e test al al
00eb4c90 jne 0xeb4ca4
00eb4c92 mov eax dword ptr [esi]
00eb4c94 mov ecx esi
00eb4c96 call dword ptr [eax + 0xd4]
00eb4c9c test al al
00eb4c9e je 0xeb4d59
00eb4ca4 or dword ptr [esi + 0xfc] 5
00eb4cab movss xmm0 dword ptr [esi + 0x80]
00eb4cb3 movss dword ptr [esp + 0x50] xmm0
00eb4cb9 movss xmm0 dword ptr [esi + 0x84]
00eb4cc1 movss dword ptr [esp + 0x54] xmm0
00eb4cc7 movss xmm0 dword ptr [esi + 0x88]
00eb4ccf movss dword ptr [esp + 0x58] xmm0
00eb4cd5 movss xmm0 dword ptr [0x11fd554]
00eb4cdd call 0x1002262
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
