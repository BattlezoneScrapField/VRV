# FUN_00e2c4fe (0x4c4fe)

- Ticket: T-332
- RVA: `0x4c4fe` / VA: `0xe2c4fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 20 instructions
- Body SHA256: `7e9e398d81073bfdef7632245d96606f51192b3f1119e497e79d96bb6bb990f1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x4c4fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4c4fe.txt`

<!-- procedure-contracts: 0x4c4fe -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x4af6f (FUN_00e2aebd), 0x2ae905 (FUN_0108e8e2)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:7, call:4, mov:2, pop:2, and:1, lea:1, shl:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11196c0, 0xe539f5, 0x108e969, 0xe5366c, 0xe0c4d0, 0xe539be

## Supported behavioral claims
This body a 20-instruction body over 57 retained bytes with 2 observed direct callers. Mnemonic profile: push:7, call:4, mov:2, pop:2, and:1, lea:1, shl:1, add:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>), 0x739be (__EH_epilog3). Direct callers (sample): 0x4af6f (FUN_00e2aebd), 0x2ae905 (FUN_0108e8e2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4c4fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e2c4fe push 0
00e2c500 mov eax 0x11196c0
00e2c505 call 0xe539f5
00e2c50a and dword ptr [ebp - 4] 0
00e2c50e lea esi [ecx - 4]
00e2c511 push 0x108e969
00e2c516 push dword ptr [esi]
00e2c518 push 0x10
00e2c51a push ecx
00e2c51b call 0xe5366c
00e2c520 mov eax dword ptr [esi]
00e2c522 shl eax 4
00e2c525 add eax 4
00e2c528 push eax
00e2c529 push esi
00e2c52a call 0xe0c4d0
00e2c52f pop ecx
00e2c530 pop ecx
00e2c531 call 0xe539be
00e2c536 ret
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
