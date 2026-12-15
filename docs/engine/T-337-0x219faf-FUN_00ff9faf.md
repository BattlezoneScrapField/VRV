# FUN_00ff9faf (0x219faf)

- Ticket: T-337
- RVA: `0x219faf` / VA: `0xff9faf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 177 bytes, decoded 177 bytes, 63 instructions
- Body SHA256: `51af55ba744457c49accfc6b17889c2d025d33655f407b94560761e8b390ec3f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x219faf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x219faf.txt`

<!-- procedure-contracts: 0x219faf -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0x37c45 (FUN_00e17bcc)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:20, push:6, mulss:4, addss:4, movss:3, cmp:3, pop:3, xor:2, test:2, je:2, subss:2, jge:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 11
- Image immediates referenced: 0xffa053, 0xffa04a, 0xdeabb1, 0xffa047, 0xffa05c, 0xffa05c, 0xff9fce, 0xffa055

## Supported behavioral claims
This body a 63-instruction body over 177 retained bytes with 1 observed direct callers. Mnemonic profile: mov:20, push:6, mulss:4, addss:4, movss:3, cmp:3, pop:3, xor:2. Branch census: {"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x37c45 (FUN_00e17bcc). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0x219faf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 63 instructions)
```asm
00ff9faf push ebp
00ff9fb0 mov ebp esp
00ff9fb2 push ecx
00ff9fb3 push ecx
00ff9fb4 mov eax dword ptr [ebp + 8]
00ff9fb7 push ebx
00ff9fb8 mov ebx ecx
00ff9fba push esi
00ff9fbb mov ecx dword ptr [eax + 0x44]
00ff9fbe xor esi esi
00ff9fc0 push edi
00ff9fc1 mov edi dword ptr [ebx]
00ff9fc3 mov dword ptr [ebp - 4] ecx
00ff9fc6 test edi edi
00ff9fc8 je 0xffa053
00ff9fce mov eax dword ptr [ebx + 8]
00ff9fd1 test dword ptr [eax + esi*8 + 4] ecx
00ff9fd5 je 0xffa04a
00ff9fd7 mov eax dword ptr [eax + esi*8]
00ff9fda mov ecx eax
00ff9fdc mov dword ptr [ebp - 8] eax
00ff9fdf call 0xdeabb1
00ff9fe4 mov ecx dword ptr [ebp + 8]
00ff9fe7 movss xmm0 dword ptr [eax + 0x30]
00ff9fec subss xmm0 dword ptr [ecx + 0x10]
00ff9ff1 movss xmm1 dword ptr [eax + 0x38]
00ff9ff6 subss xmm1 dword ptr [ecx + 0x18]
00ff9ffb movss xmm2 dword ptr [eax + 0x4c]
00ffa000 mulss xmm0 xmm0
00ffa004 mulss xmm1 xmm1
00ffa008 addss xmm1 xmm0
00ffa00c movaps xmm0 xmm2
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
