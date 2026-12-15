# FUN_00deac68 (0xac68)

- Ticket: T-379
- RVA: `0xac68` / VA: `0xdeac68`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 13 instructions
- Body SHA256: `5edc17625f06177709712259ca701153ad7d9cd81a1d92802cee17a049c84713`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0xac68.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac68.txt`

<!-- procedure-contracts: 0xac68 -->

## Observed static contract
- Direct callees observed: 0xac35 (FUN_00deac35)
- Direct callers observed (38 total): 0x9f032 (FUN_00e7ef48), 0x9f293 (FUN_00e7f119), 0x11fb3a (FUN_00eff8fc), 0x11fba6 (FUN_00eff8fc), 0x17040d (FUN_00f503b0), 0x1a570e (FUN_00f85681), 0x1d2bb5 (FUN_00fb2b41), 0x1d2f3d (FUN_00fb2b41)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeac35

## Supported behavioral claims
This body a 13-instruction body over 28 retained bytes with 38 observed direct callers. Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xac35 (FUN_00deac35). Direct callers (sample): 0x9f032 (FUN_00e7ef48), 0x9f293 (FUN_00e7f119), 0x11fb3a (FUN_00eff8fc), 0x11fba6 (FUN_00eff8fc), 0x17040d (FUN_00f503b0), 0x1a570e (FUN_00f85681). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac68; no runtime behavior is claimed.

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
00deac68 push ebp
00deac69 mov ebp esp
00deac6b mov eax dword ptr [ebp + 8]
00deac6e lea ecx [ebp + 0x10]
00deac71 push ecx
00deac72 push 0
00deac74 push dword ptr [ebp + 0xc]
00deac77 push -1
00deac79 push eax
00deac7a call 0xdeac35
00deac7f add esp 0x14
00deac82 pop ebp
00deac83 ret
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
