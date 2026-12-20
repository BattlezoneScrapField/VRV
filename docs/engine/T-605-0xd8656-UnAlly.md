# UnAlly (0xd8656)

- Ticket: T-605
- RVA: `0xd8656` / VA: `0xeb8656`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 55 instructions
- Body SHA256: `3882201957882d7fa53826947b7fb4e6350189a4a80fad894169bc14f959df9a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8656.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8656.txt`

<!-- procedure-contracts: 0xd8656 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 9, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, test:5, je:5, pop:5, push:4, cmp:4, ja:4, xor:3, jmp:2, inc:2, shl:2, btr:2
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xeb8674, 0xeb8676, 0xeb869a, 0xeb869a, 0xeb8698, 0xeb86a6, 0xeb86c5, 0xeb86c5

## Supported behavioral claims
A 55-instruction body over 126 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, test:5, je:5, pop:5, push:4, cmp:4, ja:4, xor:3, jmp:2, inc:2, shl:2, btr:2. Branch census: {"jumps_conditional": 9, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8656; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00eb8656 push ebp
00eb8657 mov ebp esp
00eb8659 mov ecx dword ptr [ebp + 0xc]
00eb865c xor edx edx
00eb865e push ebx
00eb865f push esi
00eb8660 push edi
00eb8661 mov edi dword ptr [ebp + 8]
00eb8664 mov bl dl
00eb8666 cmp edi 0xf
00eb8669 ja 0xeb8674
00eb866b mov esi dword ptr [edi*4 + 0x126d940]
00eb8672 jmp 0xeb8676
00eb8674 mov esi edx
00eb8676 test esi esi
00eb8678 je 0xeb869a
00eb867a mov eax dword ptr [esi + 0x14]
00eb867d mov dword ptr [ebp + 0xc] eax
00eb8680 xor eax eax
00eb8682 inc eax
00eb8683 shl eax cl
00eb8685 test dword ptr [ebp + 0xc] eax
00eb8688 je 0xeb869a
00eb868a cmp ecx 0xf
00eb868d ja 0xeb8698
00eb868f mov eax dword ptr [ebp + 0xc]
00eb8692 btr eax ecx
00eb8695 mov dword ptr [esi + 0x14] eax
00eb8698 mov bl 1
00eb869a cmp ecx 0xf
00eb869d ja 0xeb86a6
00eb869f mov edx dword ptr [ecx*4 + 0x126d940]
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
