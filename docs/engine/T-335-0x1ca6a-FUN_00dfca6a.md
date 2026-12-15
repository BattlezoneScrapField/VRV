# FUN_00dfca6a (0x1ca6a)

- Ticket: T-335
- RVA: `0x1ca6a` / VA: `0xdfca6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 115 bytes, decoded 115 bytes, 45 instructions
- Body SHA256: `1223c271c9dd8c9a87d75844d485e49b946ca29fda82aa03235096bb15c0e5c4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1ca6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ca6a.txt`

<!-- procedure-contracts: 0x1ca6a -->

## Observed static contract
- Direct callees observed: 0x1ca09 (FUN_00dfca09), 0x1c9aa (FUN_00dfc9aa)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:13, push:8, movss:3, jmp:3, call:3, add:3, pop:3, cmp:3, jne:3, movaps:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0xdfca94, 0xdfca82, 0xdfcab1, 0xdfca09, 0xdfcaa2, 0xdfcace, 0xdfc9aa, 0xdfcac1

## Supported behavioral claims
This body a 45-instruction body over 115 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, push:8, movss:3, jmp:3, call:3, add:3, pop:3, cmp:3. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1ca09 (FUN_00dfca09), 0x1c9aa (FUN_00dfc9aa). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x1ca6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00dfca6a push ebp
00dfca6b mov ebp esp
00dfca6d push ecx
00dfca6e push esi
00dfca6f push edi
00dfca70 mov edi ecx
00dfca72 movaps xmm0 xmm1
00dfca75 movss dword ptr [ebp - 4] xmm0
00dfca7a mov byte ptr [edi + 0x24] 1
00dfca7e mov esi dword ptr [edi]
00dfca80 jmp 0xdfca94
00dfca82 push ecx
00dfca83 movss dword ptr [esp] xmm0
00dfca88 call dword ptr [esi + 4]
00dfca8b movss xmm0 dword ptr [ebp - 4]
00dfca90 add esi 8
00dfca93 pop ecx
00dfca94 cmp esi dword ptr [edi + 4]
00dfca97 jne 0xdfca82
00dfca99 mov byte ptr [edi + 0x24] 0
00dfca9d mov esi dword ptr [edi + 0xc]
00dfcaa0 jmp 0xdfcab1
00dfcaa2 push dword ptr [esi]
00dfcaa4 mov ecx edi
00dfcaa6 push dword ptr [esi + 4]
00dfcaa9 call 0xdfca09
00dfcaae add esi 8
00dfcab1 cmp esi dword ptr [edi + 0x10]
00dfcab4 jne 0xdfcaa2
00dfcab6 mov eax dword ptr [edi + 0xc]
00dfcab9 mov dword ptr [edi + 0x10] eax
00dfcabc mov esi dword ptr [edi + 0x18]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
