# FUN_0108bbff (0x2abbff)

- Ticket: T-333
- RVA: `0x2abbff` / VA: `0x108bbff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 12 instructions
- Body SHA256: `0fe611321aa60c84ca7c332b2903e64de2694b9cdef6a9b6e5af894644cdf71b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2abbff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2abbff.txt`

<!-- procedure-contracts: 0x2abbff -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x2ab723 (FUN_0108b723), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1e57ec (FUN_00fc57ba)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: call:4, mov:3, push:2, pop:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x112b9ec, 0xe539f5, 0xe52e5d, 0x108b723, 0xe539be

## Supported behavioral claims
This body a 12-instruction body over 43 retained bytes with 1 observed direct callers. Mnemonic profile: call:4, mov:3, push:2, pop:1, and:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x72e5d (FUN_00e52e5d), 0x2ab723 (FUN_0108b723), 0x739be (__EH_epilog3). Direct callers (sample): 0x1e57ec (FUN_00fc57ba). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2abbff; no runtime behavior is claimed.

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
0108bbff push 4
0108bc01 mov eax 0x112b9ec
0108bc06 call 0xe539f5
0108bc0b push 0x630
0108bc10 call 0xe52e5d
0108bc15 pop ecx
0108bc16 mov dword ptr [ebp - 0x10] eax
0108bc19 and dword ptr [ebp - 4] 0
0108bc1d mov ecx eax
0108bc1f call 0x108b723
0108bc24 call 0xe539be
0108bc29 ret
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
