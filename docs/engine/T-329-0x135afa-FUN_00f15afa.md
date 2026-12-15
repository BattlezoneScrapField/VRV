# FUN_00f15afa (0x135afa)

- Ticket: T-329
- RVA: `0x135afa` / VA: `0xf15afa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 238 bytes, decoded 238 bytes, 46 instructions
- Body SHA256: `a6b9057150145149798dd8bcf8262bd4734d2612928b736c30b03068ad9ab868`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x135afa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x135afa.txt`

<!-- procedure-contracts: 0x135afa -->

## Observed static contract
- Direct callees observed: 0x1736eb (FUN_00f536eb), 0xb37d (FUN_00deb37d), 0x1b27b5 (FUN_00f927b5), 0x1187df (FUN_00ef87df), 0x11882a (FUN_00ef882a), 0x118875 (FUN_00ef8875), 0x1188c0 (FUN_00ef88c0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: movss:16, mov:8, call:7, push:4, pop:3, cmp:2, je:2, test:1, jne:1, movzx:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 1
- Image immediates referenced: 0xf536eb, 0xf15be2, 0xf15be2, 0xdeb37d, 0xf15be2, 0xf927b5, 0x1247ecc, 0x1247ed0

## Supported behavioral claims
This body a 46-instruction body over 238 retained bytes with 0 observed direct callers. Mnemonic profile: movss:16, mov:8, call:7, push:4, pop:3, cmp:2, je:2, test:1. Branch census: {"calls_direct": 7, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1736eb (FUN_00f536eb), 0xb37d (FUN_00deb37d), 0x1b27b5 (FUN_00f927b5), 0x1187df (FUN_00ef87df), 0x11882a (FUN_00ef882a), 0x118875 (FUN_00ef8875). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x135afa; no runtime behavior is claimed.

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
00f15afa push ebp
00f15afb mov ebp esp
00f15afd push esi
00f15afe mov esi dword ptr [ebp + 8]
00f15b01 push edi
00f15b02 push esi
00f15b03 mov edi ecx
00f15b05 call 0xf536eb
00f15b0a cmp dword ptr [esi + 8] 0
00f15b0e je 0xf15be2
00f15b14 mov ecx dword ptr [edi + 0x804]
00f15b1a test ecx ecx
00f15b1c je 0xf15be2
00f15b22 mov esi dword ptr [0x126d8c8]
00f15b28 call 0xdeb37d
00f15b2d cmp esi eax
00f15b2f jne 0xf15be2
00f15b35 mov ecx edi
00f15b37 call 0xf927b5
00f15b3c mov ecx dword ptr [edi + 0x478]
00f15b42 movss xmm0 dword ptr [ecx + 0x2bc8]
00f15b4a movzx eax byte ptr [ecx + 0x2bd0]
00f15b51 movss xmm2 dword ptr [ecx + 0x2ba0]
00f15b59 movss xmm1 dword ptr [ecx + 0x2b9c]
00f15b61 movss dword ptr [0x1247ecc] xmm0
00f15b69 movss xmm0 dword ptr [ecx + 0x2bcc]
00f15b71 movss dword ptr [0x1247ed0] xmm0
00f15b79 movss xmm0 dword ptr [ecx + 0x2b98]
00f15b81 mov dword ptr [0xb65b974] eax
00f15b86 call 0xef87df
00f15b8b movss xmm2 dword ptr [ecx + 0x2bb8]
00f15b93 movss xmm1 dword ptr [ecx + 0x2bb4]
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
