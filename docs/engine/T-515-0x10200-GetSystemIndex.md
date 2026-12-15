# GetSystemIndex (0x10200)

- Ticket: T-515
- RVA: `0x10200` / VA: `0xdf0200`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 8 instructions
- Body SHA256: `5afeadf6dfdca85e3f797a19ad1bb794c02701a107a7f1de25425a4bcf0f2e9d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-515-0x10200.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10200.txt`

<!-- procedure-contracts: 0x10200 -->

## Observed static contract
- Direct callees observed: 0x29251b (FUN_0107251b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, ret:2, push:1, call:1, test:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1246a50, 0x107251b, 0xdf0213

## Supported behavioral claims
A 8-instruction body over 24 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, ret:2, push:1, call:1, test:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x29251b (FUN_0107251b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10200; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00df0200 push 0x1246a50
00df0205 call 0x107251b
00df020a test al al
00df020c je 0xdf0213
00df020e mov ax word ptr [ecx + 8]
00df0212 ret
00df0213 mov ax word ptr [ecx + 0x22]
00df0217 ret
```

## Acceptance
The per-RVA result in [acceptance-t515.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t515.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-515` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
