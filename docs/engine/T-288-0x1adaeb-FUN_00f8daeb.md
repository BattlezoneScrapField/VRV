# FUN_00f8daeb (0x1adaeb)

- Ticket: T-288
- RVA: `0x1adaeb` / VA: `0xf8daeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 448 bytes, decoded 448 bytes, 102 instructions
- Body SHA256: `a834c2389231f0a338daf6879f8a67c687bb1cd39bd69ef813ebefff68c1e01d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-288-0x1adaeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1adaeb.txt`

<!-- procedure-contracts: 0x1adaeb -->

## Observed static contract
- Direct callees observed: 0x1af974 (FUN_00f8f974), 0x21f83f (FUN_00fff83f), 0x2803bc (FUN_010603bc), 0x1af9cb (FUN_00f8f9cb), 0x16a9d (FUN_00df6a9d), 0x1a0188 (FUN_00f80188), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x1ade52 (FUN_00f8de23)
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:14, mov:13, movss:11, call:8, subss:8, movd:4, cvtdq2ps:4, mulss:4, addss:4, lea:4, xor:3, add:3
- SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subss, ucomiss
- Stack memory operands: 15
- Image immediates referenced: 0x123c034, 0xf8f974, 0x11fd7b0, 0xf8dbea, 0xfff83f, 0x11fd418, 0x11337d4, 0x124a490

## Supported behavioral claims
This body a 102-instruction body over 448 retained bytes with 1 observed direct callers. Mnemonic profile: push:14, mov:13, movss:11, call:8, subss:8, movd:4, cvtdq2ps:4, mulss:4. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1af974 (FUN_00f8f974), 0x21f83f (FUN_00fff83f), 0x2803bc (FUN_010603bc), 0x1af9cb (FUN_00f8f9cb), 0x16a9d (FUN_00df6a9d), 0x1a0188 (FUN_00f80188). Direct callers (sample): 0x1ade52 (FUN_00f8de23). SSE/FPU mnemonics: addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subss, ucomiss. These are static observations from the retained linear decode of 0x1adaeb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 102 instructions)
```asm
00f8daeb push ebp
00f8daec mov ebp esp
00f8daee sub esp 0x114
00f8daf4 mov eax dword ptr [0x123c034]
00f8daf9 xor eax ebp
00f8dafb mov dword ptr [ebp - 4] eax
00f8dafe push esi
00f8daff xor cl cl
00f8db01 call 0xf8f974
00f8db06 movss xmm1 dword ptr [0x1290df4]
00f8db0e ucomiss xmm1 dword ptr [0x11fd7b0]
00f8db15 lahf
00f8db16 test ah 0x44
00f8db19 jnp 0xf8dbea
00f8db1f mov eax dword ptr [0x129a174]
00f8db24 mov ecx dword ptr [0x12a2ec0]
00f8db2a subss xmm1 dword ptr [eax + 8]
00f8db2f movd xmm0 dword ptr [eax + 0x10]
00f8db34 cvtdq2ps xmm0 xmm0
00f8db37 mulss xmm1 dword ptr [eax + 4]
00f8db3c addss xmm1 xmm0
00f8db40 movss xmm0 dword ptr [0x1290de8]
00f8db48 subss xmm0 dword ptr [eax + 0xc]
00f8db4d movss dword ptr [ebp - 0x110] xmm1
00f8db55 movd xmm1 dword ptr [eax + 0x14]
00f8db5a mulss xmm0 dword ptr [eax + 4]
00f8db5f cvtdq2ps xmm1 xmm1
00f8db62 subss xmm1 xmm0
00f8db66 movss dword ptr [ebp - 0x10c] xmm1
00f8db6e call 0xfff83f
00f8db73 push ecx
00f8db74 push ecx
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
