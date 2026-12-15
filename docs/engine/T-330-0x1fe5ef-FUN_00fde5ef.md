# FUN_00fde5ef (0x1fe5ef)

- Ticket: T-330
- RVA: `0x1fe5ef` / VA: `0xfde5ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 17 instructions
- Body SHA256: `0c8784fe67bc55b068160f5d83e983b79a75d31e86657001aa489cffd878d652`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fe5ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fe5ef.txt`

<!-- procedure-contracts: 0x1fe5ef -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2018fc (FUN_00fe18fc), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fe5d7 (unnamed)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:4, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x1125ce0, 0xe539f5, 0xfe18fc, 0x11b8f90, 0xfe5285, 0xe539be

## Supported behavioral claims
This body a 17-instruction body over 59 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:5, call:4, and:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x2018fc (FUN_00fe18fc), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fe5d7 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fe5ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00fde5ef push 4
00fde5f1 mov eax 0x1125ce0
00fde5f6 call 0xe539f5
00fde5fb mov esi ecx
00fde5fd mov dword ptr [ebp - 0x10] esi
00fde600 push dword ptr [ebp + 0xc]
00fde603 push dword ptr [ebp + 8]
00fde606 call 0xfe18fc
00fde60b and dword ptr [ebp - 4] 0
00fde60f push ecx
00fde610 push dword ptr [ebp + 8]
00fde613 mov ecx esi
00fde615 mov dword ptr [esi] 0x11b8f90
00fde61b call 0xfe5285
00fde620 mov eax esi
00fde622 call 0xe539be
00fde627 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
