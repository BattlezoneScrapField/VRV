# FUN_00ea9fd1 (0xc9fd1)

- Ticket: T-333
- RVA: `0xc9fd1` / VA: `0xea9fd1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 12 instructions
- Body SHA256: `7c5c54e0d5874f85a9512cfa82b74f2a5742f657b3374083502b8c4b3ee7342a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xc9fd1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc9fd1.txt`

<!-- procedure-contracts: 0xc9fd1 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xe4f28 (FUN_00ec4f28)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:2, call:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xec4f28

## Supported behavioral claims
This body a 12-instruction body over 29 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, call:2, pop:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xe4f28 (FUN_00ec4f28). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc9fd1; no runtime behavior is claimed.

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
00ea9fd1 push esi
00ea9fd2 mov esi ecx
00ea9fd4 mov ecx dword ptr [esi + 0x3c]
00ea9fd7 call 0xdeb37d
00ea9fdc mov ecx dword ptr [esi + 0x34]
00ea9fdf mov edx eax
00ea9fe1 push 4
00ea9fe3 call 0xec4f28
00ea9fe8 pop ecx
00ea9fe9 mov dword ptr [esi + 0x38] eax
00ea9fec pop esi
00ea9fed ret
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
