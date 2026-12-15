# FUN_00eb7efb (0xd7efb)

- Ticket: T-338
- RVA: `0xd7efb` / VA: `0xeb7efb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 205 bytes, decoded 205 bytes, 66 instructions
- Body SHA256: `7af816b221825288c5c745f7d0b59f4e7bf11a65a234a0cf938c18f0a7702ae2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd7efb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd7efb.txt`

<!-- procedure-contracts: 0xd7efb -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: mov:18, movss:10, push:4, test:4, call:3, jne:3, pop:3, leave:2, ret:2, jmp:2, cmp:2, subss:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 12
- Image immediates referenced: 0xe80d22, 0xeb7f11, 0xeb7f21, 0xeb7f2a, 0x11fd7b0, 0xeb7f6d, 0xeb7f5b, 0xeb7f58

## Supported behavioral claims
This body a 66-instruction body over 205 retained bytes with 0 observed direct callers. Mnemonic profile: mov:18, movss:10, push:4, test:4, call:3, jne:3, pop:3, leave:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xd7efb; no runtime behavior is claimed.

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
00eb7efb push ebp
00eb7efc mov ebp esp
00eb7efe mov ecx dword ptr [ebp + 8]
00eb7f01 sub esp 0x10
00eb7f04 call 0xe80d22
00eb7f09 mov edx eax
00eb7f0b test edx edx
00eb7f0d jne 0xeb7f11
00eb7f0f leave
00eb7f10 ret
00eb7f11 mov ecx dword ptr [ebp + 0xc]
00eb7f14 push ebx
00eb7f15 push esi
00eb7f16 xor ebx ebx
00eb7f18 push edi
00eb7f19 test ecx ecx
00eb7f1b jns 0xeb7f21
00eb7f1d mov ecx ebx
00eb7f1f jmp 0xeb7f2a
00eb7f21 mov eax dword ptr [edx + 8]
00eb7f24 dec eax
00eb7f25 cmp ecx eax
00eb7f27 cmovg ecx eax
00eb7f2a mov eax dword ptr [edx + 0xc]
00eb7f2d mov esi dword ptr [0x126d8c4]
00eb7f33 mov dword ptr [ebp - 4] esi
00eb7f36 movss xmm0 dword ptr [eax + ecx*8]
00eb7f3b movss dword ptr [ebp - 0xc] xmm0
00eb7f40 movss xmm0 dword ptr [eax + ecx*8 + 4]
00eb7f46 movss dword ptr [ebp - 0x10] xmm0
00eb7f4b movss xmm0 dword ptr [0x11fd7b0]
00eb7f53 movss dword ptr [ebp - 8] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
