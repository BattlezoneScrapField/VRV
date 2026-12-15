# FUN_00dfafc8 (0x1afc8)

- Ticket: T-436
- RVA: `0x1afc8` / VA: `0xdfafc8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 180 bytes, decoded 180 bytes, 76 instructions
- Body SHA256: `b0cf300713b7a3b461a5a24c6573c2e00408621cb8980b27a15ac9a5740ce776`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-436-0x1afc8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1afc8.txt`

<!-- procedure-contracts: 0x1afc8 -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b)
- Direct callers observed (1 total): 0x1bef5 (FUN_00dfbc5c)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:20, push:14, pop:10, movups:8, xor:3, mul:3, seto:3, neg:3, or:3, call:3, lea:2, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe52e9b, 0xe52e9b, 0xe52e9b

## Supported behavioral claims
This body a 76-instruction body over 180 retained bytes with 1 observed direct callers. Mnemonic profile: mov:20, push:14, pop:10, movups:8, xor:3, mul:3, seto:3, neg:3, or:3, call:3, lea:2, and:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b). Direct callers (sample): 0x1bef5 (FUN_00dfbc5c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1afc8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 76 instructions)
```asm
00dfafc8 push ebx
00dfafc9 mov ebx esp
00dfafcb push ecx
00dfafcc push ecx
00dfafcd and esp 0xfffffff8
00dfafd0 add esp 4
00dfafd3 push ebp
00dfafd4 mov ebp dword ptr [ebx + 4]
00dfafd7 mov dword ptr [esp + 4] ebp
00dfafdb mov ebp esp
00dfafdd push ecx
00dfafde push ecx
00dfafdf mov eax dword ptr [ebx + 0xc]
00dfafe2 mov edx dword ptr [ebx + 8]
00dfafe5 push esi
00dfafe6 push edi
00dfafe7 movups xmm0 xmmword ptr [eax]
00dfafea mov edi ecx
00dfafec lea esi [edx + edx]
00dfafef push 2
00dfaff1 movups xmmword ptr [edi + 0x10] xmm0
00dfaff5 movups xmm0 xmmword ptr [eax + 0x10]
00dfaff9 movups xmmword ptr [edi + 0x20] xmm0
00dfaffd movups xmm0 xmmword ptr [eax + 0x20]
00dfb001 movups xmmword ptr [edi + 0x30] xmm0
00dfb005 movups xmm0 xmmword ptr [eax + 0x30]
00dfb009 imul eax edx 6
00dfb00c movups xmmword ptr [edi + 0x40] xmm0
00dfb010 pop edx
00dfb011 mov dword ptr [edi] 1
00dfb017 mov dword ptr [edi + 8] esi
00dfb01a lea ecx [eax - 6]
```

## Acceptance
The per-RVA result in [acceptance-t436.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t436.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-436` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
