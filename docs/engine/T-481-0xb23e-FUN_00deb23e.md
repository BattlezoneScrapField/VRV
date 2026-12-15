# FUN_00deb23e (0xb23e)

- Ticket: T-481
- RVA: `0xb23e` / VA: `0xdeb23e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 11 bytes, decoded 11 bytes, 5 instructions
- Body SHA256: `5425994efae57f1c3a48925ad789ecf49c91b0e6d29d09443e4fd90a753318ad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-481-0xb23e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb23e.txt`

<!-- procedure-contracts: 0xb23e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (48 total): 0x725b5 (FUN_00e5251b), 0x725bd (FUN_00e5251b), 0x725c5 (FUN_00e5251b), 0x72800 (FUN_00e52744), 0x7282c (FUN_00e52744), 0x72834 (FUN_00e52744), 0x9c419 (FUN_00e7c3db), 0x9c467 (FUN_00e7c42b)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, cmp:1, jb:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb246

## Supported behavioral claims
A 5-instruction body over 11 retained bytes with 48 observed direct callers. Mnemonic profile: mov:2, cmp:1, jb:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x725b5 (FUN_00e5251b), 0x725bd (FUN_00e5251b), 0x725c5 (FUN_00e5251b), 0x72800 (FUN_00e52744), 0x7282c (FUN_00e52744), 0x72834 (FUN_00e52744). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb23e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00deb23e cmp dword ptr [ecx + 0x14] 0x10
00deb242 jb 0xdeb246
00deb244 mov ecx dword ptr [ecx]
00deb246 mov eax ecx
00deb248 ret
```

## Acceptance
The per-RVA result in [acceptance-t481.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t481.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-481` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
