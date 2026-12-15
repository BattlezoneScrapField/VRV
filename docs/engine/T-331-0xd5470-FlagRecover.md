# FlagRecover (0xd5470)

- Ticket: T-331
- RVA: `0xd5470` / VA: `0xeb5470`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 200 bytes, decoded 200 bytes, 61 instructions
- Body SHA256: `0728e12d5fd77c3ce0e3ecc41bd7e8361a558de033dc2f867e6592abc41c2d7f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd5470.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5470.txt`

<!-- procedure-contracts: 0xd5470 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x2256d5 (FUN_010056d5), 0x14ed2e (FUN_00f2ed2e), 0x182705 (FUN_00f62705), 0x1d5e2c (FUN_00fb5e2c), 0x10844 (FUN_00df0844), 0x1eba04 (FUN_00fcba04)
- Direct callers observed (1 total): 0x14e99e (FUN_00f2e8e2)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:15, push:9, call:9, pop:4, cmp:3, je:3, sub:2, xor:2, jne:2, test:2, movss:2, add:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0x123d730, 0xeb552a, 0xf36c88, 0xf36c88, 0xeb552a, 0xeb552a, 0xeb54d9

## Supported behavioral claims
This body a 61-instruction body over 200 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:9, call:9, pop:4, cmp:3, je:3, sub:2, xor:2. Branch census: {"calls_direct": 9, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x2256d5 (FUN_010056d5), 0x14ed2e (FUN_00f2ed2e), 0x182705 (FUN_00f62705), 0x1d5e2c (FUN_00fb5e2c). Direct callers (sample): 0x14e99e (FUN_00f2e8e2). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd5470; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00eb5470 push ebp
00eb5471 mov ebp esp
00eb5473 sub esp 0x404
00eb5479 mov eax dword ptr [0x123c034]
00eb547e xor eax ebp
00eb5480 mov dword ptr [ebp - 4] eax
00eb5483 cmp dword ptr [0x123d730] 0
00eb548a mov ecx dword ptr [ebp + 8]
00eb548d push esi
00eb548e mov esi dword ptr [ebp + 0xc]
00eb5491 push edi
00eb5492 jne 0xeb552a
00eb5498 call 0xf36c88
00eb549d mov ecx esi
00eb549f mov edi eax
00eb54a1 call 0xf36c88
00eb54a6 mov esi eax
00eb54a8 test edi edi
00eb54aa je 0xeb552a
00eb54ac test esi esi
00eb54ae je 0xeb552a
00eb54b0 cmp esi dword ptr [0x126d8c8]
00eb54b6 jne 0xeb54d9
00eb54b8 movss xmm1 dword ptr [0x11fd520]
00eb54c0 movss xmm0 dword ptr [0x11fd27c]
00eb54c8 push ecx
00eb54c9 mov eax esp
00eb54cb mov dword ptr [eax] 0xff00
00eb54d1 call 0x10056d5
00eb54d6 add esp 4
00eb54d9 mov ecx edi
00eb54db call 0xf2ed2e
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
