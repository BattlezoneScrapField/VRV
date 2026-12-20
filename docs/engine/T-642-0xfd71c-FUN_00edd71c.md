# FUN_00edd71c (0xfd71c)

- Ticket: T-642
- RVA: `0xfd71c` / VA: `0xedd71c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 12 instructions
- Body SHA256: `0a5dc69364dabef376692f03d2dc7db7901396d9b37ec7f1f33f7a7a218ebdb5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-642-0xfd71c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd71c.txt`

<!-- procedure-contracts: 0xfd71c -->

## Observed static contract
- Direct callees observed: 0x9eda9 (FUN_00e7eda9)
- Direct callers observed (1 total): 0xfc19a (FUN_00edc0d4)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: mov:6, call:3, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1133c94, 0x1133c34, 0xedd46c, 0x1133c30, 0xe7eda9

## Supported behavioral claims
A 12-instruction body over 49 retained bytes with 1 observed direct caller. Mnemonic profile: mov:6, call:3, push:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x9eda9 (FUN_00e7eda9). Direct callers (sample): 0xfc19a (FUN_00edc0d4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd71c; no runtime behavior is claimed.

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
00edd71c push 1
00edd71e call dword ptr [0x1133c94]
00edd724 mov eax dword ptr [0x1133c34]
00edd729 mov dword ptr [esp] 0xedd46c
00edd730 mov eax dword ptr [eax]
00edd732 mov dword ptr [0x65ff444] eax
00edd737 call dword ptr [0x1133c30]
00edd73d pop ecx
00edd73e call 0xe7eda9
00edd743 mov ecx dword ptr [0x65ff444]
00edd749 mov dword ptr [ecx + 0x2c] eax
00edd74c ret
```

## Acceptance
The per-RVA result in [acceptance-t642.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t642.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-642` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
