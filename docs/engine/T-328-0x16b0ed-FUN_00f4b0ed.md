# FUN_00f4b0ed (0x16b0ed)

- Ticket: T-328
- RVA: `0x16b0ed` / VA: `0xf4b0ed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 11 instructions
- Body SHA256: `1c0c37a3110bbbf61e190975887d558b5e2e1ca8c273384a77cc39378af142f7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x16b0ed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16b0ed.txt`

<!-- procedure-contracts: 0x16b0ed -->

## Observed static contract
- Direct callees observed: 0x16cb1a (FUN_00f4cb1a)
- Direct callers observed (3 total): 0x16c558 (FUN_00f4c52b), 0x1917bd (FUN_00f7142c), 0x19199d (FUN_00f717da)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, movss:4, call:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 2
- Image immediates referenced: 0xf4cb1a

## Supported behavioral claims
This body a 11-instruction body over 53 retained bytes with 3 observed direct callers. Mnemonic profile: push:5, movss:4, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x16cb1a (FUN_00f4cb1a). Direct callers (sample): 0x16c558 (FUN_00f4c52b), 0x1917bd (FUN_00f7142c), 0x19199d (FUN_00f717da). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x16b0ed; no runtime behavior is claimed.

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
00f4b0ed movss xmm0 dword ptr [ecx + 0x27c]
00f4b0f5 push ecx
00f4b0f6 push ecx
00f4b0f7 movss dword ptr [esp + 4] xmm0
00f4b0fd movss xmm0 dword ptr [ecx + 0x278]
00f4b105 movss dword ptr [esp] xmm0
00f4b10a push dword ptr [ecx + 0x258]
00f4b110 push dword ptr [ecx + 0x860]
00f4b116 push dword ptr [ecx + 0x85c]
00f4b11c call 0xf4cb1a
00f4b121 ret
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
