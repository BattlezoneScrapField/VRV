# FUN_00e8dc3b (0xadc3b)

- Ticket: T-330
- RVA: `0xadc3b` / VA: `0xe8dc3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 725 bytes, decoded 725 bytes, 164 instructions
- Body SHA256: `afcb9220728a8a8eee88bbc78cd3252ff92f0c49448a775655542d54b2986956`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xadc3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xadc3b.txt`

<!-- procedure-contracts: 0xadc3b -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xabb1 (FUN_00deabb1), 0x3372c1 (FUN_011172c1), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f)
- Direct callers observed (1 total): 0xae08b (unnamed)
- Branch census: `{"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:40, mov:31, call:12, comiss:11, push:9, addss:9, mulss:7, pop:6, subss:5, movsd:5, jbe:4, xorps:4
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 43
- Image immediates referenced: 0x111d128, 0xe539f5, 0xec6bc0, 0x1186c84, 0xdeabb1, 0x11337dc, 0x11fd1d4, 0xe8dcdf

## Supported behavioral claims
This body a 164-instruction body over 725 retained bytes with 1 observed direct callers. Mnemonic profile: movss:40, mov:31, call:12, comiss:11, push:9, addss:9, mulss:7, pop:6. Branch census: {"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 11, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xe6bc0 (FUN_00ec6bc0), 0xabb1 (FUN_00deabb1), 0x3372c1 (FUN_011172c1), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f). Direct callers (sample): 0xae08b (unnamed). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0xadc3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 164 instructions)
```asm
00e8dc3b push 0x14
00e8dc3d mov eax 0x111d128
00e8dc42 call 0xe539f5
00e8dc47 mov edi ecx
00e8dc49 mov dword ptr [ebp - 0x18] edi
00e8dc4c mov ebx dword ptr [ebp + 8]
00e8dc4f xor esi esi
00e8dc51 push esi
00e8dc52 push ebx
00e8dc53 call 0xec6bc0
00e8dc58 mov dword ptr [ebp - 4] esi
00e8dc5b mov ecx ebx
00e8dc5d mov dword ptr [edi + 0x17c] esi
00e8dc63 mov esi dword ptr [ebp + 0xc]
00e8dc66 mov dword ptr [edi] 0x1186c84
00e8dc6c mov eax dword ptr [esi]
00e8dc6e mov dword ptr [edi + 0x164] eax
00e8dc74 mov eax dword ptr [esi + 4]
00e8dc77 mov dword ptr [edi + 0x168] eax
00e8dc7d mov eax dword ptr [esi + 8]
00e8dc80 mov dword ptr [edi + 0x16c] eax
00e8dc86 call 0xdeabb1
00e8dc8b movss xmm0 dword ptr [esi + 8]
00e8dc90 movss xmm1 dword ptr [esi]
00e8dc94 push ecx
00e8dc95 subss xmm0 dword ptr [eax + 0x38]
00e8dc9a subss xmm1 dword ptr [eax + 0x30]
00e8dc9f push ecx
00e8dca0 movss dword ptr [ebp + 8] xmm0
00e8dca5 cvtps2pd xmm0 xmm1
00e8dca8 movss dword ptr [ebp - 0x14] xmm1
00e8dcad movsd qword ptr [esp] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
