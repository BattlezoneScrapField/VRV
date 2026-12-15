# FUN_00ea0dd3 (0xc0dd3)

- Ticket: T-336
- RVA: `0xc0dd3` / VA: `0xea0dd3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 13 instructions
- Body SHA256: `c15a26956c2e3c00c29bd250a4c772715b0402681f98e2717c34f29b461f0f30`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc0dd3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc0dd3.txt`

<!-- procedure-contracts: 0xc0dd3 -->

## Observed static contract
- Direct callees observed: 0x219bd7 (FUN_00ff9bd7), 0xe791d (FUN_00ec791d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:3, call:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xff9bd7, 0xec791d

## Supported behavioral claims
This body a 13-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:3, call:2, pop:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x219bd7 (FUN_00ff9bd7), 0xe791d (FUN_00ec791d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc0dd3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00ea0dd3 push ebp
00ea0dd4 mov ebp esp
00ea0dd6 push esi
00ea0dd7 mov esi ecx
00ea0dd9 mov ecx dword ptr [esi + 0x158]
00ea0ddf call 0xff9bd7
00ea0de4 push dword ptr [ebp + 8]
00ea0de7 mov ecx esi
00ea0de9 mov dword ptr [esi + 0x158] eax
00ea0def call 0xec791d
00ea0df4 pop esi
00ea0df5 pop ebp
00ea0df6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
