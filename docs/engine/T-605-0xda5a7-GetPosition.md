# GetPosition (0xda5a7)

- Ticket: T-605
- RVA: `0xda5a7` / VA: `0xeba5a7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 26 instructions
- Body SHA256: `cfa709e538dff5dc7b0bed11bedbf192ce1b1bd19128945f41d2490132df1e64`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xda5a7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xda5a7.txt`

<!-- procedure-contracts: 0xda5a7 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1)
- Direct callers observed (4 total): 0xaf588 (FUN_00e8f338), 0xaf787 (FUN_00e8f338), 0xaf8ef (FUN_00e8f338), 0xd632e (CameraObject)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:11, movss:6, call:2, pop:2, ret:2, push:1, test:1, jne:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeba5e1, 0xdeabb1

## Supported behavioral claims
A 26-instruction body over 87 retained bytes with 4 observed direct callers. Mnemonic profile: mov:11, movss:6, call:2, pop:2, ret:2, push:1, test:1, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xaf588 (FUN_00e8f338), 0xaf787 (FUN_00e8f338), 0xaf8ef (FUN_00e8f338), 0xd632e (CameraObject). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xda5a7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00eba5a7 push ebp
00eba5a8 mov ebp esp
00eba5aa mov ecx dword ptr [ebp + 8]
00eba5ad call 0xdeb37d
00eba5b2 test eax eax
00eba5b4 jne 0xeba5e1
00eba5b6 mov eax dword ptr [ebp + 0xc]
00eba5b9 movss xmm0 dword ptr [0xb6d9080]
00eba5c1 movss dword ptr [eax] xmm0
00eba5c5 movss xmm0 dword ptr [0xb6d9084]
00eba5cd movss dword ptr [eax + 4] xmm0
00eba5d2 movss xmm0 dword ptr [0xb6d9088]
00eba5da movss dword ptr [eax + 8] xmm0
00eba5df pop ebp
00eba5e0 ret
00eba5e1 mov ecx eax
00eba5e3 call 0xdeabb1
00eba5e8 mov edx dword ptr [ebp + 0xc]
00eba5eb mov ecx dword ptr [eax + 0x30]
00eba5ee mov dword ptr [edx] ecx
00eba5f0 mov ecx dword ptr [eax + 0x34]
00eba5f3 mov dword ptr [edx + 4] ecx
00eba5f6 mov eax dword ptr [eax + 0x38]
00eba5f9 mov dword ptr [edx + 8] eax
00eba5fc pop ebp
00eba5fd ret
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
