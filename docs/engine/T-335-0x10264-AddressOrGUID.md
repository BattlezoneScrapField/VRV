# AddressOrGUID (0x10264)

- Ticket: T-335
- RVA: `0x10264` / VA: `0xdf0264`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 8 instructions
- Body SHA256: `6eb46bacb1e177c8420ed5219d4983bce6cb9d99fb74fecc7dadf3c46ee2a463`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x10264.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10264.txt`

<!-- procedure-contracts: 0x10264 -->

## Observed static contract
- Direct callees observed: 0x292597 (FUN_01072597), 0x292501 (FUN_01072501)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:2, call:2, push:1, lea:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1072597, 0x1072501

## Supported behavioral claims
This body a 8-instruction body over 20 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, call:2, push:1, lea:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x292597 (FUN_01072597), 0x292501 (FUN_01072501). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10264; no runtime behavior is claimed.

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
00df0264 push esi
00df0265 mov esi ecx
00df0267 call 0x1072597
00df026c lea ecx [esi + 0x10]
00df026f call 0x1072501
00df0274 mov eax esi
00df0276 pop esi
00df0277 ret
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
