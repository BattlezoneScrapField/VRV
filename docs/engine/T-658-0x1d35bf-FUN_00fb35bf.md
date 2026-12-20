# FUN_00fb35bf (0x1d35bf)

- Ticket: T-658
- RVA: `0x1d35bf` / VA: `0xfb35bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 23 bytes, decoded 23 bytes, 11 instructions
- Body SHA256: `0eb4780b3a8dfdfb0b5353967746c07f777d8f051e3375101e8cf9c37b05b578`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-658-0x1d35bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d35bf.txt`

<!-- procedure-contracts: 0x1d35bf -->

## Observed static contract
- Direct callees observed: 0x1db25d (FUN_00fbb25d)
- Direct callers observed (1 total): 0x1aaee0 (FUN_00f8aecc)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfbb25d

## Supported behavioral claims
A 11-instruction body over 23 retained bytes with 1 observed direct caller. Mnemonic profile: push:5, mov:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1db25d (FUN_00fbb25d). Direct callers (sample): 0x1aaee0 (FUN_00f8aecc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d35bf; no runtime behavior is claimed.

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
00fb35bf push ebp
00fb35c0 mov ebp esp
00fb35c2 push ecx
00fb35c3 push dword ptr [ebp + 8]
00fb35c6 push edx
00fb35c7 push ecx
00fb35c8 mov ecx dword ptr [0x12a1a50]
00fb35ce call 0xfbb25d
00fb35d3 pop ecx
00fb35d4 pop ebp
00fb35d5 ret
```

## Acceptance
The per-RVA result in [acceptance-t658.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t658.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-658` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
