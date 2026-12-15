# FUN_00def1d8 (0xf1d8)

- Ticket: T-544
- RVA: `0xf1d8` / VA: `0xdef1d8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 11 instructions
- Body SHA256: `205a193d10cb36b90bc00c524be9e2eab561f2abcf2fcde408cdec0a7dcfa9a5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-544-0xf1d8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf1d8.txt`

<!-- procedure-contracts: 0xf1d8 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0xc0d46 (FUN_00ea0d17), 0xe7d87 (FUN_00ec7cbc), 0xe7db7 (FUN_00ec7cbc), 0xe837b (FUN_00ec7cbc), 0xe9655 (FUN_00ec9344)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:6, test:1, je:1, dec:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdef1e3

## Supported behavioral claims
A 11-instruction body over 24 retained bytes with 5 observed direct callers. Mnemonic profile: mov:6, test:1, je:1, dec:1, and:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xc0d46 (FUN_00ea0d17), 0xe7d87 (FUN_00ec7cbc), 0xe7db7 (FUN_00ec7cbc), 0xe837b (FUN_00ec7cbc), 0xe9655 (FUN_00ec9344). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf1d8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00def1d8 mov eax dword ptr [ecx]
00def1da mov edx dword ptr [ecx + 0xc]
00def1dd test eax eax
00def1df je 0xdef1e3
00def1e1 mov eax dword ptr [eax]
00def1e3 mov ecx dword ptr [eax + 8]
00def1e6 mov eax dword ptr [eax + 4]
00def1e9 dec ecx
00def1ea and ecx edx
00def1ec mov eax dword ptr [eax + ecx*4]
00def1ef ret
```

## Acceptance
The per-RVA result in [acceptance-t544.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t544.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-544` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
