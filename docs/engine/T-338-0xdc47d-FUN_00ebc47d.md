# FUN_00ebc47d (0xdc47d)

- Ticket: T-338
- RVA: `0xdc47d` / VA: `0xebc47d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `99d0aea1a5a3331c9bde68d236eb57a878d4481ea11a07b6a2fc349a5c77f3b6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdc47d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdc47d.txt`

<!-- procedure-contracts: 0xdc47d -->

## Observed static contract
- Direct callees observed: 0xe0c2a (FUN_00ec0c2a)
- Direct callers observed (1 total): 0xdc4ba (FUN_00ebc491)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec0c2a, 0x118dd00

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe0c2a (FUN_00ec0c2a). Direct callers (sample): 0xdc4ba (FUN_00ebc491). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdc47d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 4 instructions)
```asm
00ebc47d call 0xec0c2a
00ebc482 mov dword ptr [ecx] 0x118dd00
00ebc488 mov eax ecx
00ebc48a ret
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
