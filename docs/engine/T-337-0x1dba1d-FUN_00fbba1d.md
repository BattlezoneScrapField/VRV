# FUN_00fbba1d (0x1dba1d)

- Ticket: T-337
- RVA: `0x1dba1d` / VA: `0xfbba1d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 23 instructions
- Body SHA256: `e950bf2702cf9d9e56581f40ef3cbfde40080bf4c30adab36747f2c5bb39982d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dba1d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dba1d.txt`

<!-- procedure-contracts: 0x1dba1d -->

## Observed static contract
- Direct callees observed: 0x1db234 (FUN_00fbb234), 0x1bc5ae (FUN_00f9c5ae)
- Direct callers observed (3 total): 0x1d5127 (FUN_00fb501e), 0x1e94aa (FUN_00fc9494), 0x1eac0f (FUN_00fcabf9)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:4, add:4, push:3, pop:3, call:2, cmp:2, jl:2, xor:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfbb234, 0xfbba26, 0xf9c5ae, 0xfbba48

## Supported behavioral claims
This body a 23-instruction body over 74 retained bytes with 3 observed direct callers. Mnemonic profile: mov:4, add:4, push:3, pop:3, call:2, cmp:2, jl:2, xor:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1db234 (FUN_00fbb234), 0x1bc5ae (FUN_00f9c5ae). Direct callers (sample): 0x1d5127 (FUN_00fb501e), 0x1e94aa (FUN_00fc9494), 0x1eac0f (FUN_00fcabf9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dba1d; no runtime behavior is claimed.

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
00fbba1d push ebx
00fbba1e push esi
00fbba1f xor esi esi
00fbba21 mov ebx ecx
00fbba23 push edi
00fbba24 mov edi esi
00fbba26 mov ecx dword ptr [ebx + 0x1f0]
00fbba2c add ecx edi
00fbba2e call 0xfbb234
00fbba33 add edi 0x3e010
00fbba39 cmp edi 0x3e0100
00fbba3f jl 0xfbba26
00fbba41 or dword ptr [ebx + 0x234] 0xffffffff
00fbba48 mov ecx dword ptr [ebx + 0x1f4]
00fbba4e add ecx esi
00fbba50 call 0xf9c5ae
00fbba55 add esi 0xcc
00fbba5b cmp esi 0x198000
00fbba61 jl 0xfbba48
00fbba63 pop edi
00fbba64 pop esi
00fbba65 pop ebx
00fbba66 ret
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
