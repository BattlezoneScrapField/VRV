# TerrainGetHeightAndNormal (0xd34e6)

- Ticket: T-472
- RVA: `0xd34e6` / VA: `0xeb34e6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 13 instructions
- Body SHA256: `cad9c4b08974f8e92ab1328bb85c434ae00aab3fafda6dcec2f2468da599bd01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-472-0xd34e6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd34e6.txt`

<!-- procedure-contracts: 0xd34e6 -->

## Observed static contract
- Direct callees observed: 0x271b54 (FUN_01051b54)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, movss:3, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 4
- Image immediates referenced: 0x1051b54

## Supported behavioral claims
A 13-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, movss:3, push:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x271b54 (FUN_01051b54). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd34e6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00eb34e6 push ebp
00eb34e7 mov ebp esp
00eb34e9 mov eax dword ptr [ebp + 8]
00eb34ec push dword ptr [ebp + 0x14]
00eb34ef mov edx dword ptr [ebp + 0x10]
00eb34f2 mov ecx dword ptr [ebp + 0xc]
00eb34f5 movss xmm2 dword ptr [eax + 8]
00eb34fa movss xmm1 dword ptr [eax + 4]
00eb34ff movss xmm0 dword ptr [eax]
00eb3503 call 0x1051b54
00eb3508 pop ecx
00eb3509 pop ebp
00eb350a ret
```

## Acceptance
The per-RVA result in [acceptance-t472.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t472.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-472` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
