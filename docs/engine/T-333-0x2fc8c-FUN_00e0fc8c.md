# FUN_00e0fc8c (0x2fc8c)

- Ticket: T-333
- RVA: `0x2fc8c` / VA: `0xe0fc8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 70 bytes, decoded 70 bytes, 21 instructions
- Body SHA256: `b102b1eace2061154366d124c55e7675734afa527613dd721ca8e11f776298e1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2fc8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fc8c.txt`

<!-- procedure-contracts: 0x2fc8c -->

## Observed static contract
- Direct callees observed: 0x73a60 (__EH_prolog3_catch), 0x2fa58 (FUN_00e0fa58), 0x1204d (FUN_00df204d), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1f29de (FUN_00fd2733)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: mov:7, push:4, call:4, and:3, add:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x111a22e, 0xe53a60, 0xe0fa58, 0xdf204d, 0xe539be

## Supported behavioral claims
This body a 21-instruction body over 70 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:4, call:4, and:3, add:1, lea:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x73a60 (__EH_prolog3_catch), 0x2fa58 (FUN_00e0fa58), 0x1204d (FUN_00df204d), 0x739be (__EH_epilog3). Direct callers (sample): 0x1f29de (FUN_00fd2733). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fc8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00e0fc8c push 4
00e0fc8e mov eax 0x111a22e
00e0fc93 call 0xe53a60
00e0fc98 push dword ptr [ebp + 0xc]
00e0fc9b push dword ptr [ebp + 8]
00e0fc9e call 0xe0fa58
00e0fca3 mov edx dword ptr [ebp + 0x10]
00e0fca6 mov edi eax
00e0fca8 and dword ptr [ebp - 4] 0
00e0fcac mov dword ptr [ebp + 0xc] edi
00e0fcaf mov ecx dword ptr [edx]
00e0fcb1 add edx 4
00e0fcb4 mov dword ptr [edi + 8] ecx
00e0fcb7 lea ecx [edi + 0xc]
00e0fcba and dword ptr [ecx + 0x10] 0
00e0fcbe and dword ptr [ecx + 0x14] 0
00e0fcc2 push edx
00e0fcc3 call 0xdf204d
00e0fcc8 mov eax edi
00e0fcca call 0xe539be
00e0fccf ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
