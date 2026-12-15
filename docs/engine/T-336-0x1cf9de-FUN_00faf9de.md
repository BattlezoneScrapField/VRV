# FUN_00faf9de (0x1cf9de)

- Ticket: T-336
- RVA: `0x1cf9de` / VA: `0xfaf9de`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 23 instructions
- Body SHA256: `a7c5650c0fdec75dff563e049bcc826dac9b4d722ee0e0cd009ffe667efd54b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1cf9de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cf9de.txt`

<!-- procedure-contracts: 0x1cf9de -->

## Observed static contract
- Direct callees observed: 0x32db91 (FUN_0110db91), 0x32083c (FUN_0110083c), 0x32db91 (FUN_0110db91), 0x32083c (FUN_0110083c)
- Direct callers observed (6 total): 0x11764f (unnamed), 0x1be23f (unnamed), 0x1be26e (unnamed), 0x1cc967 (FUN_00fac946), 0x1cdc0d (FUN_00fadac6), 0x1d523d (FUN_00fb522e)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:6, push:5, call:4, cmp:3, je:2, cmove:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfafa11, 0x110db91, 0x110083c, 0xfafa2f, 0x110db91, 0x110083c

## Supported behavioral claims
This body a 23-instruction body over 83 retained bytes with 6 observed direct callers. Mnemonic profile: mov:6, push:5, call:4, cmp:3, je:2, cmove:1, pop:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x32db91 (FUN_0110db91), 0x32083c (FUN_0110083c), 0x32db91 (FUN_0110db91), 0x32083c (FUN_0110083c). Direct callers (sample): 0x11764f (unnamed), 0x1be23f (unnamed), 0x1be26e (unnamed), 0x1cc967 (FUN_00fac946), 0x1cdc0d (FUN_00fadac6), 0x1d523d (FUN_00fb522e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cf9de; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00faf9de cmp byte ptr [0x129a9fd] 0
00faf9e5 mov eax 0xb65cd0c
00faf9ea push esi
00faf9eb mov esi 0xb65cd10
00faf9f0 cmove esi eax
00faf9f3 cmp dword ptr [0x12a22f0] 0
00faf9fa je 0xfafa11
00faf9fc mov ecx dword ptr [esi]
00faf9fe push 1
00fafa00 call 0x110db91
00fafa05 mov ecx dword ptr [0x12a22f0]
00fafa0b push eax
00fafa0c call 0x110083c
00fafa11 cmp dword ptr [0x129a960] 0
00fafa18 je 0xfafa2f
00fafa1a mov ecx dword ptr [esi]
00fafa1c push 1
00fafa1e call 0x110db91
00fafa23 mov ecx dword ptr [0x129a960]
00fafa29 push eax
00fafa2a call 0x110083c
00fafa2f pop esi
00fafa30 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
