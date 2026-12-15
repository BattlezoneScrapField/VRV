# `scalar_deleting_destructor' (0x31ea5)

- Ticket: T-330
- RVA: `0x31ea5` / VA: `0xe11ea5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `a966f1654011770396e3ae494f93a97e2c67d71c2ab64a40fd66ba1003e8e877`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x31ea5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31ea5.txt`

<!-- procedure-contracts: 0x31ea5 -->

## Observed static contract
- Direct callees observed: 0x2087d4 (FUN_00fe87d4), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfe87d4, 0xe11ec3, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2087d4 (FUN_00fe87d4), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31ea5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e11ea5 push ebp
00e11ea6 mov ebp esp
00e11ea8 push esi
00e11ea9 mov esi ecx
00e11eab call 0xfe87d4
00e11eb0 test byte ptr [ebp + 8] 1
00e11eb4 je 0xe11ec3
00e11eb6 push 0x80
00e11ebb push esi
00e11ebc call 0xe52e8d
00e11ec1 pop ecx
00e11ec2 pop ecx
00e11ec3 mov eax esi
00e11ec5 pop esi
00e11ec6 pop ebp
00e11ec7 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
