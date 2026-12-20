# FUN_00edea00 (0xfea00)

- Ticket: T-622
- RVA: `0xfea00` / VA: `0xedea00`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 14 instructions
- Body SHA256: `def8b3381cfa6b59475cb08685d8a879e99f984d57582f2ca9b438be13d5d395`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-622-0xfea00.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfea00.txt`

<!-- procedure-contracts: 0xfea00 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xfebc7 (FUN_00edeb8c), 0xfeccf (FUN_00edec85)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:5, and:4, not:2, or:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 14-instruction body over 56 retained bytes with 2 observed direct callers. Mnemonic profile: mov:5, and:4, not:2, or:2, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfebc7 (FUN_00edeb8c), 0xfeccf (FUN_00edec85). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfea00; no runtime behavior is claimed.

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
00edea00 mov edx dword ptr [0x126b334]
00edea06 mov eax dword ptr [0x126b338]
00edea0b not edx
00edea0d and eax dword ptr [0x126b334]
00edea13 and edx dword ptr [0x126b344]
00edea19 or edx eax
00edea1b mov eax dword ptr [0x126b33c]
00edea20 not eax
00edea22 and edx eax
00edea24 mov eax dword ptr [0x126b340]
00edea29 and eax dword ptr [0x126b33c]
00edea2f or edx eax
00edea31 mov dword ptr [0x126b344] edx
00edea37 ret
```

## Acceptance
The per-RVA result in [acceptance-t622.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t622.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-622` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
