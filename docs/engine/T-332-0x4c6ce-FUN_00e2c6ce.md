# FUN_00e2c6ce (0x4c6ce)

- Ticket: T-332
- RVA: `0x4c6ce` / VA: `0xe2c6ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 19 instructions
- Body SHA256: `4ec2cead92ec57c1d5d17921947de1e2bab63cca1e0915b2170bf846c48ecf79`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x4c6ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4c6ce.txt`

<!-- procedure-contracts: 0x4c6ce -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x739be (__EH_epilog3)
- Direct callers observed (3 total): 0x4c434 (FUN_00e2c415), 0x4c603 (FUN_00e2c5b8), 0x4c67c (FUN_00e2c635)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:7, call:4, mov:2, lea:2, pop:2, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11196c0, 0xe539f5, 0xdeabb0, 0xe5366c, 0xe0c4d0, 0xe539be

## Supported behavioral claims
This body a 19-instruction body over 58 retained bytes with 3 observed direct callers. Mnemonic profile: push:7, call:4, mov:2, lea:2, pop:2, and:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x739be (__EH_epilog3). Direct callers (sample): 0x4c434 (FUN_00e2c415), 0x4c603 (FUN_00e2c5b8), 0x4c67c (FUN_00e2c635). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4c6ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00e2c6ce push 0
00e2c6d0 mov eax 0x11196c0
00e2c6d5 call 0xe539f5
00e2c6da and dword ptr [ebp - 4] 0
00e2c6de lea esi [ecx - 4]
00e2c6e1 push 0xdeabb0
00e2c6e6 push dword ptr [esi]
00e2c6e8 push 8
00e2c6ea push ecx
00e2c6eb call 0xe5366c
00e2c6f0 mov eax dword ptr [esi]
00e2c6f2 lea eax [eax*8 + 4]
00e2c6f9 push eax
00e2c6fa push esi
00e2c6fb call 0xe0c4d0
00e2c700 pop ecx
00e2c701 pop ecx
00e2c702 call 0xe539be
00e2c707 ret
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
