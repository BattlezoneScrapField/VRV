# FUN_00e1cb4c (0x3cb4c)

- Ticket: T-331
- RVA: `0x3cb4c` / VA: `0xe1cb4c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 10 instructions
- Body SHA256: `8354aa2734e8d62e41b536ff831f7b84946a4f3f4c14b4e73f2d90a575c1de64`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3cb4c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3cb4c.txt`

<!-- procedure-contracts: 0x3cb4c -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (1 total): 0x3cb35 (FUN_00e1cb32)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb0d9

## Supported behavioral claims
This body a 10-instruction body over 35 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>). Direct callers (sample): 0x3cb35 (FUN_00e1cb32). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3cb4c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00e1cb4c push 0x14
00e1cb4e call 0xdeb0d9
00e1cb53 pop ecx
00e1cb54 mov ecx dword ptr [0x185e654]
00e1cb5a mov dword ptr [eax] ecx
00e1cb5c mov ecx dword ptr [0x185e654]
00e1cb62 mov dword ptr [eax + 4] ecx
00e1cb65 mov ecx dword ptr [0x185e654]
00e1cb6b mov dword ptr [eax + 8] ecx
00e1cb6e ret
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
