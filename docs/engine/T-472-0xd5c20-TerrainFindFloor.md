# TerrainFindFloor (0xd5c20)

- Ticket: T-472
- RVA: `0xd5c20` / VA: `0xeb5c20`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 11 instructions
- Body SHA256: `cf6315d581d9aec02f249c6d042c9e454aca3981a3f1e048c5203e45bcc06081`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-472-0xd5c20.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5c20.txt`

<!-- procedure-contracts: 0xd5c20 -->

## Observed static contract
- Direct callees observed: 0xcc6b (FUN_00decc6b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, movss:3, mov:1, call:1, fld:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 4
- Image immediates referenced: 0xdecc6b

## Supported behavioral claims
A 11-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, movss:3, mov:1, call:1, fld:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xcc6b (FUN_00decc6b). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd5c20; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb5c20 push ebp
00eb5c21 mov ebp esp
00eb5c23 push ecx
00eb5c24 push ecx
00eb5c25 movss xmm1 dword ptr [ebp + 0xc]
00eb5c2a movss xmm0 dword ptr [ebp + 8]
00eb5c2f call 0xdecc6b
00eb5c34 movss dword ptr [ebp - 4] xmm0
00eb5c39 fld dword ptr [ebp - 4]
00eb5c3c leave
00eb5c3d ret
```

## Acceptance
The per-RVA result in [acceptance-t472.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t472.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-472` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
