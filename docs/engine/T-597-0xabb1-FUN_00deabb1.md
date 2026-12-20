# FUN_00deabb1 (0xabb1)

- Ticket: T-597
- RVA: `0xabb1` / VA: `0xdeabb1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 9 instructions
- Body SHA256: `ccac3212d85599c7092c790dc12a0772b4543d6b1b99e005c10cb8a91219ae86`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-597-0xabb1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xabb1.txt`

<!-- procedure-contracts: 0xabb1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (917 total): 0xabca (FUN_00deabca), 0xbfdb (FUN_00debfdb), 0xe427 (unnamed), 0xe436 (FUN_00dee430), 0x12593 (FUN_00df2533), 0x429b0 (FUN_00e228b2), 0x4398e (FUN_00e2389f), 0x43d85 (FUN_00e23a02)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, test:1, je:1, call:1, lea:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeabc2

## Supported behavioral claims
A 9-instruction body over 25 retained bytes with 917 observed direct callers. Mnemonic profile: mov:2, push:1, test:1, je:1, call:1, lea:1, pop:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xabca (FUN_00deabca), 0xbfdb (FUN_00debfdb), 0xe427 (unnamed), 0xe436 (FUN_00dee430), 0x12593 (FUN_00df2533), 0x429b0 (FUN_00e228b2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xabb1; no runtime behavior is claimed.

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
00deabb1 push esi
00deabb2 mov esi ecx
00deabb4 test byte ptr [esi + 0xfc] 4
00deabbb je 0xdeabc2
00deabbd mov eax dword ptr [esi]
00deabbf call dword ptr [eax + 4]
00deabc2 lea eax [esi + 0x1d0]
00deabc8 pop esi
00deabc9 ret
```

## Acceptance
The per-RVA result in [acceptance-t597.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t597.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-597` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
