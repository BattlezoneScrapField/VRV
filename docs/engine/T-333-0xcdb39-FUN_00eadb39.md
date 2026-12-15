# FUN_00eadb39 (0xcdb39)

- Ticket: T-333
- RVA: `0xcdb39` / VA: `0xeadb39`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 409 bytes, decoded 409 bytes, 94 instructions
- Body SHA256: `87d39472ecb3c73cf27f06d7f4e875ec59b4c649eb809971ff1821ed68942022`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xcdb39.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcdb39.txt`

<!-- procedure-contracts: 0xcdb39 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0xabb1 (FUN_00deabb1), 0x253ea2 (FUN_01033ea2), 0xcd9c1 (FUN_00ead9c1), 0xc38cf (FUN_00ea38cf)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:28, mov:14, call:7, mulss:5, subss:4, push:3, addss:3, comiss:3, jbe:3, test:2, jne:2, xor:2
- SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss
- Stack memory operands: 14
- Image immediates referenced: 0xdeb37d, 0xeadb68, 0xeadccf, 0xdeabb1, 0x11fd27c, 0xeadc1e, 0x11fd6d0, 0x1051b54

## Supported behavioral claims
This body a 94-instruction body over 409 retained bytes with 0 observed direct callers. Mnemonic profile: movss:28, mov:14, call:7, mulss:5, subss:4, push:3, addss:3, comiss:3. Branch census: {"calls_direct": 7, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0x271b54 (FUN_01051b54), 0xabb1 (FUN_00deabb1), 0x253ea2 (FUN_01033ea2), 0xcd9c1 (FUN_00ead9c1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xcdb39; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 94 instructions)
```asm
00eadb39 push ebp
00eadb3a mov ebp esp
00eadb3c sub esp 0x14
00eadb3f push esi
00eadb40 mov esi ecx
00eadb42 mov ecx dword ptr [esi + 0x124]
00eadb48 call 0xdeb37d
00eadb4d mov dword ptr [esi + 0xb4] eax
00eadb53 test eax eax
00eadb55 jne 0xeadb68
00eadb57 mov dword ptr [esi + 0x12c] 0x13
00eadb61 xor al al
00eadb63 jmp 0xeadccf
00eadb68 mov ecx eax
00eadb6a call 0xdeabb1
00eadb6f movss xmm3 dword ptr [esi + 0x1c]
00eadb74 movss xmm2 dword ptr [esi + 0x24]
00eadb79 movss xmm0 dword ptr [eax + 0x34]
00eadb7e movss xmm1 dword ptr [eax + 0x30]
00eadb83 movss dword ptr [ebp - 0x10] xmm0
00eadb88 movss xmm0 dword ptr [eax + 0x38]
00eadb8d movss dword ptr [ebp - 8] xmm0
00eadb92 subss xmm0 xmm2
00eadb96 movss dword ptr [ebp - 4] xmm1
00eadb9b subss xmm1 xmm3
00eadb9f mulss xmm0 xmm0
00eadba3 mulss xmm1 xmm1
00eadba7 addss xmm0 xmm1
00eadbab comiss xmm0 dword ptr [0x11fd27c]
00eadbb2 jbe 0xeadc1e
00eadbb4 movss xmm0 dword ptr [esi + 0x20]
00eadbb9 lea ecx [ebp - 0x10]
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
