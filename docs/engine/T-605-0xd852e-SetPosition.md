# SetPosition (0xd852e)

- Ticket: T-605
- RVA: `0xd852e` / VA: `0xeb852e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 133 bytes, decoded 133 bytes, 43 instructions
- Body SHA256: `2743a9826583efb3b6146af7ad714cfcf63c2a6185ba218f1b5a3bc4c8c964fc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd852e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd852e.txt`

<!-- procedure-contracts: 0xd852e -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x271b54 (FUN_01051b54), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:11, call:6, movss:5, push:4, xor:3, test:3, je:3, lea:2, pop:2, sub:1, and:1, leave:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb85a6, 0xe80d22, 0xeb85a6, 0x11fd6d0, 0x1051b54, 0xeb85a6

## Supported behavioral claims
A 43-instruction body over 133 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, call:6, movss:5, push:4, xor:3, test:3, je:3, lea:2, pop:2, sub:1, and:1, leave:1. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa0d22 (FUN_00e80d22), 0x271b54 (FUN_01051b54), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd852e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00eb852e push ebp
00eb852f mov ebp esp
00eb8531 sub esp 0x10
00eb8534 mov eax dword ptr [0x123c034]
00eb8539 xor eax ebp
00eb853b mov dword ptr [ebp - 4] eax
00eb853e mov ecx dword ptr [ebp + 8]
00eb8541 push esi
00eb8542 call 0xdeb37d
00eb8547 mov esi eax
00eb8549 test esi esi
00eb854b je 0xeb85a6
00eb854d mov ecx dword ptr [ebp + 0xc]
00eb8550 call 0xe80d22
00eb8555 test eax eax
00eb8557 je 0xeb85a6
00eb8559 mov eax dword ptr [eax + 0xc]
00eb855c lea ecx [ebp - 0xc]
00eb855f movss xmm1 dword ptr [0x11fd6d0]
00eb8567 xor edx edx
00eb8569 push 0
00eb856b movss xmm2 dword ptr [eax + 4]
00eb8570 movss xmm0 dword ptr [eax]
00eb8574 and dword ptr [ebp - 0xc] 0
00eb8578 movss dword ptr [ebp - 0x10] xmm0
00eb857d movss dword ptr [ebp - 8] xmm2
00eb8582 call 0x1051b54
00eb8587 mov eax dword ptr [esi]
00eb8589 pop ecx
00eb858a lea ecx [ebp - 0x10]
00eb858d push ecx
00eb858e mov ecx esi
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
