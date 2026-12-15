# FUN_00ec16db (0xe16db)

- Ticket: T-337
- RVA: `0xe16db` / VA: `0xec16db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 13 instructions
- Body SHA256: `b92ac1af52f167c0b48fb527261b689370906816817cc259576f6201c79774f6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xe16db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe16db.txt`

<!-- procedure-contracts: 0xe16db -->

## Observed static contract
- Direct callees observed: 0xa14d2 (FUN_00e814d2)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe814d2

## Supported behavioral claims
This body a 13-instruction body over 25 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa14d2 (FUN_00e814d2). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe16db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00ec16db push ebp
00ec16dc mov ebp esp
00ec16de push esi
00ec16df mov esi dword ptr [ebp + 8]
00ec16e2 push edi
00ec16e3 push esi
00ec16e4 mov edi ecx
00ec16e6 call 0xe814d2
00ec16eb mov dword ptr [edi + 0x34] esi
00ec16ee pop edi
00ec16ef pop esi
00ec16f0 pop ebp
00ec16f1 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
