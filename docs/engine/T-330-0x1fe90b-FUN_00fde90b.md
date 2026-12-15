# FUN_00fde90b (0x1fe90b)

- Ticket: T-330
- RVA: `0x1fe90b` / VA: `0xfde90b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 17 instructions
- Body SHA256: `caa3744375f58cdd1daab2c95d970cccf4a2a6f3bc2753a553e17c1c5e532c5a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1fe90b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fe90b.txt`

<!-- procedure-contracts: 0x1fe90b -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x1fbbb1 (FUN_00fdbbb1), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1fe8f3 (unnamed)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:4, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x1125d74, 0xe539f5, 0xfdbbb1, 0x11b916c, 0xfe5285, 0xe539be

## Supported behavioral claims
This body a 17-instruction body over 59 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:5, call:4, and:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x1fbbb1 (FUN_00fdbbb1), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3). Direct callers (sample): 0x1fe8f3 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fe90b; no runtime behavior is claimed.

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
00fde90b push 4
00fde90d mov eax 0x1125d74
00fde912 call 0xe539f5
00fde917 mov esi ecx
00fde919 mov dword ptr [ebp - 0x10] esi
00fde91c push dword ptr [ebp + 0xc]
00fde91f push dword ptr [ebp + 8]
00fde922 call 0xfdbbb1
00fde927 and dword ptr [ebp - 4] 0
00fde92b push ecx
00fde92c push dword ptr [ebp + 8]
00fde92f mov ecx esi
00fde931 mov dword ptr [esi] 0x11b916c
00fde937 call 0xfe5285
00fde93c mov eax esi
00fde93e call 0xe539be
00fde943 ret 8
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
