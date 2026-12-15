# FUN_00debfdb (0xbfdb)

- Ticket: T-335
- RVA: `0xbfdb` / VA: `0xdebfdb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 7 instructions
- Body SHA256: `bc2bb23c49c7a86d1c7665b1b4689a7006360833e7acecb3125890e8f6c96baf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xbfdb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfdb.txt`

<!-- procedure-contracts: 0xbfdb -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1)
- Direct callers observed (26 total): 0xa262c (FUN_00e825f6), 0xc83c5 (FUN_00ea838d), 0xe7c98 (FUN_00ec7c2b), 0x24b13d (FUN_0102b0e8), 0x24b6ac (FUN_0102b664), 0x24b9ad (FUN_0102b970), 0x24bd06 (FUN_0102bcb9), 0x24be77 (FUN_0102bcb9)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: movss:4, call:1, mov:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 0
- Image immediates referenced: 0xdeabb1

## Supported behavioral claims
This body a 7-instruction body over 37 retained bytes with 26 observed direct callers. Mnemonic profile: movss:4, call:1, mov:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xa262c (FUN_00e825f6), 0xc83c5 (FUN_00ea838d), 0xe7c98 (FUN_00ec7c2b), 0x24b13d (FUN_0102b0e8), 0x24b6ac (FUN_0102b664), 0x24b9ad (FUN_0102b970). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xbfdb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00debfdb call 0xdeabb1
00debfe0 movss xmm0 dword ptr [eax + 0x30]
00debfe5 movss xmm1 dword ptr [eax + 0x38]
00debfea mov eax 0x1496dfc
00debfef movss dword ptr [0x1496dfc] xmm0
00debff7 movss dword ptr [0x1496e00] xmm1
00debfff ret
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
