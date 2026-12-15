# FUN_010f6dba (0x316dba)

- Ticket: T-413
- RVA: `0x316dba` / VA: `0x10f6dba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 35 instructions
- Body SHA256: `0f2b9f0cf403d64d457cee5de2842a895bbe851a45a6376cc752e29554c13ed0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-413-0x316dba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x316dba.txt`

<!-- procedure-contracts: 0x316dba -->

## Observed static contract
- Direct callees observed: 0x326026 (FUN_01106026), 0x322a87 (FUN_01102a87), 0x5940c (FUN_00e3940c), 0x326a7c (FUN_01106a7c), 0x32653c (FUN_0110653c), 0x333574 (FUN_01113574)
- Direct callers observed (2 total): 0x6b2cc (unnamed), 0xfc0b9 (FUN_00edc06f)
- Branch census: `{"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:10, call:8, push:5, je:4, test:3, pop:2, cmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1106026, 0x10f6e34, 0x1102a87, 0x10f6ddf, 0x10f6df8, 0x10f6e0d, 0xe3940c, 0x1106a7c

## Supported behavioral claims
This body a 35-instruction body over 124 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, call:8, push:5, je:4, test:3, pop:2, cmp:1, xor:1, ret:1. Branch census: {"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x326026 (FUN_01106026), 0x322a87 (FUN_01102a87), 0x5940c (FUN_00e3940c), 0x326a7c (FUN_01106a7c), 0x32653c (FUN_0110653c), 0x333574 (FUN_01113574). Direct callers (sample): 0x6b2cc (unnamed), 0xfc0b9 (FUN_00edc06f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x316dba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
010f6dba push ebx
010f6dbb call 0x1106026
010f6dc0 cmp byte ptr [0x148c206] 0
010f6dc7 je 0x10f6e34
010f6dc9 call 0x1102a87
010f6dce mov ecx dword ptr [0xb6ce2e0]
010f6dd4 test ecx ecx
010f6dd6 je 0x10f6ddf
010f6dd8 mov eax dword ptr [ecx]
010f6dda push 1
010f6ddc call dword ptr [eax + 0x20]
010f6ddf mov ecx dword ptr [0xb6ce2dc]
010f6de5 xor ebx ebx
010f6de7 mov dword ptr [0xb6ce2e0] ebx
010f6ded test ecx ecx
010f6def je 0x10f6df8
010f6df1 mov eax dword ptr [ecx]
010f6df3 push 1
010f6df5 call dword ptr [eax + 0x20]
010f6df8 mov eax dword ptr [0xb641860]
010f6dfd mov dword ptr [0xb6ce2dc] ebx
010f6e03 test eax eax
010f6e05 je 0x10f6e0d
010f6e07 push eax
010f6e08 call 0xe3940c
010f6e0d mov dword ptr [0xb641860] ebx
010f6e13 mov dword ptr [0xb641864] ebx
010f6e19 call 0x1106a7c
010f6e1e call 0x110653c
010f6e23 push 0x11fa08c
010f6e28 call 0x1113574
010f6e2d pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t413.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t413.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-413` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
