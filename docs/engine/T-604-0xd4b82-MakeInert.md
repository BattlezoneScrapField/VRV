# MakeInert (0xd4b82)

- Ticket: T-604
- RVA: `0xd4b82` / VA: `0xeb4b82`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 219 bytes, decoded 219 bytes, 66 instructions
- Body SHA256: `15ff503dff1de9746a1c7a5cf96a9d76a6d19616de50124b1d40beb0ff17caa6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4b82.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4b82.txt`

<!-- procedure-contracts: 0xd4b82 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x155413 (FUN_00f35413), 0x1f0d9d (FUN_00fd0d9d), 0x1f0dc4 (FUN_00fd0dc4)
- Direct callers observed (1 total): 0xd48b1 (BuildEmptyCraftNear)
- Branch census: `{"calls_direct": 4, "calls_indirect": 7, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:23, call:11, push:8, pop:6, test:4, and:4, je:3, movss:1, cvtps2pd:1, movsd:1, or:1, jne:1
- SSE/FPU mnemonics: cvtps2pd, movsd, movss
- Stack memory operands: 5
- Image immediates referenced: 0xdeb37d, 0xeb4c5a, 0x11337c0, 0xeb4bd3, 0xf35413, 0xfd0d9d, 0xfd0dc4, 0xeb4c4d

## Supported behavioral claims
A 66-instruction body over 219 retained bytes with 1 observed direct caller. Mnemonic profile: mov:23, call:11, push:8, pop:6, test:4, and:4, je:3, movss:1, cvtps2pd:1, movsd:1, or:1, jne:1. Branch census: {"calls_direct": 4, "calls_indirect": 7, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x155413 (FUN_00f35413), 0x1f0d9d (FUN_00fd0d9d), 0x1f0dc4 (FUN_00fd0dc4). Direct callers (sample): 0xd48b1 (BuildEmptyCraftNear). SSE/FPU mnemonics: cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0xd4b82; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 66 instructions)
```asm
00eb4b82 push ebp
00eb4b83 mov ebp esp
00eb4b85 mov ecx dword ptr [ebp + 8]
00eb4b88 push esi
00eb4b89 call 0xdeb37d
00eb4b8e mov esi eax
00eb4b90 test esi esi
00eb4b92 je 0xeb4c5a
00eb4b98 mov edx dword ptr [esi]
00eb4b9a push ecx
00eb4b9b and dword ptr [esp] 0
00eb4b9f mov ecx esi
00eb4ba1 call dword ptr [edx + 0x144]
00eb4ba7 movss xmm0 dword ptr [esi + 0x560]
00eb4baf and dword ptr [esi + 0x564] 0
00eb4bb6 cvtps2pd xmm0 xmm0
00eb4bb9 push ecx
00eb4bba push ecx
00eb4bbb movsd qword ptr [esp] xmm0
00eb4bc0 call dword ptr [0x11337c0]
00eb4bc6 pop ecx
00eb4bc7 pop ecx
00eb4bc8 test eax eax
00eb4bca je 0xeb4bd3
00eb4bcc mov ecx esi
00eb4bce call 0xf35413
00eb4bd3 mov eax dword ptr [esi]
00eb4bd5 push ecx
00eb4bd6 mov ecx esi
00eb4bd8 mov dword ptr [esp] 0x3f800000
00eb4bdf call dword ptr [eax + 0x154]
00eb4be5 mov eax dword ptr [esi]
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
