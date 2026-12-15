# FUN_00e1e5ef (0x3e5ef)

- Ticket: T-311
- RVA: `0x3e5ef` / VA: `0xe1e5ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 95 bytes, decoded 95 bytes, 42 instructions
- Body SHA256: `a329baeeffffaed1d97ff8286ccc0ca2a308fe1ee84a8dcc464905760238aa17`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x3e5ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3e5ef.txt`

<!-- procedure-contracts: 0x3e5ef -->

## Observed static contract
- Direct callees observed: 0x3e934 (FUN_00e1e934), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (15 total): 0x3e54a (FUN_00e1e4bf), 0x3eff8 (FUN_00e1eeaf), 0x254082 (FUN_01034035), 0x2563c0 (FUN_010362c8), 0x2563cb (FUN_010362c8), 0x25679f (FUN_01036706), 0x2567ee (FUN_01036706), 0x2568b6 (FUN_01036706)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:14, push:7, pop:6, inc:2, cmp:2, call:2, and:2, ja:1, lea:1, add:1, dec:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1e60d, 0xe1e934, 0xe1e639, 0xdeb0d9

## Supported behavioral claims
This body a 42-instruction body over 95 retained bytes with 15 observed direct callers. Mnemonic profile: mov:14, push:7, pop:6, inc:2, cmp:2, call:2, and:2, ja:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x3e934 (FUN_00e1e934), 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>). Direct callers (sample): 0x3e54a (FUN_00e1e4bf), 0x3eff8 (FUN_00e1eeaf), 0x254082 (FUN_01034035), 0x2563c0 (FUN_010362c8), 0x2563cb (FUN_010362c8), 0x25679f (FUN_01036706). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3e5ef; no runtime behavior is claimed.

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
00e1e5ef push ebp
00e1e5f0 mov ebp esp
00e1e5f2 push ebx
00e1e5f3 mov ebx ecx
00e1e5f5 push esi
00e1e5f6 push edi
00e1e5f7 mov eax dword ptr [ebx + 0x10]
00e1e5fa mov ecx dword ptr [ebx + 8]
00e1e5fd inc eax
00e1e5fe cmp ecx eax
00e1e600 ja 0xe1e60d
00e1e602 push ecx
00e1e603 mov ecx ebx
00e1e605 call 0xe1e934
00e1e60a mov ecx dword ptr [ebx + 8]
00e1e60d lea eax [ecx - 1]
00e1e610 and dword ptr [ebx + 0xc] eax
00e1e613 mov edi dword ptr [ebx + 0x10]
00e1e616 add edi dword ptr [ebx + 0xc]
00e1e619 mov eax dword ptr [ebx + 8]
00e1e61c dec eax
00e1e61d and edi eax
00e1e61f mov eax dword ptr [ebx + 4]
00e1e622 cmp dword ptr [eax + edi*4] 0
00e1e626 jne 0xe1e639
00e1e628 push 0x24
00e1e62a call 0xdeb0d9
00e1e62f pop ecx
00e1e630 mov ecx dword ptr [ebx + 4]
00e1e633 mov dword ptr [ecx + edi*4] eax
00e1e636 mov eax dword ptr [ebx + 4]
00e1e639 mov edi dword ptr [eax + edi*4]
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
