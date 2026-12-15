# FUN_00f72dbd (0x192dbd)

- Ticket: T-285
- RVA: `0x192dbd` / VA: `0xf72dbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 25 instructions
- Body SHA256: `57873e441c35b60311360e43eb493bced9fb09ffcce227e4c1d5277b0b0a8538`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-285-0x192dbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x192dbd.txt`

<!-- procedure-contracts: 0x192dbd -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x21becd (FUN_00ffb9ad), 0x21bfef (FUN_00ffb9ad)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:4, xor:3, add:2, call:2, sub:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0x1133614, 0xe52e4c

## Supported behavioral claims
This body a 25-instruction body over 75 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, push:4, xor:3, add:2, call:2, sub:1, lea:1, leave:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x21becd (FUN_00ffb9ad), 0x21bfef (FUN_00ffb9ad). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x192dbd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00f72dbd push ebp
00f72dbe mov ebp esp
00f72dc0 sub esp 0xc
00f72dc3 mov eax dword ptr [0x123c034]
00f72dc8 xor eax ebp
00f72dca mov dword ptr [ebp - 4] eax
00f72dcd mov ecx dword ptr [0x12a2ec0]
00f72dd3 xor eax eax
00f72dd5 add ecx 0x4b8
00f72ddb mov dword ptr [ebp - 0xc] eax
00f72dde mov word ptr [ebp - 8] ax
00f72de2 push 6
00f72de4 push ecx
00f72de5 mov al byte ptr [ecx]
00f72de7 mov byte ptr [ebp - 0xc] al
00f72dea lea eax [ebp - 0xc]
00f72ded push eax
00f72dee call dword ptr [0x1133614]
00f72df4 mov ecx dword ptr [ebp - 4]
00f72df7 add esp 0xc
00f72dfa xor ecx ebp
00f72dfc mov dword ptr [0xb65c0a8] eax
00f72e01 call 0xe52e4c
00f72e06 leave
00f72e07 ret
```

## Acceptance
The per-RVA result in [acceptance-t285.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t285.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-285` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
