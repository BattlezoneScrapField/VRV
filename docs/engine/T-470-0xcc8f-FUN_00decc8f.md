# FUN_00decc8f (0xcc8f)

- Ticket: T-470
- RVA: `0xcc8f` / VA: `0xdecc8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 148 bytes, decoded 148 bytes, 42 instructions
- Body SHA256: `cad41638a42f5afdff3ee1e9f07ee31128e8c9a508b299d8ba1e0042c017c51a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-470-0xcc8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc8f.txt`

<!-- procedure-contracts: 0xcc8f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (36 total): 0xa8a3a (FUN_00e887f7), 0xb390e (FUN_00e93841), 0xb3919 (FUN_00e93841), 0xc7e7e (FUN_00ea74eb), 0xc7ea4 (FUN_00ea74eb), 0xc847d (FUN_00ea838d), 0xc849c (FUN_00ea838d), 0xc85ca (FUN_00ea838d)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mulss:11, mov:6, movss:6, movaps:5, push:3, subss:2, xorps:1, addss:1, comiss:1, jbe:1, sar:1, sub:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 6
- Image immediates referenced: 0x11fd0ec, 0xdecd0d, 0x11fd330, 0x11fd1d4

## Supported behavioral claims
A 42-instruction body over 148 retained bytes with 36 observed direct callers. Mnemonic profile: mulss:11, mov:6, movss:6, movaps:5, push:3, subss:2, xorps:1, addss:1, comiss:1, jbe:1, sar:1, sub:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xa8a3a (FUN_00e887f7), 0xb390e (FUN_00e93841), 0xb3919 (FUN_00e93841), 0xc7e7e (FUN_00ea74eb), 0xc7ea4 (FUN_00ea74eb), 0xc847d (FUN_00ea838d). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xcc8f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00decc8f push ebp
00decc90 mov ebp esp
00decc92 push ecx
00decc93 movss xmm4 dword ptr [edx + 4]
00decc98 xorps xmm5 xmm5
00decc9b movss xmm3 dword ptr [edx]
00decc9f movaps xmm0 xmm4
00decca2 movaps xmm2 xmm3
00decca5 mulss xmm0 xmm4
00decca9 push esi
00deccaa mulss xmm2 xmm3
00deccae mov esi ecx
00deccb0 addss xmm2 xmm0
00deccb4 comiss xmm2 dword ptr [0x11fd0ec]
00deccbb jbe 0xdecd0d
00deccbd movss xmm5 dword ptr [0x11fd330]
00deccc5 mov eax 0x5f375a86
00deccca movss dword ptr [ebp - 4] xmm2
00decccf movaps xmm1 xmm5
00deccd2 mov ecx dword ptr [ebp - 4]
00deccd5 mulss xmm2 dword ptr [0x11fd1d4]
00deccdd sar ecx 1
00deccdf sub eax ecx
00decce1 mov dword ptr [ebp - 4] eax
00decce4 movaps xmm0 xmm2
00decce7 mulss xmm0 dword ptr [ebp - 4]
00deccec mulss xmm0 dword ptr [ebp - 4]
00deccf1 subss xmm1 xmm0
00deccf5 mulss xmm1 dword ptr [ebp - 4]
00deccfa movaps xmm0 xmm1
00deccfd mulss xmm0 xmm2
00decd01 mulss xmm0 xmm1
```

## Acceptance
The per-RVA result in [acceptance-t470.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t470.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-470` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
