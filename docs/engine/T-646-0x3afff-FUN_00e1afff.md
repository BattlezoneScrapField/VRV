# FUN_00e1afff (0x3afff)

- Ticket: T-646
- RVA: `0x3afff` / VA: `0xe1afff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 13 instructions
- Body SHA256: `266f66c7ff73947a736f2d75fe22d77f0bbd8cc28d07cf981d1c4c32602e485c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-646-0x3afff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3afff.txt`

<!-- procedure-contracts: 0x3afff -->

## Observed static contract
- Direct callees observed: 0xcb8c (FUN_00decb8c)
- Direct callers observed (1 total): 0x3ad2d (FUN_00e1ad15)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:3, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xdecb8c

## Supported behavioral claims
A 13-instruction body over 38 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:3, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xcb8c (FUN_00decb8c). Direct callers (sample): 0x3ad2d (FUN_00e1ad15). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3afff; no runtime behavior is claimed.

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
00e1afff push ebp
00e1b000 mov ebp esp
00e1b002 push dword ptr [ebp + 0xc]
00e1b005 push dword ptr [ebp + 8]
00e1b008 call 0xdecb8c
00e1b00d mov ecx dword ptr [ebp + 0x10]
00e1b010 mov cx word ptr [ecx]
00e1b013 mov word ptr [eax + 8] cx
00e1b017 mov ecx dword ptr [ebp + 0x14]
00e1b01a mov cx word ptr [ecx]
00e1b01d mov word ptr [eax + 0xa] cx
00e1b021 pop ebp
00e1b022 ret 0x10
```

## Acceptance
The per-RVA result in [acceptance-t646.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t646.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-646` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
