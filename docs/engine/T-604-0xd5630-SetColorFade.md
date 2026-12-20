# SetColorFade (0xd5630)

- Ticket: T-604
- RVA: `0xd5630` / VA: `0xeb5630`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 12 instructions
- Body SHA256: `f4364d4e8be8c09499075b6094b1c9839544dcdb3e319c1d0a801f4402584773`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd5630.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5630.txt`

<!-- procedure-contracts: 0xd5630 -->

## Observed static contract
- Direct callees observed: 0x2256d5 (FUN_010056d5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, movss:2, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0x10056d5

## Supported behavioral claims
A 12-instruction body over 31 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, movss:2, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2256d5 (FUN_010056d5). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd5630; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00eb5630 push ebp
00eb5631 mov ebp esp
00eb5633 mov eax dword ptr [ebp + 0x10]
00eb5636 movss xmm1 dword ptr [ebp + 0xc]
00eb563b movss xmm0 dword ptr [ebp + 8]
00eb5640 push ecx
00eb5641 mov ecx esp
00eb5643 mov dword ptr [ecx] eax
00eb5645 call 0x10056d5
00eb564a add esp 4
00eb564d pop ebp
00eb564e ret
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
