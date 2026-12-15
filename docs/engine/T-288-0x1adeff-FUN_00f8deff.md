# FUN_00f8deff (0x1adeff)

- Ticket: T-288
- RVA: `0x1adeff` / VA: `0xf8deff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 598 bytes, decoded 598 bytes, 128 instructions
- Body SHA256: `d8b2dee8cac4b2b7e2e6823012ca7eb4b6938b099abb0de0f1850cfcd4de8f47`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-288-0x1adeff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1adeff.txt`

<!-- procedure-contracts: 0x1adeff -->

## Observed static contract
- Direct callees observed: 0x21f83f (FUN_00fff83f), 0x1a0188 (FUN_00f80188), 0xde77 (FUN_00dede77), 0x1a0188 (FUN_00f80188), 0x1a0188 (FUN_00f80188), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1afdf4 (unnamed), 0x1aff31 (FUN_00f8fe66)
- Branch census: `{"calls_direct": 6, "calls_indirect": 6, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:29, call:12, movss:12, movsd:11, lea:9, mov:8, pop:7, fstp:6, add:5, cvtps2pd:4, fadd:4, xor:3
- SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss
- Stack memory operands: 45
- Image immediates referenced: 0x123c034, 0xfff83f, 0x11fd588, 0x11337d4, 0x11fd5c0, 0x11337d4, 0x124a494, 0x124a38c

## Supported behavioral claims
This body a 128-instruction body over 598 retained bytes with 2 observed direct callers. Mnemonic profile: push:29, call:12, movss:12, movsd:11, lea:9, mov:8, pop:7, fstp:6. Branch census: {"calls_direct": 6, "calls_indirect": 6, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x21f83f (FUN_00fff83f), 0x1a0188 (FUN_00f80188), 0xde77 (FUN_00dede77), 0x1a0188 (FUN_00f80188), 0x1a0188 (FUN_00f80188), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1afdf4 (unnamed), 0x1aff31 (FUN_00f8fe66). SSE/FPU mnemonics: addss, cvtps2pd, movsd, movss, mulss. These are static observations from the retained linear decode of 0x1adeff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 128 instructions)
```asm
00f8deff push ebp
00f8df00 mov ebp esp
00f8df02 sub esp 0x244
00f8df08 mov eax dword ptr [0x123c034]
00f8df0d xor eax ebp
00f8df0f mov dword ptr [ebp - 4] eax
00f8df12 mov ecx dword ptr [0x12a2ec0]
00f8df18 push esi
00f8df19 call 0xfff83f
00f8df1e push ecx
00f8df1f push ecx
00f8df20 movsd xmm0 qword ptr [eax + 0x90]
00f8df28 cvtpd2ps xmm0 xmm0
00f8df2c movss dword ptr [ebp - 0x210] xmm0
00f8df34 mulss xmm0 dword ptr [0x11fd588]
00f8df3c cvtps2pd xmm0 xmm0
00f8df3f movsd qword ptr [esp] xmm0
00f8df44 call dword ptr [0x11337d4]
00f8df4a movss xmm0 dword ptr [ebp - 0x210]
00f8df52 mulss xmm0 dword ptr [0x11fd5c0]
00f8df5a fst qword ptr [ebp - 0x228]
00f8df60 fstp dword ptr [ebp - 0x214]
00f8df66 cvtps2pd xmm0 xmm0
00f8df69 movsd qword ptr [ebp - 0x230] xmm0
00f8df71 movsd qword ptr [esp] xmm0
00f8df76 call dword ptr [0x11337d4]
00f8df7c mov eax dword ptr [0x124a494]
00f8df81 lea edx [ebp - 0x21c]
00f8df87 movss xmm1 dword ptr [ebp - 0x214]
00f8df8f add esp 8
00f8df92 cmp dword ptr [0x1290e04] 2
00f8df99 fst qword ptr [ebp - 0x238]
```

## Acceptance
The per-RVA result in [acceptance-t288.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t288.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-288` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
