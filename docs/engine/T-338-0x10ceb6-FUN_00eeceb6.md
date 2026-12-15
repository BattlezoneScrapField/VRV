# FUN_00eeceb6 (0x10ceb6)

- Ticket: T-338
- RVA: `0x10ceb6` / VA: `0xeeceb6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 492 bytes, decoded 492 bytes, 139 instructions
- Body SHA256: `537d6e8f4458bdd3e8e5783305bd0a407b2de23422d8c4cc7fe126597f6f50f4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x10ceb6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10ceb6.txt`

<!-- procedure-contracts: 0x10ceb6 -->

## Observed static contract
- Direct callees observed: 0x16fb9 (FUN_00df6fb9), 0x3339b4 (FUN_011139b4), 0x333987 (FUN_01113987), 0x16fb9 (FUN_00df6fb9), 0x3339b4 (FUN_011139b4), 0x16fb9 (FUN_00df6fb9), 0x3339b4 (FUN_011139b4), 0x333987 (FUN_01113987)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 20, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:45, call:20, cmp:9, xor:9, push:8, test:8, cmove:8, and:8, or:4, cmovl:4, pop:4, je:3
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeed0a0, 0xeed03a, 0xeecfd5, 0xeecf69, 0xeed09d, 0x1247c7c, 0xdf6fb9, 0x1247c84

## Supported behavioral claims
This body a 139-instruction body over 492 retained bytes with 0 observed direct callers. Mnemonic profile: mov:45, call:20, cmp:9, xor:9, push:8, test:8, cmove:8, and:8. Branch census: {"calls_direct": 20, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x16fb9 (FUN_00df6fb9), 0x3339b4 (FUN_011139b4), 0x333987 (FUN_01113987), 0x16fb9 (FUN_00df6fb9), 0x3339b4 (FUN_011139b4), 0x16fb9 (FUN_00df6fb9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10ceb6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 139 instructions)
```asm
00eeceb6 push ebp
00eeceb7 mov ebp esp
00eeceb9 cmp byte ptr [0x129aa0e] 0
00eecec0 jne 0xeed0a0
00eecec6 mov eax dword ptr [ebp + 8]
00eecec9 push ebx
00eececa xor ebx ebx
00eececc inc ebx
00eececd mov dword ptr [0xb65c0a8] ebx
00eeced3 push esi
00eeced4 push edi
00eeced5 cmp eax 0x56a0ffdf
00eeceda je 0xeed03a
00eecee0 cmp eax 0x5f22c4b1
00eecee5 je 0xeecfd5
00eeceeb cmp eax 0xb61344b7
00eecef0 je 0xeecf69
00eecef2 cmp eax 0xbf917fd9
00eecef7 jne 0xeed09d
00eecefd mov esi 0x1247c7c
00eecf02 mov ecx esi
00eecf04 call 0xdf6fb9
00eecf09 mov ecx dword ptr [0x1247c84]
00eecf0f xor edx edx
00eecf11 test al al
00eecf13 mov edi 0x1247c78
00eecf18 cmove ecx edx
00eecf1b and dword ptr [ecx + 0x18] 0xfffffffe
00eecf1f mov ecx edi
00eecf21 call 0x11139b4
00eecf26 add eax 0xf
00eecf29 mov ecx edi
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
