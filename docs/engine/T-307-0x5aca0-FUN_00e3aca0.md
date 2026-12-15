# FUN_00e3aca0 (0x5aca0)

- Ticket: T-307
- RVA: `0x5aca0` / VA: `0xe3aca0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 251 bytes, decoded 251 bytes, 99 instructions
- Body SHA256: `bcfb815cfeca902695ad7b6dcb1e938cc078c9949ee4f4f0ba96b24959194f1b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-307-0x5aca0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5aca0.txt`

<!-- procedure-contracts: 0x5aca0 -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x5ac55 (FUN_00e3ac55), 0xae90 (FUN_00deae90)
- Direct callers observed (1 total): 0x32e010 (FUN_0110df68)
- Branch census: `{"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:27, push:18, sub:8, call:6, pop:5, cmp:5, add:5, cdq:3, idiv:3, movsd:3, lea:2, jmp:2
- SSE/FPU mnemonics: movsd
- Stack memory operands: 12
- Image immediates referenced: 0xe3ad96, 0xe3acf7, 0xe3acff, 0xdeb0d9, 0xe3ad4f, 0x11335fc, 0xe3ad79, 0x11335fc

## Supported behavioral claims
This body a 99-instruction body over 251 retained bytes with 1 observed direct callers. Mnemonic profile: mov:27, push:18, sub:8, call:6, pop:5, cmp:5, add:5, cdq:3. Branch census: {"calls_direct": 3, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x5ac55 (FUN_00e3ac55), 0xae90 (FUN_00deae90). Direct callers (sample): 0x32e010 (FUN_0110df68). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x5aca0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 99 instructions)
```asm
00e3aca0 push ebp
00e3aca1 mov ebp esp
00e3aca3 sub esp 0x14
00e3aca6 mov eax dword ptr [ebp + 8]
00e3aca9 mov ecx dword ptr [0x186a55c]
00e3acaf push ebx
00e3acb0 mov dword ptr [ebp - 4] eax
00e3acb3 sub eax ecx
00e3acb5 push esi
00e3acb6 push edi
00e3acb7 cdq
00e3acb8 push 0xc
00e3acba pop ebx
00e3acbb idiv ebx
00e3acbd mov edi eax
00e3acbf mov eax dword ptr [0x186a560]
00e3acc4 sub eax ecx
00e3acc6 cdq
00e3acc7 idiv ebx
00e3acc9 mov dword ptr [ebp - 0xc] eax
00e3accc cmp eax 0x15555555
00e3acd1 je 0xe3ad96
00e3acd7 lea esi [eax + 1]
00e3acda mov eax dword ptr [0x186a564]
00e3acdf sub eax ecx
00e3ace1 mov ecx 0x15555555
00e3ace6 cdq
00e3ace7 idiv ebx
00e3ace9 mov edx eax
00e3aceb shr edx 1
00e3aced sub ecx edx
00e3acef cmp eax ecx
```

## Acceptance
The per-RVA result in [acceptance-t307.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t307.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-307` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
