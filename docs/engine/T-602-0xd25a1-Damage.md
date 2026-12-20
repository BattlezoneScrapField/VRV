# Damage (0xd25a1)

- Ticket: T-602
- RVA: `0xd25a1` / VA: `0xeb25a1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 96 bytes, decoded 96 bytes, 32 instructions
- Body SHA256: `260d2d429a929acde9aa3a726cc5b19658658ea4f20ce28bfca7cdf7b6d67cfd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd25a1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd25a1.txt`

<!-- procedure-contracts: 0xd25a1 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:12, xor:3, call:3, and:3, push:2, sub:1, test:1, je:1, movd:1, lea:1, cvtdq2ps:1, movss:1
- SSE/FPU mnemonics: cvtdq2ps, movss
- Stack memory operands: 14
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb25f5, 0xe52e4c

## Supported behavioral claims
A 32-instruction body over 96 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, xor:3, call:3, and:3, push:2, sub:1, test:1, je:1, movd:1, lea:1, cvtdq2ps:1, movss:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss. These are static observations from the retained linear decode of 0xd25a1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eb25a1 push ebp
00eb25a2 mov ebp esp
00eb25a4 sub esp 0x24
00eb25a7 mov eax dword ptr [0x123c034]
00eb25ac xor eax ebp
00eb25ae mov dword ptr [ebp - 4] eax
00eb25b1 mov ecx dword ptr [ebp + 8]
00eb25b4 call 0xdeb37d
00eb25b9 mov ecx eax
00eb25bb test ecx ecx
00eb25bd je 0xeb25f5
00eb25bf movd xmm0 dword ptr [ebp + 0x10]
00eb25c4 lea edx [ebp - 0x24]
00eb25c7 and dword ptr [ebp - 0x1c] 0
00eb25cb xor eax eax
00eb25cd and dword ptr [ebp - 0x18] 0
00eb25d1 and dword ptr [ebp - 0x14] 0
00eb25d5 cvtdq2ps xmm0 xmm0
00eb25d8 mov dword ptr [ebp - 0xc] eax
00eb25db mov byte ptr [ebp - 8] al
00eb25de mov eax dword ptr [ebp + 0xc]
00eb25e1 mov dword ptr [ebp - 0x24] eax
00eb25e4 mov dword ptr [ebp - 0x20] eax
00eb25e7 movss dword ptr [ebp - 0x10] xmm0
00eb25ec mov eax dword ptr [ecx]
00eb25ee push edx
00eb25ef call dword ptr [eax + 0xb0]
00eb25f5 mov ecx dword ptr [ebp - 4]
00eb25f8 xor ecx ebp
00eb25fa call 0xe52e4c
00eb25ff leave
00eb2600 ret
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
