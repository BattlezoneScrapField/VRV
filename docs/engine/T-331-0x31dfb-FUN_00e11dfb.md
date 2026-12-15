# FUN_00e11dfb (0x31dfb)

- Ticket: T-331
- RVA: `0x31dfb` / VA: `0xe11dfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 11 instructions
- Body SHA256: `4dbb31d260e1a24f89d1ff7437436877be4982dc8560c1c857263f56ec346a25`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x31dfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31dfb.txt`

<!-- procedure-contracts: 0x31dfb -->

## Observed static contract
- Direct callees observed: 0x31e23 (FUN_00e11e23)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:3, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe11e23, 0x11bb928

## Supported behavioral claims
This body a 11-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:3, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x31e23 (FUN_00e11e23). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31dfb; no runtime behavior is claimed.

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
00e11dfb push ebp
00e11dfc mov ebp esp
00e11dfe push esi
00e11dff push dword ptr [ebp + 8]
00e11e02 mov esi ecx
00e11e04 call 0xe11e23
00e11e09 mov dword ptr [esi] 0x11bb928
00e11e0f mov eax esi
00e11e11 pop esi
00e11e12 pop ebp
00e11e13 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
