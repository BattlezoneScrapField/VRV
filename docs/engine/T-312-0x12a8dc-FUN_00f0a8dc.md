# FUN_00f0a8dc (0x12a8dc)

- Ticket: T-312
- RVA: `0x12a8dc` / VA: `0xf0a8dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 301 bytes, decoded 301 bytes, 109 instructions
- Body SHA256: `755dad900e8aea44eff421f7a17b1cb0e51339a09255ce2dc8638fbba8b17492`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x12a8dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12a8dc.txt`

<!-- procedure-contracts: 0x12a8dc -->

## Observed static contract
- Direct callees observed: 0x19080 (FUN_00df9080), 0x21adf7 (FUN_00ffadf7), 0x173610 (FUN_00f53610), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 9, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:35, mov:34, call:13, lea:9, xor:3, pop:3, cmp:2, test:2, sub:1, jle:1, inc:1, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0x119984c, 0x11884cc, 0x119985c, 0xf0a96a, 0xdf9080, 0x1199868, 0xffadf7

## Supported behavioral claims
This body a 109-instruction body over 301 retained bytes with 0 observed direct callers. Mnemonic profile: push:35, mov:34, call:13, lea:9, xor:3, pop:3, cmp:2, test:2. Branch census: {"calls_direct": 4, "calls_indirect": 9, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x19080 (FUN_00df9080), 0x21adf7 (FUN_00ffadf7), 0x173610 (FUN_00f53610), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x12a8dc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 109 instructions)
```asm
00f0a8dc push ebp
00f0a8dd mov ebp esp
00f0a8df sub esp 0x10
00f0a8e2 mov eax dword ptr [0x123c034]
00f0a8e7 xor eax ebp
00f0a8e9 mov dword ptr [ebp - 4] eax
00f0a8ec push ebx
00f0a8ed push esi
00f0a8ee mov esi dword ptr [ebp + 8]
00f0a8f1 push edi
00f0a8f2 mov edi ecx
00f0a8f4 mov ecx esi
00f0a8f6 push 0x119984c
00f0a8fb mov edx dword ptr [esi]
00f0a8fd push 4
00f0a8ff lea eax [edi + 0x874]
00f0a905 mov dword ptr [ebp - 0x10] edi
00f0a908 push eax
00f0a909 call dword ptr [edx + 0x30]
00f0a90c mov edx dword ptr [esi]
00f0a90e lea eax [edi + 0x878]
00f0a914 push 0x11884cc
00f0a919 push 1
00f0a91b push eax
00f0a91c mov ecx esi
00f0a91e call dword ptr [edx + 0x4c]
00f0a921 mov eax dword ptr [edi + 0x870]
00f0a927 lea ecx [ebp - 8]
00f0a92a push 0x119985c
00f0a92f mov dword ptr [ebp - 8] eax
00f0a932 mov eax dword ptr [esi]
00f0a934 push 4
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
