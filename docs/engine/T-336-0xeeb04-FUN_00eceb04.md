# FUN_00eceb04 (0xeeb04)

- Ticket: T-336
- RVA: `0xeeb04` / VA: `0xeceb04`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 32 instructions
- Body SHA256: `b39c3108853532e461697db0228aa169521294e7d6c18b5cbc70963166d17abc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xeeb04.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeeb04.txt`

<!-- procedure-contracts: 0xeeb04 -->

## Observed static contract
- Direct callees observed: 0xf3013 (FUN_00ed3013), 0x32c88b (FUN_0110c88b), 0x1230d (FUN_00df230d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:11, push:7, call:3, cmp:2, xor:2, pop:2, je:1, lea:1, jne:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeceb50, 0xed3013, 0x110c88b, 0xdf230d, 0xeceb12

## Supported behavioral claims
This body a 32-instruction body over 105 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:7, call:3, cmp:2, xor:2, pop:2, je:1, lea:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xf3013 (FUN_00ed3013), 0x32c88b (FUN_0110c88b), 0x1230d (FUN_00df230d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeeb04; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eceb04 push ebp
00eceb05 mov ebp esp
00eceb07 push ecx
00eceb08 cmp dword ptr [0x14b4450] 0
00eceb0f je 0xeceb50
00eceb11 push esi
00eceb12 mov eax dword ptr [0x14b444c]
00eceb17 xor edx edx
00eceb19 push ecx
00eceb1a mov eax dword ptr [eax]
00eceb1c mov esi dword ptr [eax + 8]
00eceb1f mov ecx dword ptr [esi + 0x100]
00eceb25 call 0xed3013
00eceb2a pop ecx
00eceb2b push esi
00eceb2c mov ecx 0x14b4400
00eceb31 call 0x110c88b
00eceb36 mov eax dword ptr [0x14b444c]
00eceb3b push dword ptr [eax]
00eceb3d lea eax [ebp - 4]
00eceb40 push eax
00eceb41 call 0xdf230d
00eceb46 cmp dword ptr [0x14b4450] 0
00eceb4d jne 0xeceb12
00eceb4f pop esi
00eceb50 xor eax eax
00eceb52 mov dword ptr [0x126ac60] 1
00eceb5c mov byte ptr [0x126ac64] al
00eceb61 mov byte ptr [0x126ac18] al
00eceb66 mov byte ptr [0x1263dd7] al
00eceb6b leave
00eceb6c ret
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
