# portable_sin (0xd4dce)

- Ticket: T-604
- RVA: `0xd4dce` / VA: `0xeb4dce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 9 instructions
- Body SHA256: `fff16e11c940e4aae14128ff6aff9a209d2d9240c5710771eb55dedf806abb68`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4dce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4dce.txt`

<!-- procedure-contracts: 0xd4dce -->

## Observed static contract
- Direct callees observed: 0x33727f (FUN_0111727f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, movss:2, mov:1, call:1, fld:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0x111727f

## Supported behavioral claims
A 9-instruction body over 24 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, movss:2, mov:1, call:1, fld:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x33727f (FUN_0111727f). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd4dce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00eb4dce push ebp
00eb4dcf mov ebp esp
00eb4dd1 push ecx
00eb4dd2 movss xmm0 dword ptr [ebp + 8]
00eb4dd7 call 0x111727f
00eb4ddc movss dword ptr [ebp - 4] xmm0
00eb4de1 fld dword ptr [ebp - 4]
00eb4de4 leave
00eb4de5 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
