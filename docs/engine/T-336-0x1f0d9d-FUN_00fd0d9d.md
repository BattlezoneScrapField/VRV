# FUN_00fd0d9d (0x1f0d9d)

- Ticket: T-336
- RVA: `0x1f0d9d` / VA: `0xfd0d9d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 11 instructions
- Body SHA256: `09e98d2f9d90d7f09056d9654c015bed77ab239c502d93f916aec3e3cde48965`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1f0d9d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f0d9d.txt`

<!-- procedure-contracts: 0x1f0d9d -->

## Observed static contract
- Direct callees observed: 0xae50 (FUN_00deae50)
- Direct callers observed (6 total): 0xd4c1b (MakeInert), 0x12c67d (FUN_00f0c5e4), 0x14f605 (FUN_00f2f53f), 0x1effda (FUN_00fcffd1), 0x23ff31 (FUN_0101fe98), 0x2456f2 (FUN_01025656)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:2, mov:2, cmp:1, jne:1, lea:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfd0dc2, 0xdeae50

## Supported behavioral claims
This body a 11-instruction body over 39 retained bytes with 6 observed direct callers. Mnemonic profile: push:2, mov:2, cmp:1, jne:1, lea:1, call:1, and:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xae50 (FUN_00deae50). Direct callers (sample): 0xd4c1b (MakeInert), 0x12c67d (FUN_00f0c5e4), 0x14f605 (FUN_00f2f53f), 0x1effda (FUN_00fcffd1), 0x23ff31 (FUN_0101fe98), 0x2456f2 (FUN_01025656). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f0d9d; no runtime behavior is claimed.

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
00fd0d9d push esi
00fd0d9e mov esi ecx
00fd0da0 cmp dword ptr [esi + 0x3f0] 1
00fd0da7 jne 0xfd0dc2
00fd0da9 mov ecx dword ptr [0x12a239c]
00fd0daf lea eax [esi + 0x3e0]
00fd0db5 push eax
00fd0db6 call 0xdeae50
00fd0dbb and dword ptr [esi + 0x3f0] 0
00fd0dc2 pop esi
00fd0dc3 ret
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
