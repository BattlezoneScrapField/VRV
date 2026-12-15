# FUN_00decbb0 (0xcbb0)

- Ticket: T-569
- RVA: `0xcbb0` / VA: `0xdecbb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 10 instructions
- Body SHA256: `5643176fe2116181f923ed9da158475a656fccb8f77b25be016bbb70e1d25716`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-569-0xcbb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbb0.txt`

<!-- procedure-contracts: 0xcbb0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xa8218 (FUN_00e88170), 0xa832f (FUN_00e882da)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, sub:1, cmp:1, jae:1, push:1, call:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdecbcd, 0x1185d8c, 0x1133360

## Supported behavioral claims
A 10-instruction body over 40 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, sub:1, cmp:1, jae:1, push:1, call:1, lea:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xa8218 (FUN_00e88170), 0xa832f (FUN_00e882da). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00decbb0 mov ecx dword ptr [0x1497cc4]
00decbb6 mov eax 0x15555554
00decbbb sub eax ecx
00decbbd cmp eax 1
00decbc0 jae 0xdecbcd
00decbc2 push 0x1185d8c
00decbc7 call dword ptr [0x1133360]
00decbcd lea eax [ecx + 1]
00decbd0 mov dword ptr [0x1497cc4] eax
00decbd5 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t569.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t569.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-569` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
