# FUN_00ea0df9 (0xc0df9)

- Ticket: T-336
- RVA: `0xc0df9` / VA: `0xea0df9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 20 instructions
- Body SHA256: `4805f07187195a8e342efcd748cd2fc757b3bcbbcb557067440077a87d971136`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc0df9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc0df9.txt`

<!-- procedure-contracts: 0xc0df9 -->

## Observed static contract
- Direct callees observed: 0xe72a7 (FUN_00ec72a7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xec72a7

## Supported behavioral claims
This body a 20-instruction body over 48 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:6, pop:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0xe72a7 (FUN_00ec72a7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc0df9; no runtime behavior is claimed.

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
00ea0df9 push ebp
00ea0dfa mov ebp esp
00ea0dfc push esi
00ea0dfd mov esi dword ptr [ebp + 8]
00ea0e00 push edi
00ea0e01 mov edi ecx
00ea0e03 mov ecx esi
00ea0e05 push 0x1185e00
00ea0e0a mov edx dword ptr [esi]
00ea0e0c push 4
00ea0e0e lea eax [edi + 0x158]
00ea0e14 push eax
00ea0e15 call dword ptr [edx + 0x94]
00ea0e1b push esi
00ea0e1c mov ecx edi
00ea0e1e call 0xec72a7
00ea0e23 pop edi
00ea0e24 pop esi
00ea0e25 pop ebp
00ea0e26 ret 4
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
