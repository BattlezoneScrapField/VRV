# IFace_SetFloat (0x9f8f2)

- Ticket: T-335
- RVA: `0x9f8f2` / VA: `0xe7f8f2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 12 instructions
- Body SHA256: `bb4866614d56a67017e979f600835cab2c999582a8d1997c9d24ae66ed5227ef`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x9f8f2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f8f2.txt`

<!-- procedure-contracts: 0x9f8f2 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6)
- Direct callers observed (41 total): 0xafd48 (FUN_00e8fb95), 0xafd59 (FUN_00e8fb95), 0xafd6a (FUN_00e8fb95), 0xafd7b (FUN_00e8fb95), 0xafd8c (FUN_00e8fb95), 0xafd9d (FUN_00e8fb95), 0xafdae (FUN_00e8fb95), 0xafdbf (FUN_00e8fb95)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, je:1, movss:1, jmp:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 2
- Image immediates referenced: 0x11135b6, 0xe7f90e, 0x11142f4

## Supported behavioral claims
This body a 12-instruction body over 30 retained bytes with 41 observed direct callers. Mnemonic profile: mov:3, pop:2, push:1, call:1, test:1, je:1, movss:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6). Direct callers (sample): 0xafd48 (FUN_00e8fb95), 0xafd59 (FUN_00e8fb95), 0xafd6a (FUN_00e8fb95), 0xafd7b (FUN_00e8fb95), 0xafd8c (FUN_00e8fb95), 0xafd9d (FUN_00e8fb95). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x9f8f2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00e7f8f2 push ebp
00e7f8f3 mov ebp esp
00e7f8f5 mov ecx dword ptr [ebp + 8]
00e7f8f8 call 0x11135b6
00e7f8fd test eax eax
00e7f8ff je 0xe7f90e
00e7f901 movss xmm1 dword ptr [ebp + 0xc]
00e7f906 mov ecx eax
00e7f908 pop ebp
00e7f909 jmp 0x11142f4
00e7f90e pop ebp
00e7f90f ret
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
