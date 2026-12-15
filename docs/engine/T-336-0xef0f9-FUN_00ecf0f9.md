# FUN_00ecf0f9 (0xef0f9)

- Ticket: T-336
- RVA: `0xef0f9` / VA: `0xecf0f9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 263 bytes, decoded 263 bytes, 94 instructions
- Body SHA256: `2aa803eb0a8b5da15382fffb6f8599494c0165e0e5f6681704a6cf95327375df`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xef0f9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xef0f9.txt`

<!-- procedure-contracts: 0xef0f9 -->

## Observed static contract
- Direct callees observed: 0xf5a61 (FUN_00ed5a61), 0xf5c34 (FUN_00ed5c34), 0xf4cf6 (FUN_00ed4cf6), 0xede21 (FUN_00ecde21), 0xee072 (FUN_00ece072)
- Direct callers observed (1 total): 0xf29f3 (FUN_00ed29c7)
- Branch census: `{"calls_direct": 5, "calls_indirect": 6, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:33, push:16, call:11, je:8, test:7, xor:3, cmp:3, pop:3, js:2, or:2, jmp:2, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f789, 0x123c034, 0xecf140, 0xed5a61, 0xed5c34, 0xecf179, 0xecf17d, 0xecf189

## Supported behavioral claims
This body a 94-instruction body over 263 retained bytes with 1 observed direct callers. Mnemonic profile: mov:33, push:16, call:11, je:8, test:7, xor:3, cmp:3, pop:3. Branch census: {"calls_direct": 5, "calls_indirect": 6, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xf5a61 (FUN_00ed5a61), 0xf5c34 (FUN_00ed5c34), 0xf4cf6 (FUN_00ed4cf6), 0xede21 (FUN_00ecde21), 0xee072 (FUN_00ece072). Direct callers (sample): 0xf29f3 (FUN_00ed29c7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xef0f9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 94 instructions)
```asm
00ecf0f9 push ebp
00ecf0fa mov ebp esp
00ecf0fc push -1
00ecf0fe push 0x111f789
00ecf103 mov eax dword ptr fs:[0]
00ecf109 push eax
00ecf10a push ebx
00ecf10b push esi
00ecf10c mov eax dword ptr [0x123c034]
00ecf111 xor eax ebp
00ecf113 push eax
00ecf114 lea eax [ebp - 0xc]
00ecf117 mov dword ptr fs:[0] eax
00ecf11d mov esi ecx
00ecf11f mov ecx dword ptr [esi + 0x18]
00ecf122 xor ebx ebx
00ecf124 test ecx ecx
00ecf126 js 0xecf140
00ecf128 xor dl dl
00ecf12a call 0xed5a61
00ecf12f mov ecx dword ptr [esi + 0x18]
00ecf132 call 0xed5c34
00ecf137 or dword ptr [esi + 0x18] 0xffffffff
00ecf13b mov dword ptr [esi + 0x10] ebx
00ecf13e jmp 0xecf179
00ecf140 mov eax dword ptr [esi + 0x1c]
00ecf143 test eax eax
00ecf145 js 0xecf17d
00ecf147 mov eax dword ptr [eax*4 + 0x14b4520]
00ecf14e push ebx
00ecf14f push ebx
00ecf150 push eax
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
