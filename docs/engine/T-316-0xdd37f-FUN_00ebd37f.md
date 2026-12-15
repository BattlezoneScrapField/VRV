# FUN_00ebd37f (0xdd37f)

- Ticket: T-316
- RVA: `0xdd37f` / VA: `0xebd37f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 12 instructions
- Body SHA256: `f73f9ee716c09d733fecd9c85bdd2caec4b2de18701999dd791b1c6884799ae7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-316-0xdd37f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd37f.txt`

<!-- procedure-contracts: 0xdd37f -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xe4f28 (FUN_00ec4f28)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:2, call:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xec4f28

## Supported behavioral claims
This body a 12-instruction body over 29 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, call:2, pop:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xe4f28 (FUN_00ec4f28). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdd37f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00ebd37f push esi
00ebd380 mov esi ecx
00ebd382 mov ecx dword ptr [esi + 0x3c]
00ebd385 call 0xdeb37d
00ebd38a mov ecx dword ptr [esi + 0x34]
00ebd38d mov edx eax
00ebd38f push 4
00ebd391 call 0xec4f28
00ebd396 pop ecx
00ebd397 mov dword ptr [esi + 0x38] eax
00ebd39a pop esi
00ebd39b ret
```

## Acceptance
The per-RVA result in [acceptance-t316.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t316.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-316` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
