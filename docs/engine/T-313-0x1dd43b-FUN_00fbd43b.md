# FUN_00fbd43b (0x1dd43b)

- Ticket: T-313
- RVA: `0x1dd43b` / VA: `0xfbd43b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 21 instructions
- Body SHA256: `1c1c8b1eae385d9745e12bb8b5c5d7a80e4a8ac123cff98b9806647174889a75`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x1dd43b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd43b.txt`

<!-- procedure-contracts: 0x1dd43b -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x1db080 (FUN_00fbb080), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0xfc654 (FUN_00edc636)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:5, cmp:1, jne:1, and:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11249f7, 0xe539f5, 0xfbd47c, 0xe52e5d, 0xe5458d, 0xfbb080, 0xe539be

## Supported behavioral claims
This body a 21-instruction body over 71 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:5, call:5, cmp:1, jne:1, and:1, add:1, ret:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x1db080 (FUN_00fbb080), 0x739be (__EH_epilog3). Direct callers (sample): 0xfc654 (FUN_00edc636). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd43b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00fbd43b push 4
00fbd43d mov eax 0x11249f7
00fbd442 call 0xe539f5
00fbd447 cmp dword ptr [0x12a1a50] 0
00fbd44e jne 0xfbd47c
00fbd450 mov edi 0x250
00fbd455 push edi
00fbd456 call 0xe52e5d
00fbd45b mov esi eax
00fbd45d mov dword ptr [ebp - 0x10] esi
00fbd460 and dword ptr [ebp - 4] 0
00fbd464 push edi
00fbd465 push 0
00fbd467 push esi
00fbd468 call 0xe5458d
00fbd46d add esp 0x10
00fbd470 mov ecx esi
00fbd472 call 0xfbb080
00fbd477 mov dword ptr [0x12a1a50] eax
00fbd47c call 0xe539be
00fbd481 ret
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
