# FUN_00e3ab1b (0x5ab1b)

- Ticket: T-333
- RVA: `0x5ab1b` / VA: `0xe3ab1b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 14 instructions
- Body SHA256: `0c9b374e1f412c044c7cc5e45243274dce1fecd3a65a9334f339230d3fca24ae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x5ab1b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5ab1b.txt`

<!-- procedure-contracts: 0x5ab1b -->

## Observed static contract
- Direct callees observed: 0xb2b8 (FID_conflict:_Tidy_deallocate), 0xb26e (FUN_00deb26e)
- Direct callers observed (1 total): 0x5ab49 (FUN_00e3ab39)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:2, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb2b8, 0xdeb26e

## Supported behavioral claims
This body a 14-instruction body over 30 retained bytes with 1 observed direct callers. Mnemonic profile: push:4, pop:4, mov:2, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xb2b8 (FID_conflict:_Tidy_deallocate), 0xb26e (FUN_00deb26e). Direct callers (sample): 0x5ab49 (FUN_00e3ab39). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5ab1b; no runtime behavior is claimed.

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
00e3ab1b push ebp
00e3ab1c mov ebp esp
00e3ab1e push esi
00e3ab1f mov esi dword ptr [ebp + 8]
00e3ab22 lea ecx [esi + 0x18]
00e3ab25 call 0xdeb2b8
00e3ab2a push 0x30
00e3ab2c push esi
00e3ab2d call 0xdeb26e
00e3ab32 pop ecx
00e3ab33 pop ecx
00e3ab34 pop esi
00e3ab35 pop ebp
00e3ab36 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
