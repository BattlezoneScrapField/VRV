# FUN_00df0aca (0x10aca)

- Ticket: T-597
- RVA: `0x10aca` / VA: `0xdf0aca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 13 instructions
- Body SHA256: `58da6064b70621b2656a17b38ed67c8060575511db1be53aa348494d6db5ba2c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-597-0x10aca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10aca.txt`

<!-- procedure-contracts: 0x10aca -->

## Observed static contract
- Direct callees observed: 0xf8bd6 (FUN_00ed8bd6)
- Direct callers observed (12 total): 0xd8482 (SetVelocity), 0x12911b (FUN_00f08c44), 0x12b01d (FUN_00f0adb0), 0x12ec4c (FUN_00f0eb2a), 0x1304a5 (FUN_00f103fc), 0x13c79d (FUN_00f1c688), 0x13c99c (FUN_00f1c847), 0x14c899 (FUN_00f2c610)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:1, add:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xed8bd6

## Supported behavioral claims
A 13-instruction body over 47 retained bytes with 12 observed direct callers. Mnemonic profile: mov:8, push:1, add:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xf8bd6 (FUN_00ed8bd6). Direct callers (sample): 0xd8482 (SetVelocity), 0x12911b (FUN_00f08c44), 0x12b01d (FUN_00f0adb0), 0x12ec4c (FUN_00f0eb2a), 0x1304a5 (FUN_00f103fc), 0x13c79d (FUN_00f1c688). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10aca; no runtime behavior is claimed.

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
00df0aca push ebp
00df0acb mov ebp esp
00df0acd mov edx dword ptr [ebp + 8]
00df0ad0 mov eax dword ptr [edx]
00df0ad2 mov dword ptr [ecx + 0x320] eax
00df0ad8 mov eax dword ptr [edx + 4]
00df0adb mov dword ptr [ecx + 0x324] eax
00df0ae1 mov eax dword ptr [edx + 8]
00df0ae4 mov dword ptr [ecx + 0x328] eax
00df0aea add ecx 0x310
00df0af0 call 0xed8bd6
00df0af5 pop ebp
00df0af6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t597.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t597.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-597` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
