# FUN_00ed2fc5 (0xf2fc5)

- Ticket: T-331
- RVA: `0xf2fc5` / VA: `0xed2fc5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 15 instructions
- Body SHA256: `1551837ecff2fcfc78ad2bc8634eae6cf0249008f13fa1a6c5dea654c2843e98`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xf2fc5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf2fc5.txt`

<!-- procedure-contracts: 0xf2fc5 -->

## Observed static contract
- Direct callees observed: 0x12533 (FUN_00df2533)
- Direct callers observed (4 total): 0xf00cd (FUN_00ecff9d), 0xf02af (FUN_00ed01a6), 0xf0a33 (FUN_00ed09ca), 0xf14c0 (FUN_00ed1475)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, cmp:1, push:1, lea:1, je:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xed2fea, 0xdf2533

## Supported behavioral claims
This body a 15-instruction body over 41 retained bytes with 4 observed direct callers. Mnemonic profile: mov:8, cmp:1, push:1, lea:1, je:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x12533 (FUN_00df2533). Direct callers (sample): 0xf00cd (FUN_00ecff9d), 0xf02af (FUN_00ed01a6), 0xf0a33 (FUN_00ed09ca), 0xf14c0 (FUN_00ed1475). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf2fc5; no runtime behavior is claimed.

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
00ed2fc5 cmp dword ptr [ecx + 4] 0
00ed2fc9 push esi
00ed2fca lea esi [ecx + 0xc8]
00ed2fd0 je 0xed2fea
00ed2fd2 mov ecx dword ptr [ecx + 4]
00ed2fd5 call 0xdf2533
00ed2fda mov ecx dword ptr [eax]
00ed2fdc mov dword ptr [esi] ecx
00ed2fde mov ecx dword ptr [eax + 4]
00ed2fe1 mov dword ptr [esi + 4] ecx
00ed2fe4 mov eax dword ptr [eax + 8]
00ed2fe7 mov dword ptr [esi + 8] eax
00ed2fea mov eax esi
00ed2fec pop esi
00ed2fed ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
