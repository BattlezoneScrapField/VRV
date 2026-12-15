# IFace_CreateFloat (0x9f910)

- Ticket: T-475
- RVA: `0x9f910` / VA: `0xe7f910`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 23 bytes, decoded 23 bytes, 10 instructions
- Body SHA256: `304e15dc8954cbcc6c8ffa63afc4d9d2d6c299ebb35887eb5162f950586a8f5d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-475-0x9f910.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f910.txt`

<!-- procedure-contracts: 0x9f910 -->

## Observed static contract
- Direct callees observed: 0x333604 (FUN_01113604)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, mov:2, pop:2, movss:1, xor:1, call:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 2
- Image immediates referenced: 0x1113604

## Supported behavioral claims
A 10-instruction body over 23 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, mov:2, pop:2, movss:1, xor:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x333604 (FUN_01113604). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x9f910; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00e7f910 push ebp
00e7f911 mov ebp esp
00e7f913 movss xmm1 dword ptr [ebp + 0xc]
00e7f918 xor edx edx
00e7f91a mov ecx dword ptr [ebp + 8]
00e7f91d push 0
00e7f91f call 0x1113604
00e7f924 pop ecx
00e7f925 pop ebp
00e7f926 ret
```

## Acceptance
The per-RVA result in [acceptance-t475.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t475.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-475` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
