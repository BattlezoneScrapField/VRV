# FUN_00f8cda4 (0x1acda4)

- Ticket: T-332
- RVA: `0x1acda4` / VA: `0xf8cda4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 579 bytes, decoded 579 bytes, 140 instructions
- Body SHA256: `3ee9228bdda6a1bf2e50b02d243e6594cadff43b527ae2261da805d5b3311a0d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1acda4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1acda4.txt`

<!-- procedure-contracts: 0x1acda4 -->

## Observed static contract
- Direct callees observed: 0xe692 (FUN_00dee692), 0x19ffce (FUN_00f7ffce), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030)
- Direct callers observed (1 total): 0x1ac790 (FUN_00f8c5cb)
- Branch census: `{"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:41, mov:21, call:19, lea:18, add:7, movss:6, cvtps2pd:6, movsd:6, pop:4, xor:3, and:3, sub:1
- SSE/FPU mnemonics: cvtps2pd, movsd, movss
- Stack memory operands: 25
- Image immediates referenced: 0x123c034, 0x11ab590, 0xdee692, 0x124a498, 0x124a494, 0xf7ffce, 0x11ab5ac, 0xdede77

## Supported behavioral claims
This body a 140-instruction body over 579 retained bytes with 1 observed direct callers. Mnemonic profile: push:41, mov:21, call:19, lea:18, add:7, movss:6, cvtps2pd:6, movsd:6. Branch census: {"calls_direct": 18, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xe692 (FUN_00dee692), 0x19ffce (FUN_00f7ffce), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030), 0xde77 (FUN_00dede77), 0x1a0030 (FUN_00f80030). Direct callers (sample): 0x1ac790 (FUN_00f8c5cb). SSE/FPU mnemonics: cvtps2pd, movsd, movss. These are static observations from the retained linear decode of 0x1acda4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 140 instructions)
```asm
00f8cda4 push ebp
00f8cda5 mov ebp esp
00f8cda7 sub esp 0x308
00f8cdad mov eax dword ptr [0x123c034]
00f8cdb2 xor eax ebp
00f8cdb4 mov dword ptr [ebp - 4] eax
00f8cdb7 push esi
00f8cdb8 mov esi ecx
00f8cdba push edi
00f8cdbb mov eax dword ptr [esi + 0x2e0]
00f8cdc1 and eax 0xfffff
00f8cdc6 push eax
00f8cdc7 lea eax [esi + 4]
00f8cdca push eax
00f8cdcb lea eax [ebp - 0x308]
00f8cdd1 push 0x11ab590
00f8cdd6 push eax
00f8cdd7 call 0xdee692
00f8cddc mov edx dword ptr [0x124a498]
00f8cde2 lea ecx [ebp - 0x308]
00f8cde8 add esp 0xc
00f8cdeb push dword ptr [0x124a494]
00f8cdf1 call 0xf7ffce
00f8cdf6 mov eax dword ptr [0x12a8e18]
00f8cdfb movss xmm0 dword ptr [eax + 0xb0]
00f8ce03 lea eax [ebp - 0x208]
00f8ce09 cvtps2pd xmm0 xmm0
00f8ce0c movsd qword ptr [esp] xmm0
00f8ce11 push 0x11ab5ac
00f8ce16 push eax
00f8ce17 call 0xdede77
00f8ce1c mov edx dword ptr [0x124a498]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
