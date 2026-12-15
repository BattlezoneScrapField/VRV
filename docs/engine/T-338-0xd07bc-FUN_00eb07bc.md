# FUN_00eb07bc (0xd07bc)

- Ticket: T-338
- RVA: `0xd07bc` / VA: `0xeb07bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 27 instructions
- Body SHA256: `e9c0eb5f0e0637ccd830ee6049f8cf5ec349da800f070d5c72fd3db76e9e5df5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd07bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd07bc.txt`

<!-- procedure-contracts: 0xd07bc -->

## Observed static contract
- Direct callees observed: 0xe6cb5 (FUN_00ec6cb5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x118c6c8, 0x118c6d4, 0xec6cb5

## Supported behavioral claims
This body a 27-instruction body over 63 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0xe6cb5 (FUN_00ec6cb5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd07bc; no runtime behavior is claimed.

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
00eb07bc push ebp
00eb07bd mov ebp esp
00eb07bf push esi
00eb07c0 mov esi dword ptr [ebp + 8]
00eb07c3 push edi
00eb07c4 mov edi ecx
00eb07c6 mov ecx esi
00eb07c8 push 0x118c6c8
00eb07cd mov edx dword ptr [esi]
00eb07cf push 0xc
00eb07d1 lea eax [edi + 0x70]
00eb07d4 push eax
00eb07d5 call dword ptr [edx + 0x24]
00eb07d8 mov edx dword ptr [esi]
00eb07da lea eax [edi + 0x158]
00eb07e0 push 0x118c6d4
00eb07e5 push 1
00eb07e7 push eax
00eb07e8 mov ecx esi
00eb07ea call dword ptr [edx + 0x4c]
00eb07ed push esi
00eb07ee mov ecx edi
00eb07f0 call 0xec6cb5
00eb07f5 pop edi
00eb07f6 pop esi
00eb07f7 pop ebp
00eb07f8 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
