# IFace_CreateCommand (0x9f9fc)

- Ticket: T-602
- RVA: `0x9f9fc` / VA: `0xe7f9fc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 15 instructions
- Body SHA256: `fc1225629398518f54049d73681b29f68c6d31b74e4c74bb8753528febbbc6cc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0x9f9fc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f9fc.txt`

<!-- procedure-contracts: 0x9f9fc -->

## Observed static contract
- Direct callees observed: 0x333594 (FUN_01113594), 0x3335b6 (FUN_011135b6)
- Direct callers observed (19 total): 0xafa04 (FUN_00e8f9dc), 0xafa10 (FUN_00e8f9dc), 0xafa1c (FUN_00e8f9dc), 0xafa28 (FUN_00e8f9dc), 0xafa34 (FUN_00e8f9dc), 0xafa40 (FUN_00e8f9dc), 0xafa4c (FUN_00e8f9dc), 0xafa58 (FUN_00e8f9dc)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1113594, 0x11135b6, 0xe7fbd8

## Supported behavioral claims
A 15-instruction body over 37 retained bytes with 19 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x333594 (FUN_01113594), 0x3335b6 (FUN_011135b6). Direct callers (sample): 0xafa04 (FUN_00e8f9dc), 0xafa10 (FUN_00e8f9dc), 0xafa1c (FUN_00e8f9dc), 0xafa28 (FUN_00e8f9dc), 0xafa34 (FUN_00e8f9dc), 0xafa40 (FUN_00e8f9dc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9f9fc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00e7f9fc push ebp
00e7f9fd mov ebp esp
00e7f9ff push ecx
00e7fa00 push 0
00e7fa02 push dword ptr [ebp + 8]
00e7fa05 call 0x1113594
00e7fa0a pop ecx
00e7fa0b pop ecx
00e7fa0c mov ecx dword ptr [ebp + 8]
00e7fa0f call 0x11135b6
00e7fa14 mov eax dword ptr [eax + 0x40]
00e7fa17 mov dword ptr [eax + 0x28] 0xe7fbd8
00e7fa1e pop ecx
00e7fa1f pop ebp
00e7fa20 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
