# RemoveBirds (0xac515)

- Ticket: T-338
- RVA: `0xac515` / VA: `0xe8c515`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 146 bytes, decoded 146 bytes, 51 instructions
- Body SHA256: `ec890cb5d34d27d9f21bc16f2042287842620a4bed3a43739aef6ba643c628d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xac515.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac515.txt`

<!-- procedure-contracts: 0xac515 -->

## Observed static contract
- Direct callees observed: 0xac5a7 (FUN_00e8c5a7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 8, "returns": 1}`
- Mnemonic profile: mov:19, cmp:6, push:4, jne:3, pop:3, xor:2, je:2, call:2, test:2, inc:2, sub:1, jge:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xe8c584, 0xe8c574, 0xe8c5a7, 0xe8c574, 0xe8c574, 0xe8c574, 0xe8c53f, 0xe8c5a2

## Supported behavioral claims
This body a 51-instruction body over 146 retained bytes with 0 observed direct callers. Mnemonic profile: mov:19, cmp:6, push:4, jne:3, pop:3, xor:2, je:2, call:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 8, "returns": 1}. Resolved callees (sample): 0xac5a7 (FUN_00e8c5a7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac515; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00e8c515 push ebp
00e8c516 mov ebp esp
00e8c518 sub esp 0x408
00e8c51e push ebx
00e8c51f mov ebx dword ptr [0x126d838]
00e8c525 xor eax eax
00e8c527 push esi
00e8c528 mov dword ptr [ebp - 4] ebx
00e8c52b mov ecx dword ptr [ebp - 4]
00e8c52e mov esi dword ptr [ebx + 4]
00e8c531 push edi
00e8c532 mov dword ptr [ebp - 8] eax
00e8c535 mov edi eax
00e8c537 mov ebx dword ptr [esi + 0xc]
00e8c53a cmp ebx dword ptr [ecx + 0xc]
00e8c53d je 0xe8c584
00e8c53f mov eax dword ptr [ebx + 0x478]
00e8c545 cmp dword ptr [eax + 0x20] 0x424f4944
00e8c54c jne 0xe8c574
00e8c54e mov ecx ebx
00e8c550 call 0xe8c5a7
00e8c555 test eax eax
00e8c557 je 0xe8c574
00e8c559 mov ecx dword ptr [ebp + 8]
00e8c55c cmp dword ptr [eax + 0x1b0] ecx
00e8c562 jne 0xe8c574
00e8c564 cmp edi 0x100
00e8c56a jge 0xe8c574
00e8c56c mov dword ptr [ebp + edi*4 - 0x408] ebx
00e8c573 inc edi
00e8c574 mov esi dword ptr [esi + 4]
00e8c577 mov eax dword ptr [ebp - 4]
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
