# FUN_010fcc6a (0x31cc6a)

- Ticket: T-338
- RVA: `0x31cc6a` / VA: `0x10fcc6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 10 instructions
- Body SHA256: `208282ead87b48c5db94f83bcabd93deec6371987d4c8054bb05ff07627ddb96`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x31cc6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31cc6a.txt`

<!-- procedure-contracts: 0x31cc6a -->

## Observed static contract
- Direct callees observed: 0x3194ba (FUN_010f94ba)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x10f94ba

## Supported behavioral claims
This body a 10-instruction body over 25 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x3194ba (FUN_010f94ba). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31cc6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
010fcc6a push ebp
010fcc6b mov ebp esp
010fcc6d push esi
010fcc6e mov esi ecx
010fcc70 mov ecx dword ptr [ebp + 8]
010fcc73 call 0x10f94ba
010fcc78 mov dword ptr [esi + 0xf4] eax
010fcc7e pop esi
010fcc7f pop ebp
010fcc80 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
