# SpawnBirds (0xac652)

- Ticket: T-336
- RVA: `0xac652` / VA: `0xe8c652`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 23 instructions
- Body SHA256: `32c4eebd391794d5704bb86b71bc3d68c59a73f1f9e71efbf1b0f2ff88693d26`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xac652.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac652.txt`

<!-- procedure-contracts: 0xac652 -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22), 0xac68a (FUN_00e8c68a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, call:2, pop:2, test:1, je:1, cmp:1, lea:1, cmovne:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xe80d22, 0xe8c688, 0xe8c68a

## Supported behavioral claims
This body a 23-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:6, call:2, pop:2, test:1, je:1, cmp:1, lea:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22), 0xac68a (FUN_00e8c68a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac652; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00e8c652 push ebp
00e8c653 mov ebp esp
00e8c655 mov ecx dword ptr [ebp + 0x18]
00e8c658 call 0xe80d22
00e8c65d test eax eax
00e8c65f je 0xe8c688
00e8c661 cmp dword ptr [eax + 8] 1
00e8c665 push esi
00e8c666 mov esi dword ptr [eax + 0xc]
00e8c669 mov edx esi
00e8c66b lea ecx [esi + 8]
00e8c66e cmovne edx ecx
00e8c671 mov ecx dword ptr [ebp + 8]
00e8c674 push edx
00e8c675 mov edx dword ptr [ebp + 0xc]
00e8c678 push esi
00e8c679 push dword ptr [ebp + 0x14]
00e8c67c push dword ptr [ebp + 0x10]
00e8c67f call 0xe8c68a
00e8c684 add esp 0x10
00e8c687 pop esi
00e8c688 pop ebp
00e8c689 ret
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
