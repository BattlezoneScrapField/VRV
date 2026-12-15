# FUN_00fbf7f9 (0x1df7f9)

- Ticket: T-313
- RVA: `0x1df7f9` / VA: `0xfbf7f9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 639 bytes, decoded 639 bytes, 209 instructions
- Body SHA256: `0165cacfb70358fc11284dfc4e5d404580316032ce6d46ec017afd464990ffa4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-313-0x1df7f9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1df7f9.txt`

<!-- procedure-contracts: 0x1df7f9 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x1df0c5 (FUN_00fbf0c5), 0x1df0c5 (FUN_00fbf0c5), 0x1de6e1 (FUN_00fbe6e1), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1c4ae2 (FUN_00fa4269), 0x1d5099 (FUN_00fb501e)
- Branch census: `{"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 19, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:72, push:27, add:15, cmp:13, lea:10, pop:10, call:8, xor:7, jne:6, test:5, je:4, imul:4
- SSE/FPU mnemonics: none
- Stack memory operands: 39
- Image immediates referenced: 0x123c034, 0xfbfa69, 0xe5458d, 0xfbf88d, 0x1133958, 0xfbf84d, 0xfbf99e, 0xfbf99e

## Supported behavioral claims
This body a 209-instruction body over 639 retained bytes with 2 observed direct callers. Mnemonic profile: mov:72, push:27, add:15, cmp:13, lea:10, pop:10, call:8, xor:7. Branch census: {"calls_direct": 5, "calls_indirect": 3, "jumps_conditional": 19, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x1df0c5 (FUN_00fbf0c5), 0x1df0c5 (FUN_00fbf0c5), 0x1de6e1 (FUN_00fbe6e1), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1c4ae2 (FUN_00fa4269), 0x1d5099 (FUN_00fb501e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1df7f9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 209 instructions)
```asm
00fbf7f9 push ebp
00fbf7fa mov ebp esp
00fbf7fc sub esp 0x5c
00fbf7ff mov eax dword ptr [0x123c034]
00fbf804 xor eax ebp
00fbf806 mov dword ptr [ebp - 4] eax
00fbf809 cmp dword ptr [0x129aa58] 0
00fbf810 push ebx
00fbf811 push esi
00fbf812 push edi
00fbf813 je 0xfbfa69
00fbf819 push 0x3dc
00fbf81e xor ebx ebx
00fbf820 push ebx
00fbf821 push 0x12a1dc0
00fbf826 call 0xe5458d
00fbf82b mov al byte ptr [0x129aa29]
00fbf830 add esp 0xc
00fbf833 mov edi ebx
00fbf835 mov byte ptr [ebp - 0x1f] al
00fbf838 mov esi ebx
00fbf83a mov byte ptr [0x12a1a7c] al
00fbf83f mov dword ptr [0x12a1a58] edi
00fbf845 cmp dword ptr [0x129aa58] ebx
00fbf84b jle 0xfbf88d
00fbf84d mov eax dword ptr [0x129aa54]
00fbf852 add eax 0x14
00fbf855 add eax ebx
00fbf857 push -1
00fbf859 push eax
00fbf85a imul eax edi 0x34
00fbf85d push 0x21
```

## Acceptance
The per-RVA result in [acceptance-t313.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t313.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-313` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
