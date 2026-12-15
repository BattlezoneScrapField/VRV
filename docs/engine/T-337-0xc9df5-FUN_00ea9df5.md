# FUN_00ea9df5 (0xc9df5)

- Ticket: T-337
- RVA: `0xc9df5` / VA: `0xea9df5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 20 instructions
- Body SHA256: `f0238e87283944dee0aa5324507af6e85ee6fee33ba916a23b41790313bfced1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xc9df5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc9df5.txt`

<!-- procedure-contracts: 0xc9df5 -->

## Observed static contract
- Direct callees observed: 0xe6cb5 (FUN_00ec6cb5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11864c4, 0xec6cb5

## Supported behavioral claims
This body a 20-instruction body over 45 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0xe6cb5 (FUN_00ec6cb5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc9df5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00ea9df5 push ebp
00ea9df6 mov ebp esp
00ea9df8 push esi
00ea9df9 mov esi dword ptr [ebp + 8]
00ea9dfc push edi
00ea9dfd mov edi ecx
00ea9dff mov ecx esi
00ea9e01 push 0x11864c4
00ea9e06 mov edx dword ptr [esi]
00ea9e08 push 1
00ea9e0a lea eax [edi + 0x158]
00ea9e10 push eax
00ea9e11 call dword ptr [edx + 0x4c]
00ea9e14 push esi
00ea9e15 mov ecx edi
00ea9e17 call 0xec6cb5
00ea9e1c pop edi
00ea9e1d pop esi
00ea9e1e pop ebp
00ea9e1f ret 4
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
