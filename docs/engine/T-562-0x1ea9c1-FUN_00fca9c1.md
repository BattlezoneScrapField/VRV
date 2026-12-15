# FUN_00fca9c1 (0x1ea9c1)

- Ticket: T-562
- RVA: `0x1ea9c1` / VA: `0xfca9c1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 21 instructions
- Body SHA256: `2c31e7abad4b316b91db25fe63b7287e5e723b97e8d632116c227027e262ab25`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-562-0x1ea9c1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ea9c1.txt`

<!-- procedure-contracts: 0x1ea9c1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1c50b4 (FUN_00fa4e00), 0x1d4640 (FUN_00fb451e), 0x1d4e9c (FUN_00fb4e6c)
- Branch census: `{"jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, cmp:3, add:2, jne:2, push:1, test:1, jle:1, jl:1, cmovg:1, sub:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfca9f5, 0xfca9e5, 0xfca9db, 0xfca9fa

## Supported behavioral claims
A 21-instruction body over 59 retained bytes with 3 observed direct callers. Mnemonic profile: mov:6, cmp:3, add:2, jne:2, push:1, test:1, jle:1, jl:1, cmovg:1, sub:1, pop:1, ret:1. Branch census: {"jumps_conditional": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c50b4 (FUN_00fa4e00), 0x1d4640 (FUN_00fb451e), 0x1d4e9c (FUN_00fb4e6c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ea9c1; no runtime behavior is claimed.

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
00fca9c1 mov edx dword ptr [0x129aa58]
00fca9c7 push esi
00fca9c8 mov esi 0x7fffffff
00fca9cd mov ecx esi
00fca9cf test edx edx
00fca9d1 jle 0xfca9f5
00fca9d3 mov eax dword ptr [0x129aa54]
00fca9d8 add eax 8
00fca9db cmp dword ptr [eax] 0
00fca9de jl 0xfca9e5
00fca9e0 cmp ecx dword ptr [eax]
00fca9e2 cmovg ecx dword ptr [eax]
00fca9e5 add eax 0xf70
00fca9ea sub edx 1
00fca9ed jne 0xfca9db
00fca9ef mov eax ecx
00fca9f1 cmp ecx esi
00fca9f3 jne 0xfca9fa
00fca9f5 mov eax 0xfffffc22
00fca9fa pop esi
00fca9fb ret
```

## Acceptance
The per-RVA result in [acceptance-t562.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t562.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-562` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
