# BuildObject (0xd9cc6)

- Ticket: T-605
- RVA: `0xd9cc6` / VA: `0xeb9cc6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 93 bytes, decoded 93 bytes, 35 instructions
- Body SHA256: `bea90e08ae2d498a63005b1059301967136b0545b7d38ceec5ab0cbf34af471c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9cc6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9cc6.txt`

<!-- procedure-contracts: 0xd9cc6 -->

## Observed static contract
- Direct callees observed: 0xa30ea (FUN_00e830ea), 0xda8b0 (SetBestGroup)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, push:5, je:4, movss:4, pop:4, test:3, call:2, sub:1, xor:1, and:1, lea:1, cmp:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 7
- Image immediates referenced: 0xeb9d1e, 0xe830ea, 0xeb9d1e, 0xeb9d1e, 0x123ce42, 0xeb9d1e, 0xeba8b0

## Supported behavioral claims
A 35-instruction body over 93 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, je:4, movss:4, pop:4, test:3, call:2, sub:1, xor:1, and:1, lea:1, cmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xa30ea (FUN_00e830ea), 0xda8b0 (SetBestGroup). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd9cc6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00eb9cc6 push ebp
00eb9cc7 mov ebp esp
00eb9cc9 mov eax dword ptr [ebp + 0x10]
00eb9ccc sub esp 0xc
00eb9ccf push esi
00eb9cd0 xor esi esi
00eb9cd2 test eax eax
00eb9cd4 je 0xeb9d1e
00eb9cd6 mov eax dword ptr [eax + 0xc]
00eb9cd9 mov edx dword ptr [ebp + 8]
00eb9cdc and dword ptr [ebp - 8] esi
00eb9cdf push ecx
00eb9ce0 movss xmm0 dword ptr [eax]
00eb9ce4 lea ecx [ebp - 0xc]
00eb9ce7 push dword ptr [ebp + 0xc]
00eb9cea movss dword ptr [ebp - 0xc] xmm0
00eb9cef movss xmm0 dword ptr [eax + 4]
00eb9cf4 movss dword ptr [ebp - 4] xmm0
00eb9cf9 call 0xe830ea
00eb9cfe pop ecx
00eb9cff pop ecx
00eb9d00 test eax eax
00eb9d02 je 0xeb9d1e
00eb9d04 mov esi dword ptr [eax + 0x2e0]
00eb9d0a test esi esi
00eb9d0c je 0xeb9d1e
00eb9d0e cmp byte ptr [0x123ce42] 0
00eb9d15 je 0xeb9d1e
00eb9d17 push esi
00eb9d18 call 0xeba8b0
00eb9d1d pop ecx
00eb9d1e mov eax esi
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
