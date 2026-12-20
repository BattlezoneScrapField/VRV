# GetFirstEmptyGroup (0xd9940)

- Ticket: T-605
- RVA: `0xd9940` / VA: `0xeb9940`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 46 instructions
- Body SHA256: `2d016905268bab2859c92fd5ab10abef3e079dd3b069c546987cca2e3ecd6821`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9940.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9940.txt`

<!-- procedure-contracts: 0xd9940 -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, cmp:5, xor:4, push:3, stosd:2, jne:2, pop:2, sub:1, lea:1, stosw:1, jmp:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0xeb998d, 0x123d72c, 0xeb998a, 0xeb998a, 0xeb9969, 0xeb99ae, 0xeb99b1

## Supported behavioral claims
A 46-instruction body over 125 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, cmp:5, xor:4, push:3, stosd:2, jne:2, pop:2, sub:1, lea:1, stosw:1, jmp:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd9940; no runtime behavior is claimed.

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
00eb9940 push ebp
00eb9941 mov ebp esp
00eb9943 sub esp 0x10
00eb9946 mov eax dword ptr [0x123c034]
00eb994b xor eax ebp
00eb994d mov dword ptr [ebp - 4] eax
00eb9950 mov ecx dword ptr [0x126d8c4]
00eb9956 xor eax eax
00eb9958 push esi
00eb9959 push edi
00eb995a lea edi [ebp - 0x10]
00eb995d mov esi dword ptr [ecx + 0xc]
00eb9960 stosd dword ptr es:[edi] eax
00eb9961 stosd dword ptr es:[edi] eax
00eb9962 stosw word ptr es:[edi] ax
00eb9964 mov eax dword ptr [ecx + 4]
00eb9967 jmp 0xeb998d
00eb9969 mov ecx dword ptr [edx + 0x2e8]
00eb996f and ecx 0xf
00eb9972 cmp ecx dword ptr [0x123d72c]
00eb9978 jne 0xeb998a
00eb997a mov ecx dword ptr [edx + 0x494]
00eb9980 cmp ecx 9
00eb9983 ja 0xeb998a
00eb9985 mov byte ptr [ebp + ecx - 0x10] 1
00eb998a mov eax dword ptr [eax + 4]
00eb998d mov edx dword ptr [eax + 0xc]
00eb9990 cmp edx esi
00eb9992 jne 0xeb9969
00eb9994 mov ecx dword ptr [0x1283f1c]
00eb999a xor eax eax
00eb999c pop edi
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
