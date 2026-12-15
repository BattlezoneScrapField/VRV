# FUN_00f2bff6 (0x14bff6)

- Ticket: T-332
- RVA: `0x14bff6` / VA: `0xf2bff6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 12 instructions
- Body SHA256: `30845b03287b8dbcfe48072e6bfba7128aec483a1d57543637c76664f131f1c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x14bff6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14bff6.txt`

<!-- procedure-contracts: 0x14bff6 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (1 total): 0x14cf14 (FUN_00f2cf08)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, call:2, push:1, test:1, je:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf36c88, 0xf2c012

## Supported behavioral claims
This body a 12-instruction body over 37 retained bytes with 1 observed direct callers. Mnemonic profile: mov:4, call:2, push:1, test:1, je:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): 0x14cf14 (FUN_00f2cf08). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14bff6; no runtime behavior is claimed.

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
00f2bff6 push esi
00f2bff7 mov esi ecx
00f2bff9 mov ecx dword ptr [esi + 0x8dc]
00f2bfff call 0xf36c88
00f2c004 test eax eax
00f2c006 je 0xf2c012
00f2c008 mov edx dword ptr [eax]
00f2c00a mov ecx eax
00f2c00c call dword ptr [edx + 0x8c]
00f2c012 and dword ptr [esi + 0x8dc] 0
00f2c019 pop esi
00f2c01a ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
