# FUN_00e9eadb (0xbeadb)

- Ticket: T-327
- RVA: `0xbeadb` / VA: `0xe9eadb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 456 bytes, decoded 456 bytes, 120 instructions
- Body SHA256: `8f4a52db0dc1e26262d6784fc58063dcd9faa7486a20ebbd74e8ed4056aaf73b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0xbeadb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbeadb.txt`

<!-- procedure-contracts: 0xbeadb -->

## Observed static contract
- Direct callees observed: 0x155757 (FUN_00f35757), 0xa1fe1 (FUN_00e81fe1), 0xbddac (FUN_00e9ddac), 0xa309e (FUN_00e8309e), 0x15cce7 (FUN_00f3cce7), 0xe6ce (FUN_00dee6ce), 0x156c0e (FUN_00f36c0e), 0xa0621 (FUN_00e80621)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "calls_indirect": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:38, push:17, call:13, movss:9, movups:8, movaps:8, lea:4, pop:4, xor:3, test:3, je:3, and:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss
- Stack memory operands: 30
- Image immediates referenced: 0x123c034, 0xf35757, 0xe81fe1, 0xe9ec8d, 0xe9ddac, 0xe8309e, 0x1133958, 0xe9ebdf

## Supported behavioral claims
This body a 120-instruction body over 456 retained bytes with 0 observed direct callers. Mnemonic profile: mov:38, push:17, call:13, movss:9, movups:8, movaps:8, lea:4, pop:4. Branch census: {"calls_direct": 9, "calls_indirect": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x155757 (FUN_00f35757), 0xa1fe1 (FUN_00e81fe1), 0xbddac (FUN_00e9ddac), 0xa309e (FUN_00e8309e), 0x15cce7 (FUN_00f3cce7), 0xe6ce (FUN_00dee6ce). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss. These are static observations from the retained linear decode of 0xbeadb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 120 instructions)
```asm
00e9eadb push ebp
00e9eadc mov ebp esp
00e9eade and esp 0xfffffff0
00e9eae1 sub esp 0xa8
00e9eae7 mov eax dword ptr [0x123c034]
00e9eaec xor eax esp
00e9eaee mov dword ptr [esp + 0xa4] eax
00e9eaf5 mov eax dword ptr [ebp + 8]
00e9eaf8 push esi
00e9eaf9 push edi
00e9eafa push eax
00e9eafb movss xmm0 dword ptr [eax]
00e9eaff mov esi ecx
00e9eb01 movss dword ptr [esp + 0xc] xmm0
00e9eb07 call 0xf35757
00e9eb0c movss xmm0 dword ptr [esi + 0x940]
00e9eb14 lea edi [esi + 0x950]
00e9eb1a addss xmm0 dword ptr [esp + 8]
00e9eb20 push dword ptr [esi + 0x93c]
00e9eb26 mov edx edi
00e9eb28 mov ecx esi
00e9eb2a movss dword ptr [esi + 0x940] xmm0
00e9eb32 call 0xe81fe1
00e9eb37 mov eax dword ptr [esi + 0x93c]
00e9eb3d movss xmm0 dword ptr [esi + 0x940]
00e9eb45 pop ecx
00e9eb46 comiss xmm0 dword ptr [eax + 0x670]
00e9eb4d jb 0xe9ec8d
00e9eb53 mov ecx esi
00e9eb55 call 0xe9ddac
00e9eb5a movups xmm0 xmmword ptr [edi]
00e9eb5d mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
