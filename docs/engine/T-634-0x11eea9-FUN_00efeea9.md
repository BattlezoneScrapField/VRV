# FUN_00efeea9 (0x11eea9)

- Ticket: T-634
- RVA: `0x11eea9` / VA: `0xefeea9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 11 instructions
- Body SHA256: `857728ede501b7d642a5eb9ae53136b3fc75c9aab7a3384bfe3b26ebc344c136`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-634-0x11eea9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11eea9.txt`

<!-- procedure-contracts: 0x11eea9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x120687 (unnamed), 0x20a989 (FUN_00fea53b)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xefeec7

## Supported behavioral claims
A 11-instruction body over 31 retained bytes with 2 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, test:1, je:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x120687 (unnamed), 0x20a989 (FUN_00fea53b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11eea9; no runtime behavior is claimed.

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
00efeea9 mov ecx dword ptr [0x126d5c4]
00efeeaf push 1
00efeeb1 mov eax dword ptr [ecx]
00efeeb3 call dword ptr [eax + 0x38]
00efeeb6 mov ecx dword ptr [0x126d5b8]
00efeebc test ecx ecx
00efeebe je 0xefeec7
00efeec0 mov eax dword ptr [ecx]
00efeec2 push 1
00efeec4 call dword ptr [eax + 0x38]
00efeec7 ret
```

## Acceptance
The per-RVA result in [acceptance-t634.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t634.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-634` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
