# FUN_00eabac6 (0xcbac6)

- Ticket: T-332
- RVA: `0xcbac6` / VA: `0xeabac6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 250 bytes, decoded 250 bytes, 78 instructions
- Body SHA256: `dd0f77fa87a633ffac50c76f415eed597f24cab3b65c4037a4be8059534a895b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xcbac6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbac6.txt`

<!-- procedure-contracts: 0xcbac6 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0xa4399 (FUN_00e84399), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xc4429 (FUN_00ea4429), 0x156c88 (FUN_00f36c88), 0xcbbc0 (FUN_00eabbc0)
- Direct callers observed (2 total): 0xcb9eb (FUN_00eab9e8), 0xcba9a (FUN_00eaba97)
- Branch census: `{"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:28, push:17, call:12, test:6, je:6, jmp:2, add:2, cmp:1, jne:1, lea:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x111e46b, 0xe539f5, 0xeabb94, 0xdeb37d, 0xeabb28, 0xeabb2c, 0xe84399, 0xeabbba

## Supported behavioral claims
This body a 78-instruction body over 250 retained bytes with 2 observed direct callers. Mnemonic profile: mov:28, push:17, call:12, test:6, je:6, jmp:2, add:2, cmp:1. Branch census: {"calls_direct": 9, "calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0xa4399 (FUN_00e84399), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xc4429 (FUN_00ea4429). Direct callers (sample): 0xcb9eb (FUN_00eab9e8), 0xcba9a (FUN_00eaba97). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbac6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 78 instructions)
```asm
00eabac6 push 8
00eabac8 mov eax 0x111e46b
00eabacd call 0xe539f5
00eabad2 mov esi ecx
00eabad4 cmp byte ptr [esi + 0x7c] 0
00eabad8 jne 0xeabb94
00eabade mov ecx dword ptr [esi + 0x34]
00eabae1 mov dword ptr [ebp - 0x10] 0x461c4000
00eabae8 mov ecx dword ptr [ecx + 0x594]
00eabaee call 0xdeb37d
00eabaf3 mov ecx dword ptr [esi + 0x34]
00eabaf6 mov ebx eax
00eabaf8 mov edx dword ptr [ecx]
00eabafa call dword ptr [edx + 0xd4]
00eabb00 mov ecx dword ptr [esi + 0x34]
00eabb03 lea edx [ebp - 0x10]
00eabb06 xor edi edi
00eabb08 test al al
00eabb0a je 0xeabb28
00eabb0c mov eax dword ptr [ecx + 0x478]
00eabb12 push dword ptr [eax + 0x3c0c]
00eabb18 push dword ptr [eax + 0x3c08]
00eabb1e push dword ptr [eax + 0x3c04]
00eabb24 push 1
00eabb26 jmp 0xeabb2c
00eabb28 push edi
00eabb29 push edi
00eabb2a push edi
00eabb2b push edi
00eabb2c push ebx
00eabb2d call 0xe84399
00eabb32 add esp 0x14
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
