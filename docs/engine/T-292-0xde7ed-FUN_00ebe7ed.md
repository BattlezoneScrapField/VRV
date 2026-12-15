# FUN_00ebe7ed (0xde7ed)

- Ticket: T-292
- RVA: `0xde7ed` / VA: `0xebe7ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 14 instructions
- Body SHA256: `322e9b96d3e22bb6d019ef545eea19ad9d830eaf5d8a811711d69df03335a6d8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xde7ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xde7ed.txt`

<!-- procedure-contracts: 0xde7ed -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, call:2, push:1, cmp:1, jne:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xff9bd7, 0xebe811, 0xdeb37d

## Supported behavioral claims
This body a 14-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, call:2, push:1, cmp:1, jne:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xde7ed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00ebe7ed push esi
00ebe7ee mov esi ecx
00ebe7f0 mov ecx dword ptr [esi + 0x34]
00ebe7f3 call 0xff9bd7
00ebe7f8 cmp dword ptr [esi + 0x1c] 4
00ebe7fc mov dword ptr [esi + 0x34] eax
00ebe7ff jne 0xebe811
00ebe801 mov ecx eax
00ebe803 call 0xdeb37d
00ebe808 mov ecx dword ptr [esi + 0x24]
00ebe80b mov dword ptr [esi + 0x50] ecx
00ebe80e mov dword ptr [esi + 0x4c] eax
00ebe811 pop esi
00ebe812 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
