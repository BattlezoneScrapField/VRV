# FUN_00eade69 (0xcde69)

- Ticket: T-338
- RVA: `0xcde69` / VA: `0xeade69`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 25 instructions
- Body SHA256: `03463998e8a22f92fec33dacf56b18c7f3de4eaa2b6e00015af6d66918155ac0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcde69.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcde69.txt`

<!-- procedure-contracts: 0xcde69 -->

## Observed static contract
- Direct callees observed: 0xa4fe7 (FUN_00e84fe7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:10, cmp:2, pop:2, ret:2, and:2, push:1, xor:1, call:1, test:1, je:1, jl:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe84fe7, 0xeade94, 0xeade94, 0xeadea8

## Supported behavioral claims
This body a 25-instruction body over 85 retained bytes with 0 observed direct callers. Mnemonic profile: mov:10, cmp:2, pop:2, ret:2, and:2, push:1, xor:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0xa4fe7 (FUN_00e84fe7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcde69; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00eade69 push esi
00eade6a mov esi ecx
00eade6c xor edx edx
00eade6e mov ecx dword ptr [esi + 0x14]
00eade71 call 0xe84fe7
00eade76 test eax eax
00eade78 je 0xeade94
00eade7a mov edx dword ptr [esi + 0x14]
00eade7d mov eax dword ptr [edx + 0xa00]
00eade83 cmp eax dword ptr [edx + 0xa04]
00eade89 jl 0xeade94
00eade8b mov dword ptr [esi + 0x34] 3
00eade92 pop esi
00eade93 ret
00eade94 mov eax dword ptr [0x12a8e18]
00eade99 mov eax dword ptr [eax + 0x60]
00eade9c cmp eax dword ptr [esi + 0x44]
00eade9f jle 0xeadea8
00eadea1 mov dword ptr [esi + 0x34] 1
00eadea8 mov eax dword ptr [esi + 0x14]
00eadeab and dword ptr [eax + 0x710] 0
00eadeb2 mov eax dword ptr [esi + 0x14]
00eadeb5 pop esi
00eadeb6 and dword ptr [eax + 0x71c] 0
00eadebd ret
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
