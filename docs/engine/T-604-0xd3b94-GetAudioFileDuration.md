# GetAudioFileDuration (0xd3b94)

- Ticket: T-604
- RVA: `0xd3b94` / VA: `0xeb3b94`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 9 instructions
- Body SHA256: `d5491b5c7d6c575cd3a50c62a673b045df36a54d20633356197a3fe63df24711`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3b94.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3b94.txt`

<!-- procedure-contracts: 0xd3b94 -->

## Observed static contract
- Direct callees observed: 0xf3984 (FUN_00ed3984)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, mov:2, call:1, movss:1, fld:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0xed3984

## Supported behavioral claims
A 9-instruction body over 22 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, mov:2, call:1, movss:1, fld:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xf3984 (FUN_00ed3984). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd3b94; no runtime behavior is claimed.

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
00eb3b94 push ebp
00eb3b95 mov ebp esp
00eb3b97 push ecx
00eb3b98 mov ecx dword ptr [ebp + 8]
00eb3b9b call 0xed3984
00eb3ba0 movss dword ptr [ebp - 4] xmm0
00eb3ba5 fld dword ptr [ebp - 4]
00eb3ba8 leave
00eb3ba9 ret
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
