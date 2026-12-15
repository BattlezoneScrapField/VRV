# FUN_00ec07dc (0xe07dc)

- Ticket: T-308
- RVA: `0xe07dc` / VA: `0xec07dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 14 instructions
- Body SHA256: `3ef6a7f7659db147290dbf3237dffb398eb8ff532770aad3264f6550969cd336`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xe07dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe07dc.txt`

<!-- procedure-contracts: 0xe07dc -->

## Observed static contract
- Direct callees observed: 0xe0c2a (FUN_00ec0c2a)
- Direct callers observed (2 total): 0xdfd5e (FUN_00ebfd5e), 0xdfdac (FUN_00ebfdac)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, call:1, xor:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec0c2a, 0x118ea64

## Supported behavioral claims
This body a 14-instruction body over 43 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, call:1, xor:1, and:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe0c2a (FUN_00ec0c2a). Direct callers (sample): 0xdfd5e (FUN_00ebfd5e), 0xdfdac (FUN_00ebfdac). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe07dc; no runtime behavior is claimed.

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
00ec07dc call 0xec0c2a
00ec07e1 xor eax eax
00ec07e3 mov dword ptr [ecx] 0x118ea64
00ec07e9 and dword ptr [ecx + 0x74] eax
00ec07ec mov dword ptr [ecx + 0x60] eax
00ec07ef mov dword ptr [ecx + 0x64] eax
00ec07f2 mov dword ptr [ecx + 0x68] eax
00ec07f5 mov dword ptr [ecx + 0x6c] eax
00ec07f8 mov byte ptr [ecx + 0x70] al
00ec07fb mov dword ptr [ecx + 0x78] eax
00ec07fe mov dword ptr [ecx + 0x7c] eax
00ec0801 mov dword ptr [ecx + 0x30] eax
00ec0804 mov eax ecx
00ec0806 ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
