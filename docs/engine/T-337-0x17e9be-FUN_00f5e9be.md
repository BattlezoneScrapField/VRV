# FUN_00f5e9be (0x17e9be)

- Ticket: T-337
- RVA: `0x17e9be` / VA: `0xf5e9be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 12 instructions
- Body SHA256: `ab51d51d4ee5ee6a2995ea03aa9e23c535fcfa901abe460c30aceecc5fa72b2b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x17e9be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17e9be.txt`

<!-- procedure-contracts: 0x17e9be -->

## Observed static contract
- Direct callees observed: 0xa19e9 (FUN_00e819e9)
- Direct callers observed (4 total): 0xdb36e (FUN_00ebb0b4), 0x17dfaf (FUN_00f5df14), 0x17e4a5 (FUN_00f5df14), 0x17e6a6 (FUN_00f5e66e)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:3, pop:3, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe819e9

## Supported behavioral claims
This body a 12-instruction body over 41 retained bytes with 4 observed direct callers. Mnemonic profile: mov:4, push:3, pop:3, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xa19e9 (FUN_00e819e9). Direct callers (sample): 0xdb36e (FUN_00ebb0b4), 0x17dfaf (FUN_00f5df14), 0x17e4a5 (FUN_00f5df14), 0x17e6a6 (FUN_00f5e66e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17e9be; no runtime behavior is claimed.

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
00f5e9be push ebp
00f5e9bf mov ebp esp
00f5e9c1 mov edx dword ptr [ecx + 0x478]
00f5e9c7 mov ecx dword ptr [ebp + 8]
00f5e9ca push dword ptr [edx + 0x45bc]
00f5e9d0 push dword ptr [edx + 0x45b8]
00f5e9d6 mov edx dword ptr [edx + 0x45b4]
00f5e9dc call 0xe819e9
00f5e9e1 pop ecx
00f5e9e2 pop ecx
00f5e9e3 pop ebp
00f5e9e4 ret 4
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
