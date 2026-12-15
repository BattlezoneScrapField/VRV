# FUN_00e1fbf3 (0x3fbf3)

- Ticket: T-331
- RVA: `0x3fbf3` / VA: `0xe1fbf3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 27 instructions
- Body SHA256: `0c4224cdd0adfa9ed8e21b6a660899ad632cad8cfb313cba5d34a734025e406c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3fbf3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3fbf3.txt`

<!-- procedure-contracts: 0x3fbf3 -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x3fc3f (FUN_00e1fc3f)
- Direct callers observed (1 total): 0x26f6f2 (FUN_0104f6c5)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:5, pop:3, call:3, sub:2, cdq:1, idiv:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb0d9, 0x11335fc, 0xe1fc3f

## Supported behavioral claims
This body a 27-instruction body over 76 retained bytes with 1 observed direct callers. Mnemonic profile: push:10, mov:5, pop:3, call:3, sub:2, cdq:1, idiv:1, add:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>), 0x3fc3f (FUN_00e1fc3f). Direct callers (sample): 0x26f6f2 (FUN_0104f6c5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3fbf3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00e1fbf3 mov eax dword ptr [0x185fed8]
00e1fbf8 sub eax dword ptr [0x185fed4]
00e1fbfe push esi
00e1fbff push edi
00e1fc00 push 0xc
00e1fc02 pop ecx
00e1fc03 cdq
00e1fc04 idiv ecx
00e1fc06 push 0x6000
00e1fc0b mov edi eax
00e1fc0d call 0xdeb0d9
00e1fc12 mov ecx dword ptr [0x185fed8]
00e1fc18 mov esi eax
00e1fc1a mov edx dword ptr [0x185fed4]
00e1fc20 sub ecx edx
00e1fc22 push ecx
00e1fc23 push edx
00e1fc24 push esi
00e1fc25 call dword ptr [0x11335fc]
00e1fc2b add esp 0x10
00e1fc2e push 0x800
00e1fc33 push edi
00e1fc34 push esi
00e1fc35 call 0xe1fc3f
00e1fc3a pop edi
00e1fc3b pop esi
00e1fc3c ret 4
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
