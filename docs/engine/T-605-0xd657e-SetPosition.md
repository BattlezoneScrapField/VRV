# SetPosition (0xd657e)

- Ticket: T-605
- RVA: `0xd657e` / VA: `0xeb657e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 182 bytes, decoded 182 bytes, 54 instructions
- Body SHA256: `a66690e6617b8836a41ef30c0b7da9caf3eb91f8638677f63e9d3a9e7297a42c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd657e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd657e.txt`

<!-- procedure-contracts: 0xd657e -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:13, movaps:6, push:5, call:4, pop:4, movups:4, movss:3, xor:2, test:2, je:2, lea:2, shufps:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 15
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb6623, 0xeb6623, 0xefde4d, 0xe52e4c

## Supported behavioral claims
A 54-instruction body over 182 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, movaps:6, push:5, call:4, pop:4, movups:4, movss:3, xor:2, test:2, je:2, lea:2, shufps:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x11de4d (FUN_00efde4d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd657e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
00eb657e push ebp
00eb657f mov ebp esp
00eb6581 and esp 0xfffffff0
00eb6584 sub esp 0x58
00eb6587 mov eax dword ptr [0x123c034]
00eb658c xor eax esp
00eb658e mov dword ptr [esp + 0x54] eax
00eb6592 mov ecx dword ptr [ebp + 8]
00eb6595 push esi
00eb6596 mov esi dword ptr [ebp + 0xc]
00eb6599 push edi
00eb659a call 0xdeb37d
00eb659f mov edx eax
00eb65a1 mov dword ptr [esp + 0xc] edx
00eb65a5 test edx edx
00eb65a7 je 0xeb6623
00eb65a9 push 0x10
00eb65ab pop ecx
00eb65ac lea edi [esp + 0x10]
00eb65b0 rep movsd dword ptr es:[edi] dword ptr [esi]
00eb65b2 movaps xmm1 xmmword ptr [esp + 0x40]
00eb65b7 lea ecx [esp + 0x50]
00eb65bb movaps xmm0 xmm1
00eb65be movss dword ptr [esp + 0x50] xmm1
00eb65c4 shufps xmm0 xmm1 0x55
00eb65c8 movss dword ptr [esp + 0x54] xmm0
00eb65ce movaps xmm0 xmm1
00eb65d1 shufps xmm0 xmm1 0xaa
00eb65d5 movss dword ptr [esp + 0x58] xmm0
00eb65db or dword ptr [edx + 0xfc] 5
00eb65e2 movaps xmm0 xmmword ptr [esp + 0x10]
00eb65e7 movups xmmword ptr [edx + 0x50] xmm0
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
