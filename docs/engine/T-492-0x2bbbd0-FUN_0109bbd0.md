# FUN_0109bbd0 (0x2bbbd0)

- Ticket: T-492
- RVA: `0x2bbbd0` / VA: `0x109bbd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 476 bytes, decoded 476 bytes, 106 instructions
- Body SHA256: `32879636622b011857f4b2dbac0b3b58ddc8eb79db4fb2de893ebe42b5ec12f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-492-0x2bbbd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2bbbd0.txt`

<!-- procedure-contracts: 0x2bbbd0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (11 total): 0x2257b0 (FUN_01005728), 0x228c0a (FUN_01008b2c), 0x22d379 (unnamed), 0x22f87c (FUN_0100f7b2), 0x2302e7 (FUN_01010232), 0x25eaf5 (FUN_0103e9e4), 0x26328f (FUN_01043260), 0x2632ef (FUN_010432c0)
- Branch census: `{"jumps_conditional": 6, "returns": 3}`
- Mnemonic profile: mulss:24, movss:17, subss:12, addss:11, movaps:10, mov:6, comiss:6, xorps:3, jbe:3, pop:3, ret:3, push:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 3
- Image immediates referenced: 0x109bda4, 0x109bd9c, 0x109bda4, 0x109bda4, 0x11ff180, 0x109bd9c, 0x109bd9c

## Supported behavioral claims
A 106-instruction body over 476 retained bytes with 11 observed direct callers. Mnemonic profile: mulss:24, movss:17, subss:12, addss:11, movaps:10, mov:6, comiss:6, xorps:3, jbe:3, pop:3, ret:3, push:2. Branch census: {"jumps_conditional": 6, "returns": 3}. Resolved callees (sample): none. Direct callers (sample): 0x2257b0 (FUN_01005728), 0x228c0a (FUN_01008b2c), 0x22d379 (unnamed), 0x22f87c (FUN_0100f7b2), 0x2302e7 (FUN_01010232), 0x25eaf5 (FUN_0103e9e4). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0x2bbbd0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 106 instructions)
```asm
0109bbd0 push ebp
0109bbd1 mov ebp esp
0109bbd3 push ecx
0109bbd4 mov eax dword ptr [ebp + 8]
0109bbd7 movaps xmm7 xmm2
0109bbda movss xmm4 dword ptr [ecx + 0x570]
0109bbe2 movss xmm2 dword ptr [ecx + 0x574]
0109bbea movss xmm1 dword ptr [ecx + 0x578]
0109bbf2 movss xmm5 dword ptr [eax]
0109bbf6 movss xmm6 dword ptr [eax + 8]
0109bbfb subss xmm4 xmm5
0109bbff movss xmm0 dword ptr [ecx + 0x57c]
0109bc07 subss xmm1 xmm6
0109bc0b movss dword ptr [ebp - 4] xmm3
0109bc10 addss xmm0 xmm7
0109bc14 movss xmm3 dword ptr [eax + 4]
0109bc19 subss xmm2 xmm3
0109bc1d mulss xmm4 xmm4
0109bc21 mulss xmm1 xmm1
0109bc25 mulss xmm2 xmm2
0109bc29 mulss xmm0 xmm0
0109bc2d addss xmm2 xmm4
0109bc31 addss xmm2 xmm1
0109bc35 comiss xmm2 xmm0
0109bc38 ja 0x109bda4
0109bc3e cmp byte ptr [ecx + 0x5be] 0
0109bc45 jne 0x109bd9c
0109bc4b movss xmm2 dword ptr [ecx + 0x59c]
0109bc53 movaps xmm4 xmm3
0109bc56 movss xmm0 dword ptr [ecx + 0x590]
0109bc5e movss xmm1 dword ptr [ecx + 0x584]
0109bc66 mulss xmm2 xmm7
```

## Acceptance
The per-RVA result in [acceptance-t492.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t492.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-492` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
