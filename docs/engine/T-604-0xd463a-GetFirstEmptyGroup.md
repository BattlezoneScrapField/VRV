# GetFirstEmptyGroup (0xd463a)

- Ticket: T-604
- RVA: `0xd463a` / VA: `0xeb463a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 122 bytes, decoded 122 bytes, 46 instructions
- Body SHA256: `405c7429067a96a40eb15b03c9379ad9d9cb1b0acc96d6c81d0f70ccb43a7a62`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd463a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd463a.txt`

<!-- procedure-contracts: 0xd463a -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, cmp:5, xor:4, push:3, stosd:2, jne:2, pop:2, sub:1, lea:1, stosw:1, jmp:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xeb4684, 0xeb4681, 0xeb4681, 0xeb4663, 0xeb46a5, 0xeb46a8, 0xeb4699

## Supported behavioral claims
A 46-instruction body over 122 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, cmp:5, xor:4, push:3, stosd:2, jne:2, pop:2, sub:1, lea:1, stosw:1, jmp:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd463a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00eb463a push ebp
00eb463b mov ebp esp
00eb463d sub esp 0x10
00eb4640 mov eax dword ptr [0x123c034]
00eb4645 xor eax ebp
00eb4647 mov dword ptr [ebp - 4] eax
00eb464a mov ecx dword ptr [0x126d8c4]
00eb4650 xor eax eax
00eb4652 push esi
00eb4653 push edi
00eb4654 lea edi [ebp - 0x10]
00eb4657 mov esi dword ptr [ecx + 0xc]
00eb465a stosd dword ptr es:[edi] eax
00eb465b stosd dword ptr es:[edi] eax
00eb465c stosw word ptr es:[edi] ax
00eb465e mov eax dword ptr [ecx + 4]
00eb4661 jmp 0xeb4684
00eb4663 mov ecx dword ptr [edx + 0x2e8]
00eb4669 and ecx 0xf
00eb466c cmp ecx dword ptr [ebp + 8]
00eb466f jne 0xeb4681
00eb4671 mov ecx dword ptr [edx + 0x494]
00eb4677 cmp ecx 9
00eb467a ja 0xeb4681
00eb467c mov byte ptr [ebp + ecx - 0x10] 1
00eb4681 mov eax dword ptr [eax + 4]
00eb4684 mov edx dword ptr [eax + 0xc]
00eb4687 cmp edx esi
00eb4689 jne 0xeb4663
00eb468b mov ecx dword ptr [0x1283f1c]
00eb4691 xor eax eax
00eb4693 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
