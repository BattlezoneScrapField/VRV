# FUN_00e03dfb (0x23dfb)

- Ticket: T-337
- RVA: `0x23dfb` / VA: `0xe03dfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 13 instructions
- Body SHA256: `964a5f770d3ccfb202b3f88592a950b0c90f45933798cf72a4c7773b0293cf5f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x23dfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23dfb.txt`

<!-- procedure-contracts: 0x23dfb -->

## Observed static contract
- Direct callees observed: 0xc819 (FUN_00dec819)
- Direct callers observed (2 total): 0x1bf2a0 (FUN_00f9f1e2), 0x1c0cf0 (FUN_00fa0c81)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdec819

## Supported behavioral claims
This body a 13-instruction body over 31 retained bytes with 2 observed direct callers. Mnemonic profile: push:6, mov:2, lea:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xc819 (FUN_00dec819). Direct callers (sample): 0x1bf2a0 (FUN_00f9f1e2), 0x1c0cf0 (FUN_00fa0c81). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23dfb; no runtime behavior is claimed.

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
00e03dfb push ebp
00e03dfc mov ebp esp
00e03dfe mov eax dword ptr [ebp + 8]
00e03e01 lea ecx [ebp + 0x10]
00e03e04 push ecx
00e03e05 push 0
00e03e07 push dword ptr [ebp + 0xc]
00e03e0a push 0x800
00e03e0f push eax
00e03e10 call 0xdec819
00e03e15 add esp 0x14
00e03e18 pop ebp
00e03e19 ret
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
