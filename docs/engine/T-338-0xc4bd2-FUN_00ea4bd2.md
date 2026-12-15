# FUN_00ea4bd2 (0xc4bd2)

- Ticket: T-338
- RVA: `0xc4bd2` / VA: `0xea4bd2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 6 instructions
- Body SHA256: `ec79886b5fb64033d7c679f656ce47ff23577386795637b533dc6de53c3b1d4d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xc4bd2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc4bd2.txt`

<!-- procedure-contracts: 0xc4bd2 -->

## Observed static contract
- Direct callees observed: 0xe0c2a (FUN_00ec0c2a)
- Direct callers observed (2 total): 0xc47db (FUN_00ea47db), 0xc4824 (FUN_00ea4824)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, call:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec0c2a, 0x118a320

## Supported behavioral claims
This body a 6-instruction body over 25 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, call:1, and:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe0c2a (FUN_00ec0c2a). Direct callers (sample): 0xc47db (FUN_00ea47db), 0xc4824 (FUN_00ea4824). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc4bd2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00ea4bd2 call 0xec0c2a
00ea4bd7 and dword ptr [ecx + 0x30] 0
00ea4bdb mov eax ecx
00ea4bdd mov dword ptr [ecx] 0x118a320
00ea4be3 mov dword ptr [ecx + 0x60] 0x471c4000
00ea4bea ret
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
