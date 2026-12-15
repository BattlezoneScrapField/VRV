# IFace_SetInteger (0x9f95e)

- Ticket: T-335
- RVA: `0x9f95e` / VA: `0xe7f95e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 11 instructions
- Body SHA256: `2dec90d49e94a0ed2b9289f539dd6756009b4642d066e01d6881a2b1b4c63c8d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x9f95e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f95e.txt`

<!-- procedure-contracts: 0x9f95e -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x334225 (FUN_01114225)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11135b6, 0xe7f977, 0x1114225

## Supported behavioral claims
This body a 11-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x334225 (FUN_01114225). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f95e; no runtime behavior is claimed.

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
00e7f95e push ebp
00e7f95f mov ebp esp
00e7f961 mov ecx dword ptr [ebp + 8]
00e7f964 call 0x11135b6
00e7f969 test eax eax
00e7f96b je 0xe7f977
00e7f96d push dword ptr [ebp + 0xc]
00e7f970 mov ecx eax
00e7f972 call 0x1114225
00e7f977 pop ebp
00e7f978 ret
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
