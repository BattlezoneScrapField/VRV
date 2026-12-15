# FUN_010fc5dd (0x31c5dd)

- Ticket: T-272
- RVA: `0x31c5dd` / VA: `0x10fc5dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 686 bytes, decoded 686 bytes, 181 instructions
- Body SHA256: `85d01b77e71df73e45a3d83afb2e4c9fd1c680935ed955e4df43eb6d3194873e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-272-0x31c5dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31c5dd.txt`

<!-- procedure-contracts: 0x31c5dd -->

## Observed static contract
- Direct callees observed: 0x2319b (FUN_00e0319b), 0x31a1e7 (FUN_010fa1e7), 0x32db91 (FUN_0110db91), 0x31a987 (FUN_010fa987), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x317112 (FUN_010f6fc6)
- Branch census: `{"calls_direct": 5, "calls_indirect": 2, "jumps_conditional": 14, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:63, push:19, lea:12, sub:8, cmp:8, xor:7, call:7, add:6, test:5, pop:4, jne:4, inc:4
- SSE/FPU mnemonics: none
- Stack memory operands: 39
- Image immediates referenced: 0x123c034, 0x1258a26, 0x1258a26, 0x10fc845, 0xe0319b, 0x10fa1e7, 0x10fc6c5, 0x10fc6cd

## Supported behavioral claims
This body a 181-instruction body over 686 retained bytes with 1 observed direct callers. Mnemonic profile: mov:63, push:19, lea:12, sub:8, cmp:8, xor:7, call:7, add:6. Branch census: {"calls_direct": 5, "calls_indirect": 2, "jumps_conditional": 14, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x2319b (FUN_00e0319b), 0x31a1e7 (FUN_010fa1e7), 0x32db91 (FUN_0110db91), 0x31a987 (FUN_010fa987), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x317112 (FUN_010f6fc6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31c5dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 181 instructions)
```asm
010fc5dd push ebp
010fc5de mov ebp esp
010fc5e0 sub esp 0x1b8
010fc5e6 mov eax dword ptr [0x123c034]
010fc5eb xor eax ebp
010fc5ed mov dword ptr [ebp - 8] eax
010fc5f0 mov eax dword ptr [0xb6ce2e0]
010fc5f5 xor edx edx
010fc5f7 push ebx
010fc5f8 mov ebx dword ptr [0x65ee498]
010fc5fe mov dword ptr [ebp - 0xac] eax
010fc604 mov eax dword ptr [0x186194c]
010fc609 mov ecx eax
010fc60b push esi
010fc60c mov esi dword ptr [ebp + 8]
010fc60f and eax 0xfffff7ff
010fc614 shr ecx 0xb
010fc617 push edi
010fc618 mov dword ptr [ebp - 0xc0] ecx
010fc61e lea edi [ebp - 0x1b4]
010fc624 mov cl byte ptr [0x1258a26]
010fc62a mov byte ptr [ebp - 0x9d] cl
010fc630 push 0x3b
010fc632 mov dword ptr [0x186194c] eax
010fc637 pop ecx
010fc638 rep movsd dword ptr es:[edi] dword ptr [esi]
010fc63a mov edi dword ptr [ebp - 0xac]
010fc640 mov esi dword ptr [0x65ee494]
010fc646 mov byte ptr [0x1258a26] dl
010fc64c mov dword ptr [edi + 0x3d0] edx
010fc652 cmp byte ptr [edi + 0x2b8] dl
010fc658 je 0x10fc845
```

## Acceptance
The per-RVA result in [acceptance-t272.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t272.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-272` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
